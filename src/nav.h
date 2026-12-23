// Page changes never replace the running effect until a tile is selected.
static int page,settingsOpen;
static N switched;
static double initialTab,indicator;
enum { NAV_VISIBLE=8, NAV_PAGES=6, TAB_X=174, TAB_W=108 };
static const int groups[NAV_PAGES][29]={
 {26,27,28,29,30,31,32,33,34,35,36,37,7,6,24,25,3,4,5,16,0,1,2,17,18,19,20,21,23},
 {8,9,14},{10,11,12},{15,13},{0},{STUDIO_MODE}
};
static const int sizesByPage[]={29,3,3,2,0,1};
static int offsets[NAV_PAGES];
static int pageFor(int id){
 for(int p=0;p<NAV_PAGES;p++)for(int j=0;j<sizesByPage[p];j++)
  if(groups[p][j]==id)return p;
 return 0;
}
static void scrollModes(int steps){
 int max=sizesByPage[page]-NAV_VISIBLE;
 if(max<=0)return;
 long long pos=(long long)offsets[page]+steps;
 offsets[page]=pos<0?0:pos>max?max:(int)pos;
}
static void ensureSelected(int fx){
 int p=pageFor(fx);
 for(int i=0;i<sizesByPage[p];i++)if(groups[p][i]==fx){
  if(i<offsets[p])offsets[p]=i;
  else if(i>=offsets[p]+NAV_VISIBLE)offsets[p]=i-NAV_VISIBLE+1;
  break;
 }
}
static void selectTab(int n){
 if((unsigned)n>=NAV_PAGES)return;
 initialTab=indicator;indicator=page=n;settingsOpen=0;
 switched=api_GetTickCount64();
}
static int navHit(int x,int y){
 int n=sizesByPage[page];
 if(n>NAV_VISIBLE){
  if(y>=69&&y<98&&x>=144&&x<206){
   scrollModes(x<175?-1:1);
   return -1;
  }
  if(x>=204&&x<219&&y>=109&&y<519){
   int pos=((y-109)*n)/410;
   scrollModes(pos-NAV_VISIBLE/2-offsets[page]);
   return -1;
  }
 }
 if(x>=15&&x<203&&y>=109&&y<109+52*NAV_VISIBLE&&(y-109)%52<46){
  int i=offsets[page]+(y-109)/52;
  if(i<n)return groups[page][i];
 }
 return -1;
}
static void navigation(void){
 static S tabs[]={L"Animasyonlar",L"Canlı stüdyo",L"Tuş tepkisi",L"Oyunlar",L"LCD Studio",L"Efekt Stüdyo"};
 static S menu[]={L"ANİMASYONLAR",L"SENKRON VE SAHNE",L"TUŞ EFEKTLERİ",L"OYUN SALONU",L"",L"EFEKT STÜDYO"};
 box(0,0,1020,716,0,0x0c0e12);themeBackdrop();box(0,0,1020,54,0,0x060709);
 themeBrand();
 for(int i=0;i<NAV_PAGES;i++){
  int x=TAB_X+i*TAB_W,selected=!settingsOpen&&page==i,hot=hover(x,0,TAB_W,54);
  if(selected||hot){
   box(x+2,7,TAB_W-4,46,12,selected?ACC:0x30343e);
   box(x+3,9,TAB_W-6,44,10,selected?0x20242c:0x171a20);
   box(x+3,43,TAB_W-6,11,0,selected?0x20242c:0x171a20);
  }else if(i)box(x,19,1,20,0,0x272b32);
  label(x,9,TAB_W,42,1,selected?ACC:hot?WHITE:MUTED,tabs[i],1);
 }
 if(settingsOpen||hover(823,0,59,54))box(832,7,40,39,12,mix(0x0d1015,ACC,.105));
 label(823,0,59,52,5,settingsOpen||hover(823,0,59,54)?ACC:WHITE,L"\ue713",1);
 for(int i=0;i<3;i++){
  int x=882+i*46;
  if(hover(x,0,46,54))box(x,0,46,54,0,i==2?0xc33b47:0x242934);
  label(x,0,46,51,3,WHITE,i==0?L"−":i==1?(api_IsZoomed(window)?L"❐":L"□"):L"×",1);
 }
 if(settingsOpen||page==4)return;
 box(0,54,219,596,0,0x121419);
 int start=offsets[page],n=sizesByPage[page],scroll=n>NAV_VISIBLE;
 label(22,66,scroll?120:191,35,1,MUTED,menu[page],0);
 if(scroll){
  for(int i=0;i<2;i++){
   int x=144+31*i,hot=hover(x,69,31,29);
   int on=i?start+NAV_VISIBLE<n:start>0;
   RGB c=on?(hot?ACC:WHITE):0x545967;
   box(x,69,28,28,9,on&&hot?mix(CARD,ACC,.14):0x1e222a);
   for(int j=-5;j<=5;j++){
    int offset=(j<0?-j:j)-2;
    box(x+13+j,82+(i?-offset:offset),2,2,0,c);
   }
  }
  int h=410*NAV_VISIBLE/n;
  box(209,109,3,410,3,0x272b32);
  box(209,109+start*(410-h)/(n-NAV_VISIBLE),3,h,3,hover(204,109,15,410)?ACC:mix(0x272b32,ACC,.56));
 }
 for(int i=0;i<NAV_VISIBLE&&start+i<n;i++){
  int id=groups[page][start+i];
  tile(15,109+52*i,id,cfg.fx==id);
 }
 if(page==5&&cfg.fx==STUDIO_MODE){
  unsigned pair=studioPair;
  for(int i=0;i<2;i++){
   int y=180+i*106,idx=(pair>>(8*i))&255;
   label(20,y,179,28,1,MUTED,i?L"İKİNCİ EFEKT":L"ANA EFEKT",0);
   button(20,y+32,31,38,L"‹",0);
   button(169,y+32,31,38,L"›",0);
   label(53,y+32,114,38,1,WHITE,names[studioEffects[idx]],1);
  }
  if(backgroundAnimation)ambientEye(24,421,173,104);
 }
 box(20,543,179,1,0,0x323840);
 label(25,557,184,26,1,MUTED,L"AKTİF EFEKT",0);
 label(25,585,183,29,2,WHITE,names[cfg.fx],0);
 label(25,609,184,25,1,ACC,reactive(cfg.fx)?(registered?L"Arka plan açık":L"Pencere odakta"):arcade(cfg.fx)?L"Ok tuşlarıyla oyna":liveWanted?L"Sürekli mod":L"Önizleme",0);
 label(245,56,259,51,3,WHITE,names[cfg.fx],0);
 if(!arcade(cfg.fx)&&cfg.fx!=14&&cfg.fx!=STUDIO_MODE)button(789,64,195,35,L"Katmanlar",(layerChoice&255)!=0);
 else{box(789,68,195,26,26,0x1c222a);
 label(790,68,194,26,1,0xc2cdd7,L"KB884L    /    83 TUŞ",1);}
 if(cfg.fx==9){
  for(int j=0;j<16;j++)box(490+j*9,77,6,11,3,measured*16>j*100?ACC:0x28323a);
  label(639,65,112,34,1,MUTED,sourceOK?L"Ses çıkışı":L"Ses yok",0);
 }
}
