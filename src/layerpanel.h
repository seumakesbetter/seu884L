static void layerSet(int index,int amount){
 unsigned val=index|(amount<<8);layerChoice=val;
 if(api_RegSetKeyValueW(CURRENT,prefs,L"Overlay1",3,&val,sizeof val))loadError=1;
}
static void layerDraw(void){
 unsigned index=layerChoice&255,amount=(layerChoice>>8)&255;
 box(0,54,1020,662,0,0x0c0e12);
 label(55,66,400,42,3,WHITE,L"Katmanlar",0);
 label(555,65,425,43,2,MUTED,names[cfg.fx],1);
 board(cfg,(api_GetTickCount64()-origin)*.001);
 label(42,162,190,42,1,ACC,L"Ana efekt",0);
 label(42,196,200,38,2,WHITE,names[cfg.fx],0);
 label(42,252,178,32,1,ACC,L"Üst katman",0);
 label(42,283,196,40,2,WHITE,index?names[overlays[index]]:L"Kapalı",0);
 for(int i=0;i<9;i++){
  int x=44+310*(i%3),y=412+55*(i/3);
  button(x,y,293,45,i?names[overlays[i]]:L"Kapalı",index==(unsigned)i);
  if(i)box(x+11,y+16,12,12,12,themes[overlays[i]][1]);
 }
 label(45,588,173,36,2,WHITE,L"Katman gücü",0);
 for(int i=0;i<4;i++)button(221+i*94,587,85,40,number(25+25*i,L"%"),amount==(unsigned)(25+25*i));
 label(45,649,720,34,1,MUTED,L"Oyunlar, bayrak ve aynı efekt hariç tüm modlarda geçerlidir.",0);
 button(754,630,210,46,L"Stüdyoya dön",1);
}
static void layerClick(void){
 int which=layerChoice&255,amount=(layerChoice>>8)&255;
 for(int i=0;i<9;i++)if(hover(44+310*(i%3),412+55*(i/3),293,45))layerSet(i,amount);
 for(int i=0;i<4;i++)if(hover(221+i*94,587,85,40))layerSet(which,25+25*i);
 if(hover(754,630,210,46))settingsOpen=0;
}
