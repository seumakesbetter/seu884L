// Win32 desktop integration. Only the signed-in user's settings are changed.
API(H,LoadIconW,H,N);
API(int,DrawIconEx,H,int,int,H,int,int,int,H,int);
API(int,Shell_NotifyIconW,int,H);
API(int,GetClientRect,H,H);
API(int,IsZoomed,H);
API(int,SetForegroundWindow,H);
API(int,DestroyWindow,H);
API(int,PostMessageW,H,int,N,N);
API(N,SendMessageW,H,int,N,N);
API(H,FindWindowW,S,S);
API(int,RegisterWindowMessageW,S);
API(int,SetStretchBltMode,H,int);
API(int,StretchBlt,H,int,int,int,int,H,int,int,int,int,int);
API(int,GetModuleFileNameW,H,W*,int);
API(S,GetCommandLineW,void);
API(int,RegGetValueW,H,S,S,int,H,H,H);
API(int,RegSetKeyValueW,H,S,S,int,const void*,int);
API(int,RegDeleteKeyValueW,H,S,S);
API(int,SystemParametersInfoW,int,int,H,int);
static H icon,window;
static int skipIntro,closeToTray=1,developerMode,backgroundAnimation=1;
static int inTray,trayOK,taskbar,closing,autostart,loadError;
static int continuous,liveWanted,dirty;
static N nextSave,nextTry;
static const W appClass[]=L"seu884L.Studio.03";
static const W prefs[]=L"Software\\seu884L";
static const W startup[]=L"Software\\Microsoft\\Windows\\CurrentVersion\\Run";
#define CURRENT ((H)(N)0xffffffff80000001ULL)
typedef struct{int signature;Config data;int quick,resume;N position;} Profile;
static int validProfile(Profile p){
 return (p.signature==0x53455503||p.signature==0x53455505)&&(unsigned)p.data.fx<MODE_LIMIT&&(unsigned)p.data.speed<=100&&
 (unsigned)p.data.bright<=100&&(unsigned)p.data.density<=100&&(unsigned)p.data.reverse<=1&&
 (unsigned)p.quick<=1&&(unsigned)p.resume<=1&&p.position<31536000000ULL&&
 ((p.data.colors[0]|p.data.colors[1]|p.data.colors[2])<=0xffffff);
}
static W cmd[300];
static int startupCommand(void){
 int n=api_GetModuleFileNameW(0,cmd+1,270);
 if(!n||n>249)return 0;
 cmd[0]='"';int i=n+1;S tail=L"\" --tray";
 while(*tail)cmd[i++]=*tail++;
 cmd[i]=0;return (i+1)*2;
}
static int same(S a,S b){
 while(*a&&*a==*b){a++;b++;}return *a==*b;
}
static int trayLaunch(void){
 S p=api_GetCommandLineW();
 if(*p=='"'){p++;while(*p&&*p!='"')p++;if(*p)p++;}
 else while(*p&&*p!=' ')p++;
 while(*p==' ')p++;
 return same(p,L"--tray");
}
static void toggleStart(void){
 int err;
 if(autostart)err=api_RegDeleteKeyValueW(CURRENT,startup,L"seu884L");
 else{
  if(api_MessageBoxW(window,tr(L"Windows oturumu açıldığında seu884L sistem tepsisinde çalışsın mı? Geçerli profil varsa kayıtlı aydınlatma da devam eder. Bu ayarı aynı düğmeyle kapatabilirsin."),tr(L"seu884L  •  Otomatik başlatma"),0x24)!=6)return;
  int size=startupCommand();
  err=size?api_RegSetKeyValueW(CURRENT,startup,L"seu884L",1,cmd,size):1;
 }
 if(!err)autostart=!autostart;
 else api_MessageBoxW(window,tr(L"Başlangıç ayarı değiştirilemedi. Dosya yolunu kontrol et."),tr(L"seu884L"),16);
}
static void restoreProfile(void){
 Profile p={0};unsigned n=sizeof p;
 W value[300]={0};unsigned len=sizeof value;
 autostart=startupCommand()&&!api_RegGetValueW(CURRENT,startup,L"seu884L",2,0,value,&len)&&same(value,cmd);
 origin=api_GetTickCount64();
 if(!api_RegGetValueW(CURRENT,prefs,L"Lighting",8,0,&p,&n)&&n==sizeof p&&validProfile(p)){
  if(p.signature==0x53455503&&p.data.fx>=10&&p.data.fx<=13)return;
  cfg=p.data;migrateDefault(&cfg);fast=p.quick;liveWanted=p.resume||trayLaunch();origin-=p.position;
 }
}
static void saveProfile(void){
 Profile p={0};p.signature=0x53455505;p.data=cfg;p.quick=fast;p.resume=liveWanted;
 p.position=(api_GetTickCount64()-origin)%31536000000ULL;
 loadError=api_RegSetKeyValueW(CURRENT,prefs,L"Lighting",3,&p,sizeof p)!=0;
 dirty=0;nextSave=api_GetTickCount64()+30000;
}
typedef struct{unsigned size;H hwnd;unsigned id,flags,msg;H image;W tip[64];} Notice;
static Notice notice;
static int trayIcon(int action){
 notice.size=sizeof notice;notice.hwnd=window;notice.id=1;notice.flags=7;notice.msg=0x8010;notice.image=icon;
 S s=tr(L"seu884L   •   Açmak için tıkla");int i=0;
 while(*s)notice.tip[i++]=*s++;
 return api_Shell_NotifyIconW(action,&notice);
}
static void reveal(void){
 inTray=0;api_ShowWindow(window,9);api_SetForegroundWindow(window);
}

static void loadOptions(void){
 unsigned overlay=0,bytes=sizeof overlay;
 if(!api_RegGetValueW(CURRENT,prefs,L"Overlay1",8,0,&overlay,&bytes)&&bytes==sizeof overlay&&(overlay&255)<9&&(overlay>>8)<=100&&(overlay>>8)>=25)layerChoice=overlay;
 unsigned order=0;bytes=sizeof order;
 if(!api_RegGetValueW(CURRENT,prefs,L"OutputRBG",8,0,&order,&bytes)&&bytes==sizeof order)swapGB=order==1;
 unsigned level=0;bytes=sizeof level;
 if(!api_RegGetValueW(CURRENT,prefs,L"BlueLevel",8,0,&level,&bytes)&&bytes==sizeof level&&level<=100)blueLevel=level;
 unsigned v[3]={0},n=sizeof v;
 if(!api_RegGetValueW(CURRENT,prefs,L"Studio5",8,0,v,&n)&&n==sizeof v){
  skipIntro=!!v[0];closeToTray=!!v[1];rainbowMask=v[2]&0xffffff;
 }
 unsigned ui[4]={0};n=sizeof ui;
 if(!api_RegGetValueW(CURRENT,prefs,L"Appearance7",8,0,ui,&n)&&n==sizeof ui){
  language=ui[0]<6?ui[0]:0;theme=ui[1]<THEMES?ui[1]:0;scaleChoice=ui[2]<5?ui[2]:0;
  rainbowMask|=(N)(ui[3]&4095)<<26;
 }
 n=sizeof developerMode;if(api_RegGetValueW(CURRENT,prefs,L"Developer",0,0,&developerMode,&n)||n!=sizeof developerMode)developerMode=0;else developerMode=!!developerMode;
 unsigned extra[2];n=sizeof extra;
 if(!api_RegGetValueW(CURRENT,prefs,L"Studio11",8,0,extra,&n)&&n==sizeof extra){
  backgroundAnimation=!!extra[0];if(validStudioPair(extra[1]))studioPair=extra[1];
 }
}
static void saveOptions(void){
 unsigned ui[4]={language,theme,scaleChoice,(unsigned)(rainbowMask>>26)};
 if(api_RegSetKeyValueW(CURRENT,prefs,L"Appearance7",3,ui,sizeof ui))loadError=1;
 unsigned v[3]={skipIntro,closeToTray,rainbowMask};
 if(api_RegSetKeyValueW(CURRENT,prefs,L"Studio5",3,v,sizeof v))loadError=1;
 if(api_RegSetKeyValueW(CURRENT,prefs,L"Developer",3,&developerMode,sizeof developerMode))loadError=1;
 unsigned extra[2]={backgroundAnimation,studioPair};
 if(api_RegSetKeyValueW(CURRENT,prefs,L"Studio11",3,extra,sizeof extra))loadError=1;
}
