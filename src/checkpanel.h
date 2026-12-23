static N checkEnd;
static int ownCheck;
static void launch(int live);
static void endCheck(void){
 if(checking&&ownCheck&&running&&!continuous)stop=1;
 checking=0;ownCheck=0;checkEnd=0;
}
static void checkPanel(void){
 static S captions[]={L"Kırmızı",L"Yeşil",L"Mavi",L"Sarı",L"Turuncu",L"Beyaz"};
 static S rows[]={L"Esc   /   F1 – F12",L"1 – 0",L"Q – P",L"A – L",L"Z – M",L"Ctrl   /   Space"};
 box(0,54,1020,662,0,0x0c0e12);
 label(84,79,420,48,4,WHITE,L"Renk testi",0);
 label(84,129,485,28,1,MUTED,L"Üst sıradan alta doğru",0);
 for(int i=0;i<6;i++){
  int y=171+i*72;
  box(84,y,430,63,14,CARD);
  box(101,y+13,56,37,9,checkColors[i]);
  label(176,y,143,63,2,WHITE,captions[i],0);
  label(314,y,185,63,1,MUTED,rows[i],1);
 }
 box(535,171,400,423,16,CARD);
 label(559,188,350,46,3,WHITE,L"USB renk sırası",0);
 button(559,252,166,44,L"RGB",!swapGB);button(743,252,166,44,L"RBG",swapGB);
 label(555,325,360,43,2,checking?ACC:MUTED,checking?L"Canlı test  ·  10 saniye":messages[state],1);
 button(559,389,350,46,checking?L"Testi durdur":L"10 sn test",1);
 label(555,448,197,36,1,WHITE,L"Mavi azaltma",0);
 for(int j=0;j<3;j++)button(716+66*j,448,61,36,number(j*50,L"%"),blueLevel==j*50);
 if(cfg.fx==0||cfg.fx==26){
  button(559,501,350,44,L"Sıcak palet",0);
  for(int j=0;j<3;j++)box(563+j*115,557,111,9,5,cfg.colors[j]);
 }
 label(84,609,650,29,2,WHITE,L"Yeşil ve mavi ters görünüyorsa RBG seç. Doğruysa RGB kullan.",0);
 label(84,642,650,29,1,MUTED,L"Ayar tüm modları etkiler. Test parlaklığı %65.",0);
 button(754,623,181,46,L"Geri",0);
}
static void checkClick(void){
 if(hover(754,623,181,46)){endCheck();settingsOpen=1;return;}
 if(hover(559,252,166,44)||hover(743,252,166,44)){
  int order=mx>=743;
  if(api_RegSetKeyValueW(CURRENT,prefs,L"OutputRBG",3,&order,sizeof order))loadError=1;
  swapGB=order;return;
 }
 if(hover(559,389,350,46)){
  if(checking){endCheck();return;}
  if((running&&!continuous)||(!running&&liveWanted))return;
  checkEnd=api_GetTickCount64()+10000;ownCheck=!running;checking=1;
  if(ownCheck)launch(0);
  return;
 }
 for(int j=0;j<3;j++)if(hover(716+66*j,448,61,36)){
  unsigned level=j*50;
  if(api_RegSetKeyValueW(CURRENT,prefs,L"BlueLevel",3,&level,sizeof level))loadError=1;
  blueLevel=level;return;
 }
 if((cfg.fx==0||cfg.fx==26)&&hover(559,501,350,44)){
  restorePalette(&cfg);
  rainbowMask&=~(1ull<<cfg.fx);saveOptions();edited();
 }
}
