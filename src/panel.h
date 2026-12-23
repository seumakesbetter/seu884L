#include "brand.h"
static void togglePill(int x,int y,int on){
 box(x,y,44,22,22,on?ACC:0x414853);box(x+3+22*on,y+3,16,16,16,on?0x08332a:WHITE);
}
static void modePanel(void){
 box(236,413,424,225,10,CARD);
 if(cfg.fx==8){
  label(254,425,310,24,1,MUTED,L"EKRAN HARİTASI    /    ANA MONİTÖR",0);
  for(int i=0;i<6;i++)for(int j=0;j<17;j++){
   int x=(j*18+16),y=i*28+17;
   RGB c=sourceOK?zone(cfg.reverse?319-x:x,y,4+cfg.density/7):0x252b34;
   box(254+j*23,461+i*21,20,18,4,c);
  }
  label(254,596,389,30,1,sourceOK?WHITE:0xff9759,sourceOK?L"Birincil ekran   •   Görüntü kaydedilmez":L"Ekran okunamıyor. Pencereli modu dene.",0);
 }else if(cfg.fx==14){
  label(254,425,365,24,1,MUTED,L"AY YILDIZ    /    DALGALANMA",0);
  for(int i=0;i<29;i++)for(int j=0;j<79;j++){
   Key k={0,j*9,i*8,1,0};
   box(250+j*5,457+i*5,5,5,0,render(cfg,k,(api_GetTickCount64()-origin)*.001));
  }
  label(250,606,395,23,1,MUTED,L"Tuşlarda desen 6 sıraya uyarlanır.",1);
 }else if(spectrum(cfg.fx)||useRGB(cfg.fx)){
  label(254,425,382,27,1,MUTED,L"RGB SPEKTRUMU     /     OTOMATİK RENK",0);
  double t=(api_GetTickCount64()-origin)*.001*(.25+cfg.speed*.015);
  for(int i=0;i<96;i++){
   double x=i/95.;if(cfg.reverse)x=1-x;
   RGB c=rainbow((cfg.fx==25?0:x*(cfg.fx==24?.5+cfg.density*.015:.75))-t*(spectrum(cfg.fx)?.18:.17));
   box(256+4*i,475,4,89,0,c);
  }
  label(256,578,380,36,1,WHITE,spectrum(cfg.fx)?L"Hız ayarıyla renk akışını değiştir.":L"Paletine dönmek için RGB düğmesini kapat.",0);
 }else{
  int snake=cfg.fx==13;
  label(254,425,382,24,1,MUTED,snake?L"YILAN     /     65 TUŞ":L"IŞIK ROTASI     /     65 TUŞ",0);
  for(int i=0;i<CELLS;i++)box(254+21*(i%13),463+22*(i/13),18,19,5,livePixels[cells[i]]);
  label(531,455,120,30,3,WHITE,number(score,L" puan"),1);
  label(531,490,120,27,1,MUTED,snake?number(length,L" hücre"):number(level,L". bölüm"),1);
  label(531,520,120,31,1,ACC,finished>0?L"Kazandın":finished<0?L"Oyun bitti":paused?L"Duraklatıldı":!playing?L"Okla başla":snake?L"Devam":number(lives,L" can"),1);
  label(253,578,398,24,1,WHITE,snake?L"Kırmızı yemi topla. Kenara ve gövdene çarpma.":L"Sarı sensin. Turkuaz kalkanı al ve noktaları topla.",0);
  label(253,603,398,25,1,MUTED,L"Oklar  •  Hareket        Boşluk  •  Duraklat        R  •  Yenile",0);
 }
}
static void tile(int x,int y,int fx,int chosen){
 int hot=hover(x,y,188,46);RGB bg=chosen?mix(0x121419,ACC,.15):0x121419;if(hot)bg=mix(bg,WHITE,.055);box(x,y,188,46,10,hot?mix(bg,ACC,.26):bg);if(hot)box(x+1,y+1,186,44,9,bg);
 if(fx==STUDIO_MODE){
  box(x+10,y+8,32,30,8,mix(bg,ACC,.2));
  box(x+15,y+14,21,8,4,0x00cfff);box(x+15,y+24,21,8,4,0x9d40ff);
 }else if(fx>=26){
  RGB mini[32*32];double time=api_GetTickCount64()*.001;
  for(int i=0;i<1024;i++)mini[i]=bg;
  for(int a=0;a<6;a++)for(int z=0;z<6;z++){
   double v,b;motion(fx,a*.2,z*.2,time,.68,a+z*6,&v,&b);
   const RGB *p=themes[fx];RGB c=v<.5?mix(p[0],p[1],v*2):mix(p[1],p[2],v*2-1);
   for(int j=0;j<4;j++)for(int k=0;k<4;k++)mini[(1+5*z+j)*32+1+5*a+k]=mix(bg,c,.28+.72*b);
  }
  colorBlit(x+9,y+7,32,32,mini);
 }else if(fx<8)glyph(x+8,y+7,fx,bg);
 else{
  static S marks[]={L"▣",L"♫",L"✳",L"●",L"↔",L"∿",L"☾",L"◆",L"◉",L"◎",L"☄",L"≈",L"⇣",L"↔",L"",L"◈",L"≋",L"◉"};
  RGB c=themes[fx][1];
  box(x+10,y+7,32,32,32,mix(bg,c,.14));
  label(x+10,y+6,32,32,3,c,marks[fx-8],1);
 }
 label(x+53,y,132,46,2,chosen?ACC:0xe1e6eb,names[fx],0);
 if(chosen)box(x,y+9,3,28,3,ACC);
}
// Preview stage uses the per-key LEDs for a reflected color wash.
static void stageLight(double t){
 static RGB stage[397*151];
 RGB palette[3][9];
 for(int j=0;j<3;j++)for(int x=0;x<9;x++){
  int idx=0,best=1000000;
  for(int i=0;i<83;i++){
   Key k=keys[i];int dx=k.x+k.w/2-84*x,dy=k.y-j*105;
   if(dx*dx+dy*dy<best){best=dx*dx+dy*dy;idx=i;}
  }
  palette[j][x]=render(cfg,keys[idx],t);
 }
 for(int y=0;y<151;y++)for(int x=0;x<397;x++){
  double u=x/49.51,v=y/75.1;int a=(int)u,b=(int)v;
  RGB c=mix(mix(palette[b][a],palette[b][a+1],u-a),mix(palette[b+1][a],palette[b+1][a+1],u-a),v-b);
  double k=clip((198-absd(x-198))*.062)*clip((75-absd(y-75))*.093);
  stage[397*y+x]=mix(0x0c0e12,c,k*.27);
 }
 int h[10]={40,397,-151,0x200001,0,0,0,0,0,0};
 api_StretchDIBits(dc,222,98,794,302,0,0,397,151,stage,h,0,0xcc0020);
}
#include "nav.h"
#include "settings.h"
