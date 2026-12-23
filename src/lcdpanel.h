static void pic(int i,int x,int y,int width,int height){
 static RGB pixels[PIXELS];
 for(int j=0;j<PIXELS;j++)pixels[j]=unpack565(movie[i][j]);
 int h[10]={40,160,-96,0x200001,0,0,0,0,0,0};
 api_StretchDIBits(dc,x,y,width,height,0,0,160,96,pixels,h,0,0xcc0020);
}
static void lcdPanel(void){
 static S status[]={L"GIF seç",L"Önizleme",L"GIF okunamadı",L"GIF sınırı aşıldı",L"Dosya açılamadı",L"USB aktarılıyor…",L"Tek KB884L bağla",L"LCD hazır değil",L"USB aktarım hatası",L"Yüklendi",L"Onay okunamadı"};
 static S fit[]={L"Sığdır",L"Doldur",L"Esnet"};
 int ready=frameCount>0;
 N now=api_GetTickCount64();
 if(ready&&!pausedLCD&&now>=nextFrame){
  if(!nextFrame||now-nextFrame>1500)nextFrame=now+durationMS(playhead);
  while(now>=nextFrame){
   playhead=playhead>=lastFrame?firstFrame:playhead+1;
   nextFrame+=durationMS(playhead);
  }
 }
 label(35,73,360,42,4,WHITE,L"LCD Studio",0);
 label(40,113,510,25,1,MUTED,L"KB884L   /   160 × 96   /   RGB565",0);
 if(ready){
  int duration=0;for(int j=firstFrame;j<=lastFrame;j++)duration+=durationMS(j);
  W timeText[10];int k=0;
  if(duration>=100000)timeText[k++]='0'+duration/100000;
  if(duration>=10000)timeText[k++]='0'+duration/10000%10;
  timeText[k++]='0'+duration/1000%10;timeText[k++]='.';timeText[k++]='0'+duration/100%10;
  timeText[k++]='0'+duration/10%10;timeText[k++]=' ';timeText[k++]='s';timeText[k]=0;
  label(576,86,210,38,2,MUTED,timeText,1);
 }
 button(804,83,182,42,L"GIF seç",0);
 box(32,155,556,414,22,CARD);
 box(60,179,500,308,18,0x303642);
 box(63,182,494,302,16,0x030509);
 if(ready)pic(playhead,70,189,480,288);
 else{
  label(85,286,450,54,4,ACC,L"160 × 96",1);
  label(80,340,460,32,1,MUTED,L"GIF   /   16 MiB   /   255",1);
 }
 if(ready){
  int start=playhead-3;if(start+8>frameCount)start=frameCount-8;if(start<0)start=0;
  for(int j=0;j<8&&start+j<frameCount;j++){
   int x=64+62*j,k=start+j;
   box(x,504,58,39,6,k==playhead?ACC:0x333945);
   pic(k,x+2,507,54,33);
  }
 }
 box(608,155,378,414,22,CARD);
 S file=gifPath;for(S p=gifPath;*p;p++)if(*p=='\\'||*p=='/')file=p+1;
 label(630,168,332,38,2,WHITE,ready?file:L"GIF",0);
 for(int j=0;j<3;j++)button(630+113*j,217,106,37,fit[j],fitMode==j);
 S labels[]={L"Hız",L"İlk kare",L"Son kare"};
 int values[]={rates[speedIndex],ready?firstFrame+1:0,ready?lastFrame+1:0};
 for(int j=0;j<3;j++){
  int y=272+52*j;label(632,y,145,36,2,WHITE,labels[j],0);
  button(778,y,40,36,L"−",0);button(922,y,40,36,L"+",0);
  label(819,y,102,36,2,ACC,number(values[j],j?L"":L"%"),1);
 }
 box(631,433,330,1,0,0x333943);
 button(630,456,146,39,pausedLCD?L"Devam":L"Duraklat",0);
 label(780,456,182,39,2,MUTED,number(ready?playhead+1:0,L" /"),1);
 label(897,456,67,39,2,WHITE,number(frameCount,L""),1);
 box(632,522,329,6,6,0x343b45);
 if(ready)box(632,522,1+328*(playhead-firstFrame)/(lastFrame-firstFrame?lastFrame-firstFrame:1),6,6,ACC);
 box(32,588,954,100,20,0x171c23);
 label(58,599,346,37,2,screenMsg==1||screenMsg==9?ACC:screenMsg==0||screenMsg==5?WHITE:0xff9d64,status[screenMsg],0);
 if(uploadBusy){
  int pct=expectedChunks?transferred*100/expectedChunks:0;
  label(425,598,225,36,2,ACC,number(pct,L"%"),1);
  box(58,647,560,6,6,0x414957);if(pct)box(58,647,560*pct/100,6,6,ACC);
 }else label(58,638,630,34,1,MUTED,L"Yükleme mevcut GIF’i değiştirir. USB kablosunu çıkarmayın.",0);
 button(725,615,232,46,uploadBusy?L"USB aktarılıyor…":L"Klavyeye yükle",ready&&!uploadBusy);
}
static void lcdClick(void){
 if(uploadBusy)return;
 if(hover(804,83,182,42)){
  int result=chooseGIF();if(result)screenMsg=result;
  return;
 }
 if(!frameCount)return;
 if(hover(725,615,232,46)){beginUpload();return;}
 if(hover(630,456,146,39))pausedLCD=!pausedLCD;
 for(int j=0;j<3;j++){
  if(hover(630+113*j,217,106,37)&&fitMode!=j){
   fitMode=j;screenMsg=decodeGIF(gifSize);
   if(screenMsg!=1)frameCount=0;
   return;
  }
  int y=272+52*j,dir=hover(778,y,40,36)?-1:hover(922,y,40,36)?1:0;
  if(!dir)continue;
  if(j==0)speedIndex=(speedIndex+6+dir)%6;
  if(j==1&&firstFrame+dir>=0&&firstFrame+dir<=lastFrame)firstFrame+=dir;
  if(j==2&&lastFrame+dir>=firstFrame&&lastFrame+dir<frameCount)lastFrame+=dir;
  playhead=j==2?lastFrame:firstFrame;
 }
 if(hover(632,508,330,36)){
  playhead=firstFrame+((mx-632)*(lastFrame-firstFrame)+164)/329;pausedLCD=1;
 }
 if(hover(64,503,496,42)){
  int start=playhead-3;if(start+8>frameCount)start=frameCount-8;if(start<0)start=0;
  int frame=start+(mx-64)/62;
  if(frame>=firstFrame&&frame<=lastFrame){playhead=frame;pausedLCD=1;}
 }
 nextFrame=0;screenMsg=1;
}
