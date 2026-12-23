typedef unsigned long long N;
typedef void *H;
#ifdef MOCK
#define API(r,n,...) r (*api_##n)(__VA_ARGS__)
#else
#define API(r,n,...) extern r (*api_##n)(__VA_ARGS__)
#endif
API(double,sin,double);API(double,exp,double);
#define sin api_sin
#define exp api_exp
#include "engine.h"
#include "intro.h"
API(int,StretchDIBits,H,int,int,int,int,int,int,int,int,H,H,int,unsigned);
static N introStart;
static int showing=1;
typedef const W *S;
API(void,ExitProcess,int);API(H,GetModuleHandleW,H);API(N,GetTickCount64,void);API(void,Sleep,int);
API(H,CreateThread,H,N,unsigned(*)(H),H,int,H);API(int,CloseHandle,H);
API(H,CreateFileW,S,unsigned,int,H,int,int,H);
API(void,HidD_GetHidGuid,H);API(U,HidD_GetPreparsedData,H,H);API(int,HidP_GetCaps,H,H);
API(U,HidD_FreePreparsedData,H);API(U,HidD_SetFeature,H,H,int);API(U,HidD_GetFeature,H,H,int);
API(H,SetupDiGetClassDevsW,H,H,H,int);API(int,SetupDiEnumDeviceInterfaces,H,H,H,int,H);
API(int,SetupDiGetDeviceInterfaceDetailW,H,H,H,int,H,H);API(int,SetupDiDestroyDeviceInfoList,H);
API(int,RegisterClassW,H);API(H,CreateWindowExW,int,S,S,int,int,int,int,int,H,H,H,H);
API(int,ShowWindow,H,int);API(int,GetMessageW,H,H,int,int);API(int,TranslateMessage,H);API(N,DispatchMessageW,H);
API(N,DefWindowProcW,H,int,N,N);API(void,PostQuitMessage,int);API(H,BeginPaint,H,H);API(int,EndPaint,H,H);
API(int,InvalidateRect,H,H,int);API(N,SetTimer,H,N,int,H);API(int,DrawTextW,H,S,int,H,int);
API(H,LoadCursorW,H,N);API(int,GetSystemMetrics,int);API(int,MessageBoxW,H,S,S,int);
API(H,SetCapture,H);API(int,ReleaseCapture,void);
API(H,CreateCompatibleDC,H);API(H,CreateCompatibleBitmap,H,int,int);API(H,SelectObject,H,H);
API(int,DeleteObject,H);API(int,DeleteDC,H);API(int,BitBlt,H,int,int,int,int,H,int,int,int);
API(int,SetBkMode,H,int);API(int,SetTextColor,H,unsigned);API(H,CreateSolidBrush,unsigned);
API(H,GetStockObject,int);API(int,RoundRect,H,int,int,int,int,int,int);
API(H,CreateFontW,int,int,int,int,int,int,int,int,int,int,int,int,int,S);
API(int,ChooseColorW,H);
#include "palettes.h"
static Config cfg={4,50,64,80,0,{0x21094c,0x005f9e,0x00ff46}},job;
static _Atomic int txMS;
static _Atomic int running,stop,state,count,elapsed,failed;
static N origin;
API(unsigned,timeGetTime,void);
API(unsigned,timeBeginPeriod,unsigned);
API(unsigned,timeEndPeriod,unsigned);
static int fast=1;
#include "locale.h"
#include "desktop.h"
#include "sources.h"
static _Atomic int guard;
static N jobOrigin;
static void lockJob(void){while(__atomic_exchange_n(&guard,1,__ATOMIC_ACQUIRE)){}}
static void unlockJob(void){__atomic_store_n(&guard,0,__ATOMIC_RELEASE);}
static void publish(void){lockJob();job=cfg;jobOrigin=origin;unlockJob();}
static int isTarget(S path){
 S id=L"vid_05ac&pid_024f";
 for(;*path;path++){
  int j=0;while(id[j]&&((path[j]|32)==(id[j]|32)))j++;
  if(!id[j]&&(path[j]=='&'||path[j]=='#'))return 1;
 }
 return 0;
}
static H openInterface(int purpose){
 unsigned guid[4]={0},di[8]={32};
 static unsigned info[4096];
 api_HidD_GetHidGuid(guid);
 H list=api_SetupDiGetClassDevsW(guid,0,0,18),found=0;
 if(list==(H)-1)return 0;
 for(int i=0;api_SetupDiEnumDeviceInterfaces(list,0,guid,i,di);i++){
  info[0]=8;
  if(!api_SetupDiGetDeviceInterfaceDetailW(list,di,info,sizeof info,0,0))continue;
  S path=(S)(info+1);if(!isTarget(path))continue;
  H h=api_CreateFileW(path,0,3,0,3,0,0);
  if(h==(H)-1)continue;
  H pp=0;unsigned short caps[32]={0};
  if(api_HidD_GetPreparsedData(h,&pp)){
   api_HidP_GetCaps(pp,caps);api_HidD_FreePreparsedData(pp);
  }
  api_CloseHandle(h);
  if(purpose==2){
   if(caps[0]!=0x61||caps[1]!=0xff68||caps[2]!=65||caps[3]!=4097)continue;
  }else if(caps[0]!=1||caps[1]!=0xff13||caps[4]!=65)continue;
  if(found){api_CloseHandle(found);found=0;break;}
  h=api_CreateFileW(path,0xc0000000,3,0,3,purpose==2?0x40000000:0,0);
  if(h==(H)-1){if(purpose)break;state=3;continue;}
  found=h;if(!purpose)break;
 }
 api_SetupDiDestroyDeviceInfoList(list);return found;
}
static H connectKB(void){return openInterface(0);}
#include "lcd.h"
static int sendReport(H h,U *p,int ack){
 for(int i=0;i<10;i++){
  api_Sleep(fast?(ack?3:1):(ack?15:5));
  if(!api_HidD_SetFeature(h,p,65))return 4;
  if(!ack)return 0;
  U reply[65]={0,p[1],p[2],p[3],p[4]};
  api_Sleep(fast&&i==0?5:15);
  if(!api_HidD_GetFeature(h,reply,65))return 5;
  if(reply[4]==1)return 0;
  if(reply[4]!=255)return 6;
 }
 return 7;
}
static unsigned worker(H arg){
 H h=connectKB();
 if(!h){if(state==1)state=2;running=0;return 0;}
 int raised=fast&&api_timeBeginPeriod(1)==0;
 unsigned start=api_timeGetTime();
 N reference=api_GetTickCount64(); Config previous={.fx=-1};unsigned lastWrite=0;int previousRGB=0,previousTest=0,previousSwap=0,previousLevel=0;
 state=8;
 while(!stop&&(continuous||api_timeGetTime()-start<10000)){
  unsigned begin=api_timeGetTime();
  lockJob();Config current=job;N offset=jobOrigin;unlockJob();
  int rgb=useRGB(current.fx),test=checking,swapNow=swapGB,level=blueLevel;if(!(layerChoice&255)&&level==previousLevel&&!test&&!previousTest&&swapNow==previousSwap&&continuous&&!previousRGB&&(current.fx==6||current.fx==7)&&!rgb&&begin-lastWrite<950&&current.fx==previous.fx&&current.reverse==previous.reverse&&current.bright==previous.bright&&current.colors[0]==previous.colors[0]&&current.colors[1]==previous.colors[1]&&current.colors[2]==previous.colors[2]){api_Sleep(30);continue;}
  previousLevel=level;previousTest=test;previousSwap=swapNow;lastWrite=begin;previous=current;previousRGB=rgb;
  U packets[10][65];N stamp=reference+(begin-start);frame(current,(long long)(stamp-offset)>0?(stamp-offset)*.001:0,packets);
  for(int j=0;j<10;j++){
   int err=sendReport(h,packets[j],j==0||j==9);
   if(err){failed=j+1;state=err;goto done;}
  }
  if(begin-start>60000){count=0;reference+=begin-start;start=begin;}
  count++;
  unsigned took=api_timeGetTime()-begin;
  txMS=(int)took;
  if(fast&&took<33&&!stop)api_Sleep(33-took);
  elapsed=(int)(api_timeGetTime()-start);
 }
 state=stop?10:9;
done:
 if(raised)api_timeEndPeriod(1);
 api_CloseHandle(h);running=0;return 0;
}
static S messages[]={L"Önizleme",L"KB884L aranıyor…",L"FF13 bulunamadı. USB kablosunu kontrol et.",L"Erişim yok. Diğer RGB uygulamalarını kapat.",L"USB yazma hatası",L"Onay okunamadı",L"Klavye komutu reddetti",L"Klavye meşgul kaldı",L"Canlı test  ·  10 saniye",L"Test tamamlandı",L"Gönderim durduruldu"};
static int reconnectable(int status){return status>=2&&status<=5;}
static int reconnectDue(N now){
 if(!liveWanted||running||uploadBusy||closing||!reconnectable(state)){nextTry=0;return 0;}
 if(!nextTry){nextTry=now+2500;return 0;}
 if(now<nextTry)return 0;
 nextTry=0;return 1;
}
static S names[]={L"Alev",L"Yıldırım",L"Yağmur",L"Dalga",L"Aurora",L"Yıldızlar",L"Geçiş",L"Sabit",L"Ekran senkronu",L"Müzik",L"Splash",L"Tuş izi",L"Key Wave",L"Yılan",L"Türk bayrağı",L"Işık Rotası",L"Nefes",L"Halkalar",L"Kuyruklu yıldız",L"Okyanus",L"Kod yağmuru",L"Tarayıcı",L"",L"Prizma",L"RGB dalgası",L"Renk döngüsü",L"Lav Akışı",L"Yörünge",L"Gün Batımı",L"Kar Taneleri",L"Çift Sarmal",L"Neon Oklar",L"Ateş Böcekleri",L"Su Halkaları",L"İpek Perde",L"Radar",L"Havai Fişek",L"Mozaik",L"Efekt Stüdyo"};
_Static_assert(sizeof themes/sizeof themes[0]==MODE_LIMIT && sizeof names/sizeof names[0]==MODE_LIMIT,"mode metadata");
static H dc,fonts[6];
static int drag=-1;
static RGB swap(RGB c){return (c>>16)|(c&0xff00)|((c&255)<<16);}
static void box(int x,int y,int w,int h,int r,RGB c){
 H brush=api_CreateSolidBrush(swap(c)),old=api_SelectObject(dc,brush);
 api_RoundRect(dc,x,y,x+w+1,y+h+1,r,r);api_SelectObject(dc,old);api_DeleteObject(brush);
}
static void label(int x,int y,int w,int h,int font,RGB c,S s,int center){
 int rect[]={x,y,x+w,y+h};
 api_SelectObject(dc,fonts[font]);api_SetTextColor(dc,swap(c));api_DrawTextW(dc,tr(s),-1,rect,0x824|center);
}
static W buf[100];
static S number(int n,S suffix){
 suffix=tr(suffix);W *p=buf+15;*p=0;
 do{*--p='0'+n%10;n/=10;}while(n);
 W *end=buf+15;while(*suffix)*end++=*suffix++;
 *end=0;return p;
}
static S hex(RGB c){
 buf[0]='#';for(int i=6;i;i--){buf[i]=L"0123456789ABCDEF"[c&15];c>>=4;}buf[7]=0;return buf;
}
#define WHITE 0xf4f4f6
#define MUTED 0xa3a6b3
#define ACC (accents[theme])
#define CARD 0x171a20
static int *sliders[]={&cfg.speed,&cfg.density,&cfg.bright};
static int activeSlider(int i){return i==2||(i==0&&useRGB(cfg.fx))||(cfg.fx!=6&&cfg.fx!=7&&!(i==1&&(arcade(cfg.fx)||cfg.fx==25)));}
#include "board.h"
#include "colors.h"
static int mx=-1,my=-1;
static int hover(int x,int y,int w,int h){return mx>=x&&mx<x+w&&my>=y&&my<y+h;}
static void button(int x,int y,int w,int h,S text,int active){
 RGB bg=active?ACC:0x282d37;
 if(hover(x,y,w,h))bg=mix(bg,WHITE,.12);
 box(x,y,w,h,14,bg);label(x,y,w,h,2,active?0x071617:WHITE,text,1);
}
static void glyph(int x,int y,int fx,RGB bg){
 static RGB pixels[8][32*32],cached[8];
 static double mask[32*32];
 static const RGB inks[]={0xff673b,0xb398ff,0x59baff,0xff5fab,0x32edbb,0xd3a0ff,0x77aaff,0xff6358};
 if(cached[fx]!=bg){
  cached[fx]=bg;
  for(int i=0;i<32;i++)for(int j=0;j<32;j++){
   double a=(j-15.5)/12,b=(i-15.5)/12,r=a*a+b*b;
   RGB c=mix(bg,inks[fx],.09*clip(1.5-r));
   double z=0;
   switch(fx){
   case 0:z=clip((.47-sq(a+.15*sin(b*4))-sq(b-.28)*.80)*12)+clip((.34-mag(a+.23*b)-mag(b+.5)*.55)*12);if(sq(a)+sq(b-.56)<.072)c=0xffc352,z=0;break;
   case 1:z=clip((.42-mag(a+.64*b+(b>0?.19:-.19))-.39*mag(b))*20)*clip((1-mag(b))*15);break;
   case 2:for(int l=-1;l<=1;l++)z+=clip((.105-mag(a+.35*b-l*.52))*20)*clip((.65-mag(b+(l?0:.25)))*12);break;
   case 3:z=clip((.12-mag(b-.36*sin(a*4)))*15)+.64*clip((.1-mag(b-.36*sin(a*4)-.38))*15);z*=clip((1-mag(a))*12);break;
   case 4:z=clip((.74-mag(b-.3*sin(a*4)))*2)*clip((.95-mag(a))*12)*(.7+.3*sin(a*23));break;
   case 5:z=clip((.98-sq(mag(a)+mag(b))-mag(a*b)*6)*6);break;
   case 6:z=clip((.64-r)*16);break;
   case 7:z=clip((.9-mag(a)-mag(b))*17);break;
   }
   RGB ink=fx==6?mix(0x7244ff,0x30fcff,.5+a*.68):inks[fx];
   mask[32*i+j]=z;pixels[fx][32*i+j]=mix(c,ink,z);
  }
  for(int i=0;i<32;i++)for(int j=0;j<32;j++){int k=32*i+j;double z=mask[k],e=0,d,a=(j-15.5)/12,b=(i-15.5)/12,r=a*a+b*b;if(i>0){d=mag(z-mask[k-32]);if(d>e)e=d;}if(i<31){d=mag(z-mask[k+32]);if(d>e)e=d;}if(j>0){d=mag(z-mask[k-1]);if(d>e)e=d;}if(j<31){d=mag(z-mask[k+1]);if(d>e)e=d;}RGB base=mix(bg,inks[fx],.09*clip(1.5-r));base=mix(base,0x9eaaaf,.55*clip((.10-mag(r-1.22))*10));RGB ink=fx==6?mix(0x7244ff,0x30fcff,.5+a*.68):inks[fx];pixels[fx][k]=mix(base,ink,clip(.12*z+1.4*e));}
 }
 colorBlit(x,y,32,32,pixels[fx]);
}
API(int,SetWindowPos,H,H,int,int,int,int,unsigned);
static void applySize(void){
 int r[]={0,0,api_GetSystemMetrics(0),api_GetSystemMetrics(1)};
 api_SystemParametersInfoW(48,0,r,0);
 int sw=r[2]-r[0],sh=r[3]-r[1],pct[]={100,85,100,115,130};
 int w=1020*pct[scaleChoice]/100,h=716*pct[scaleChoice]/100;
 if(h>sh){h=sh;w=h*1020/716;}
 if(w>sw){w=sw;h=w*716/1020;}
 if(api_IsZoomed(window))api_ShowWindow(window,9);
 api_SetWindowPos(window,0,r[0]+(sw-w)/2,r[1]+(sh-h)/2,w,h,0x14);
}
#include "panel.h"
static void edited(void);
#include "presets.h"
#include "checkpanel.h"
#include "lcdpanel.h"
#include "layerpanel.h"
static void drawStudio(void){
 navigation();
 if(settingsOpen==3){layerDraw();return;}
 if(settingsOpen==2){checkPanel();return;}
 if(settingsOpen){settingsPanel();return;}
 if(page==4){lcdPanel();return;}
 stageLight((api_GetTickCount64()-origin)*.001);
 board(cfg,(api_GetTickCount64()-origin)*.001);
 if(isScreen(cfg.fx)||cfg.fx==14||arcade(cfg.fx)||spectrum(cfg.fx)||useRGB(cfg.fx))modePanel();else colorsPanel();
 box(674,413,330,225,18,CARD);
 label(693,423,220,24,1,MUTED,cfg.fx==9?L"SES SEVİYESİ":L"EFEKT AYARLARI",0);
 if(rainbowAllowed(cfg.fx)){
  label(868,419,58,32,2,useRGB(cfg.fx)?ACC:MUTED,L"RGB",1);togglePill(934,424,useRGB(cfg.fx));
 }
 S titles[]={isScreen(cfg.fx)?L"Tepki":cfg.fx==9?L"Sönüm":L"Hız",cfg.fx==STUDIO_MODE?L"Karışım":cfg.fx==11?L"Süre":cfg.fx==8?L"Yayılım":cfg.fx==9?L"Kazanç":L"Yoğunluk",L"Parlaklık"};
 for(int i=0;i<3;i++){
  int y=454+i*40,v=*sliders[i],on=activeSlider(i);
  label(693,y,90,32,1,on?WHITE:MUTED,titles[i],0);
  box(776,y+14,147,5,5,0x373e4a);
  if(on){
   int a=147*v/100;if(a)box(776,y+14,a,5,5,ACC);
   box(769+a,y+9,14,14,14,WHITE);
  }
  label(932,y,60,32,1,MUTED,on?number(v,L"%"):L"—",1);
 }
 button(692,584,132,37,arcade(cfg.fx)?L"Yeni oyun":cfg.fx==14?L"Dalga yönü":isScreen(cfg.fx)?(cfg.reverse?L"Aynalı":L"Doğal"):cfg.reverse?L"Ters yön":L"Normal yön",0);
 button(834,584,151,37,fast?L"USB  /  Hızlı":L"USB  /  Klasik",0);
 box(0,652,1020,64,0,0x15181e);
 int s=state,f=count,ms=elapsed;
 box(24,680,9,9,10,s>=2&&s<=7?0xff606c:running?ACC:MUTED);
 label(45,655,425,32,2,WHITE,loadError?L"Ayarlar kaydedilemedi":s==8&&continuous?L"Sürekli mod açık":messages[s],0);
 label(45,685,180,24,1,MUTED,failed?number(failed,L". raporda hata" ):developerMode&&ms?number((int)(((N)f*1000+ms/2)/ms),L" FPS  ·  USB"):L"Yerel profil",0);
 label(188,685,250,24,1,MUTED,liveWanted&&!running&&reconnectable(s)?L"Otomatik yeniden bağlanma":developerMode&&running&&ms?number(txMS,L" ms  ·  USB aktarımı"):isScreen(cfg.fx)?L"Ekran renkleri  •  Yerel":cfg.fx==9?L"Sistem sesi":liveWanted?L"Son efekt korunur":L"Önizleme ve test",0);
 if(!developerMode&&(!running||continuous))presetBar();
 if(developerMode)button(458,664,154,40,L"Tepsiye indir",0);
 if(developerMode||(running&&!continuous))button(624,664,152,40,running&&!continuous?L"Testi durdur":L"10 sn test",0);
 button(788,664,215,40,liveWanted?L"Sürekli modu kapat":L"Sürekli uygula",1);
}
static int width=1020,height=716;
API(int,SetMapMode,H,int);
API(int,SetWindowExtEx,H,int,int,H);
API(int,SetViewportExtEx,H,int,int,H);
API(int,SetProcessDPIAware,void);
API(int,GetWindowRect,H,H);
static void paint(H win){
 N ps[16];H screen=api_BeginPaint(win,ps);int rect[4]={0};
 api_GetClientRect(win,rect);
 if(rect[2]<=0||rect[3]<=0){api_EndPaint(win,ps);return;}
 width=rect[2];height=rect[3];
 if(showing){
  N passed=api_GetTickCount64()-introStart;
  if(passed<INTRO_MS){
   int info[10]={40,980,-600,0x200001,0,980*600*4,0,0,0,0};
   intro((int)passed);
   api_StretchDIBits(screen,0,0,width,height,0,0,980,600,screenPixels,info,0,0xcc0020);
   api_EndPaint(win,ps);return;
  }
  showing=0;api_SetTimer(win,1,16,0);
 }
 dc=api_CreateCompatibleDC(screen);H bitmap=api_CreateCompatibleBitmap(screen,width,height);
 if(!dc||!bitmap){if(bitmap)api_DeleteObject(bitmap);if(dc)api_DeleteDC(dc);api_EndPaint(win,ps);return;}
 H old=api_SelectObject(dc,bitmap);api_SelectObject(dc,api_GetStockObject(8));api_SetBkMode(dc,1);
 api_SetMapMode(dc,8);api_SetWindowExtEx(dc,1020,716,0);api_SetViewportExtEx(dc,width,height,0);
 api_SetStretchBltMode(dc,4);
 drawStudio();
 api_SetMapMode(dc,1);
 api_BitBlt(screen,0,0,width,height,dc,0,0,0xcc0020);
 api_SelectObject(dc,old);api_DeleteObject(bitmap);api_DeleteDC(dc);api_EndPaint(win,ps);
}
static void launch(int live){
 if(running||closing)return;
 nextTry=0;
 continuous=live;publish();stop=count=elapsed=failed=0;state=1;running=1;
 H h=api_CreateThread(0,0,worker,0,0,0);
 if(h)api_CloseHandle(h);else{running=0;state=0;api_MessageBoxW(window,tr(L"Gönderim başlatılamadı."),tr(L"seu884L"),16);}
}
static void edited(void){
 dirty=1;nextSave=api_GetTickCount64()+500;
 if(continuous&&running)publish();
}
static void adjust(int x,int y){
 if(drag>=0)*sliders[drag]=(int)(100*clip((x-776)/147.)+.5);
 else if(colorDrag)colorsMove(x,y);else return;
 edited();
}
static void minimizeTray(void){
 if(!trayOK){api_ShowWindow(window,6);return;}
 saveProfile();inTray=1;showing=0;api_ShowWindow(window,0);api_SetTimer(window,1,16,0);
}
static void quit(void){
 closing=1;saveProfile();stop=1;if(!running)api_DestroyWindow(window);
}
static void trayMenu(void){
 if(uploadBusy)return;
 int point[2]={0};H menu=api_CreatePopupMenu();if(!menu)return;
 api_AppendMenuW(menu,0,1,tr(L"seu884L  ·  Aç"));
 api_AppendMenuW(menu,0,2,tr(liveWanted?L"Sürekli modu durdur":L"Sürekli uygula"));
 api_AppendMenuW(menu,0,4,tr(L"Efekt Stüdyo"));
 api_AppendMenuW(menu,0,5,tr(L"LCD Studio"));
 api_AppendMenuW(menu,0,6,tr(L"Ayarlar"));
 api_AppendMenuW(menu,0x800,0,0);
 api_AppendMenuW(menu,0,3,tr(L"Çıkış"));
 api_GetCursorPos(point);api_SetForegroundWindow(window);
 int result=api_TrackPopupMenu(menu,0x102,point[0],point[1],0,window,0);
 api_DestroyMenu(menu);
 if(result==1)reveal();
 if(result==2){if(liveWanted){liveWanted=0;stop=1;nextTry=0;}else if(!running){liveWanted=1;launch(1);}saveProfile();}
 if(result==3)quit();
 if(result==4||result==5||result==6){endCheck();if(result==6)settingsOpen=1;else selectTab(result==4?5:4);reveal();}
}
static void click(int x,int y){
 if(uploadBusy)return;
 if(picking&&(y<664||y>=704||x<546||x>=777))picking=0;
 if(y<54){
  if(settingsOpen==2&&((x>=174&&x<882)||x>=974))endCheck();
  if(x>=TAB_X&&x<TAB_X+NAV_PAGES*TAB_W){selectTab((x-TAB_X)/TAB_W);return;}
  if(x>=823&&x<882){settingsOpen=!settingsOpen;return;}
  if(x>=974)api_PostMessageW(window,16,0,0);
  else if(x>=928)api_ShowWindow(window,api_IsZoomed(window)?9:3);
  else if(x>=882)api_ShowWindow(window,6);
  else api_SendMessageW(window,0xa1,2,0);
  return;
 }
 if(settingsOpen==3){layerClick();return;}
 if(settingsOpen==2){checkClick();return;}
 if(settingsOpen){settingsClick(x,y);return;}
 if(page==4){lcdClick();return;}
 if(hover(789,64,195,35)&&!arcade(cfg.fx)&&cfg.fx!=14&&cfg.fx!=STUDIO_MODE){settingsOpen=3;return;}
 if(developerMode)if(hover(458,664,154,40)){minimizeTray();return;}

 if(hover(788,664,215,40)){
  if(liveWanted){liveWanted=0;stop=1;nextTry=0;}
  else if(!running){liveWanted=1;launch(1);}
  saveProfile();return;
 }
 if(developerMode||(running&&!continuous))if(hover(624,664,152,40)){
  if(running&&!continuous)stop=1;
  else if(!running&&!liveWanted)launch(0);
  else api_MessageBoxW(window,tr(L"Test için önce sürekli modu kapat."),tr(L"seu884L"),64);
  return;
 }
 if(running&&!continuous)return;
 if(page==5&&cfg.fx==STUDIO_MODE){
  for(int i=0;i<2;i++){
   int y=212+i*106,shift=i*8,dir=hover(20,y,31,38)?-1:hover(169,y,31,38)?1:0;
   if(dir){unsigned pair=studioPair;int idx=(pair>>shift)&255;idx=(idx+STUDIO_EFFECTS+dir)%STUDIO_EFFECTS;
    studioPair=(pair&~(255u<<shift))|((unsigned)idx<<shift);saveOptions();edited();return;}
  }
 }
 if(!developerMode&&hover(674,664,103,40)){picking=!picking;return;}
 if(!developerMode&&hover(546,664,126,40)){presetPick((x-546)/42);return;}
 int selected=navHit(x,y);
 if(hover(868,418,120,32)&&rainbowAllowed(cfg.fx)){
  rainbowMask^=1ull<<cfg.fx;saveOptions();
 }else if(selected>=0){
  int fx=selected;
  if(fx!=cfg.fx){
   cfg.fx=fx;colorSlot=0;origin=api_GetTickCount64();if(arcade(fx))mazeReset(origin);
   restorePalette(&cfg);
   syncInput();updateSource(origin);
  }
 }else if(hover(692,584,132,37)){
  if(arcade(cfg.fx))mazeReset(api_GetTickCount64());else cfg.reverse=!cfg.reverse;
 }
 else if(hover(834,584,151,37)){
  if(running){api_MessageBoxW(window,tr(L"USB hızını değiştirmek için gönderimi durdur."),tr(L"seu884L"),64);return;}
  fast=!fast;
 }else if(x>=767&&x<=932&&y>=454&&y<574){
  int i=(y-454)/40;if(!activeSlider(i))return;
  drag=i;api_SetCapture(window);adjust(x,y);
 }else if(reactive(cfg.fx)&&hover(255,119,710,254)){
  for(int i=0;i<83;i++){
   Key k=keys[i];
   if(hover(261+k.x,125+(k.y*96+50)/100,k.w+6,35)){
    strike(k.id,0,api_timeGetTime());strike(k.id,1,0);break;
   }
  }
  return;
 }else if(isScreen(cfg.fx)||cfg.fx==14||arcade(cfg.fx)||spectrum(cfg.fx)||useRGB(cfg.fx))return;
 else if(colorsClick(x,y)){if(colorDrag)api_SetCapture(window);}
 else return;
 edited();
}
static void tick(void){
 N now=api_GetTickCount64();
 if(uploadBusy){
  if(lcdDone){
   uploadBusy=0;screenMsg=lcdStatus;
   if(screenMsg==7||screenMsg==8||screenMsg==10){liveWanted=0;saveProfile();}
   else if(liveWanted&&!running)launch(1);
  }else{api_InvalidateRect(window,0,0);return;}
 }
 if(checking&&(!running||now>=checkEnd))endCheck();
 if(closing){if(!running)api_DestroyWindow(window);return;}
 if((dirty||liveWanted)&&now>=nextSave)saveProfile();
 if(reconnectDue(now))launch(1);
 else if(liveWanted&&!running&&!reconnectable(state)){liveWanted=0;saveProfile();if(inTray)reveal();}
 syncInput();
 if(!showing)updateSource(now);
 static N lastPaint;
 if(!inTray&&(showing||now-switched<280||now-lastPaint>=30||drag>=0||colorDrag)){
  api_InvalidateRect(window,0,0);lastPaint=now;
 }
}
static N proc(H h,int m,N w,N l){
 int x=(short)l*1020/width,y=(short)(l>>16)*716/height;
 if(taskbar&&m==taskbar){trayOK=trayIcon(0);if(!trayOK)reveal();return 0;}
 switch(m){
 case 0x84:if(!api_IsZoomed(h)){
  int r[4];if(api_GetWindowRect(h,r)){
   int sx=(short)l,sy=(short)(l>>16),left=sx-r[0]<7,right=r[2]-sx<=7,top=sy-r[1]<7,bottom=r[3]-sy<=7;
   if(top)return left?13:right?14:12;
   if(bottom)return left?16:right?17:15;
   if(left)return 10;
   if(right)return 11;
  }
 }break;
 case 0x24:{int *limits=(int*)l;limits[6]=800;limits[7]=560;return 0;}
 case 5:{int r[4];if(api_GetClientRect(h,r)&&r[2]>0&&r[3]>0){width=r[2];height=r[3];api_InvalidateRect(h,0,0);}return 0;}
 case 0x8010:if(l==517){trayMenu();return 0;}if(l==514||l==0) {reveal();api_SetTimer(h,1,16,0);}return 0;
 case 15:paint(h);return 0;
 case 20:return 1;
 case 275:tick();return 0;
 case 255:keyboardEvent(l);break;
 case 8:if(!registered)resetKeys();break;
 case 256:case 257:case 260:case 261:
  if(showing&&w==27){introStart=api_GetTickCount64()-INTRO_MS;return 0;}
  if(picking&&w==27){picking=0;return 0;}
  if(settingsOpen&&w==27){endCheck();settingsOpen=0;return 0;}
  if(!showing&&!settingsOpen&&page!=4){
   if(arcade(cfg.fx)&&m==256&&!(l&(1ull<<30))){moveHero((int)w,api_GetTickCount64());return 0;}
   if(!registered&&reactive(cfg.fx))strike(ledForScan((l>>16)&255,(l>>24)&1),m==257||m==261,api_timeGetTime());
  }
  break;
 case 522:if(!showing&&!settingsOpen&&mx<219&&my>=54){
   static int delta;delta+=(short)(w>>16);scrollModes(-delta/120*2);delta%=120;return 0;
  }break;
 case 513:mx=x;my=y;if(!showing&&!closing)click(x,y);return 0;
 case 512:mx=x;my=y;adjust(x,y);return 0;
 case 514:drag=-1;colorsEnd();api_ReleaseCapture();return 0;
 case 533:drag=-1;colorsEnd();return 0;
 case 17:saveProfile();return 1;
 case 16:if(uploadBusy)return 0;endCheck();if(trayOK&&closeToTray)minimizeTray();else quit();return 0;
 case 2:backgroundKeys=0;syncInput();closeSurface();if(meter)releaseCOM(meter);if(trayOK)trayIcon(2);api_PostQuitMessage(0);return 0;
 }
 return api_DefWindowProcW(h,m,w,l);
}
void start(void){
 api_SetProcessDPIAware();
 H prior=api_FindWindowW(appClass,0);
 if(prior){api_PostMessageW(prior,0x8010,0,0);api_ExitProcess(0);}
 H instance=api_GetModuleHandleW(0);
 icon=api_LoadIconW(instance,101);
 struct {int style;N (*callback)(H,int,N,N);int a,b;H instance,icon,cursor,brush;S menu,name;} wc={0,proc,0,0,instance,icon,api_LoadCursorW(0,32512),0,0,appClass};
 if(!api_RegisterClassW(&wc))api_ExitProcess(1);
 int sizes[]={11,14,16,23,28};
 for(int i=0;i<5;i++)fonts[i]=api_CreateFontW(-sizes[i],0,0,0,i==1?500:700,0,0,0,1,0,0,5,0,L"Segoe UI");
 fonts[5]=api_CreateFontW(-22,0,0,0,400,0,0,0,1,0,0,5,0,L"Segoe MDL2 Assets");
 int r[]={0,0,api_GetSystemMetrics(0),api_GetSystemMetrics(1)};
 api_SystemParametersInfoW(48,0,r,0);
 int sw=r[2]-r[0],sh=r[3]-r[1];
 if(height>sh){height=sh;width=height*1020/716;}
 if(width>sw){width=sw;height=width*716/1020;}
 int comOK=api_CoInitializeEx(0,2)>=0;detectLanguage();restoreProfile();loadOptions();readPresets();page=pageFor(cfg.fx);ensureSelected(cfg.fx);indicator=page;
 window=api_CreateWindowExW(0,appClass,L"seu884L RGB Studio   /   KB884L",0x800f0000,(sw-width)/2+r[0],(sh-height)/2+r[1],width,height,0,0,instance,0);
 if(!window)api_ExitProcess(2);
 if(scaleChoice)applySize();
 taskbar=api_RegisterWindowMessageW(L"TaskbarCreated");
 trayOK=trayIcon(0);inTray=trayOK&&trayLaunch();showing=!inTray&&!skipIntro;
 introStart=api_GetTickCount64();nextSave=introStart+30000;
 api_SetTimer(window,1,16,0);
 if(!inTray)api_ShowWindow(window,5);
 if(liveWanted){updateSource(api_GetTickCount64());launch(1);}
 N msg[8];
 while(api_GetMessageW(msg,0,0,0)>0){api_TranslateMessage(msg);api_DispatchMessageW(msg);}
 if(comOK)api_CoUninitialize();
 api_ExitProcess(0);
}
