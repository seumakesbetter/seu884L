#include "install.h"
// Settings use the same 1020 × 716 virtual coordinates as the studio.
static void appearanceSelector(int y,S value,int step){
 box(626,y,284,40,12,hover(626,y,284,40)?0x303540:0x242832);
 label(626,y,42,38,3,hover(626,y,142,40)?ACC:MUTED,L"‹",1);
 label(868,y,42,38,3,hover(768,y,142,40)?ACC:MUTED,L"›",1);
 label(664,y,208,step<0?40:33,2,WHITE,value,1);
 if(step>=0)for(int i=0;i<5;i++)box(718+i*21,y+32,17,3,3,i==step?ACC:0x484e59);
}
static void settingsPanel(void){
 static S scaleText[]={L"Otomatik",L"85%",L"100%",L"115%",L"130%"};
 static S title[]={L"İntroyu atla",L"Windows ile başlat",L"Kapatınca tepsiye küçült",L"Arka planda tuş efektleri",L"Geliştirici modu",L"Arka Plan Animasyonu"};
 int values[]={skipIntro,autostart,closeToTray,backgroundKeys,developerMode,backgroundAnimation};
 box(84,81,4,25,4,ACC);
 label(102,72,500,42,4,WHITE,L"Ayarlar",0);
 label(84,121,500,31,2,ACC,L"Görünüm",0);
 box(84,158,852,182,20,CARD);
 label(110,170,480,40,2,WHITE,L"Uygulama dili",0);
 appearanceSelector(170,languageNames[language],-1);
 label(110,228,480,40,2,WHITE,L"Arayüz boyutu",0);
 appearanceSelector(228,scaleText[scaleChoice],scaleChoice);
 label(110,286,480,40,2,WHITE,L"Renk teması",0);
 for(int i=0;i<THEMES;i++){
  int x=626+42*i;
  RGB a=accents[i];
  box(x,286,36,40,10,i==theme?WHITE:hover(x,286,36,40)?a:0x363b46);
  box(x+2,288,32,36,8,0x101216);
  box(x+6,294,24,24,7,a);
 }
 label(84,351,500,32,2,ACC,L"Tercihler",0);
 box(84,389,852,250,20,CARD);
 for(int i=0;i<6;i++){
  int y=389+41*i;
  if(hover(84,y,852,41))box(89,y+3,842,35,12,mix(CARD,ACC,.07));
  if(i)box(110,y,800,1,0,0x282b34);
  label(110,y,320,41,2,WHITE,title[i],0);
  if(i>=3)label(435,y,419,41,1,MUTED,i==3?L"Sadece bu oturumda • Metin kaydedilmez":i==4?L"FPS, USB süresi ve test araçları":L"Bulanık göz animasyonu",0);
  togglePill(866,y+9,values[i]);
 }
 label(658,76,278,32,1,MUTED,L"seu884L   /   1.1.1",1);
 button(307,654,206,42,L"Bilgisayara kur",0);
 button(84,654,206,42,L"Renk testi",0);
 button(730,654,206,42,L"Stüdyoya dön",1);
}
static void settingsClick(int x,int y){
 if(hover(307,654,206,42)){installApp();return;}
 if(hover(84,654,206,42)){settingsOpen=2;return;}
 if(x>=730&&x<936&&y>=654&&y<696){settingsOpen=0;return;}
 if(x>=626&&x<910&&y>=170&&y<210)language=(language+(x<768?5:1))%6;
 else if(x>=626&&x<910&&y>=228&&y<268){
  scaleChoice=(scaleChoice+(x<768?4:1))%5;
  applySize();
 }else if(x>=626&&x<626+42*THEMES&&y>=286&&y<326&&(x-626)%42<36)theme=(x-626)/42;
 else if(x>=84&&x<936&&y>=389&&y<635){
  switch((y-389)/41){
   case 0:skipIntro=!skipIntro;break;
   case 1:toggleStart();break;
   case 2:closeToTray=!closeToTray;break;
   case 3:backgroundKeys=!backgroundKeys;syncInput();break;
   case 4:developerMode=!developerMode;break;
   case 5:backgroundAnimation=!backgroundAnimation;break;
  }
 }else return;
 saveOptions();
}
