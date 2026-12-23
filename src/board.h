#ifndef SEU_BOARD_H
#define SEU_BOARD_H
/* Physical key positions and LED addresses come from the packet engine.
   Only the cap geometry is scaled here. All coordinates use the studio canvas. */
static const W *capLegend(Key k){
 static const W *digits[]={L"` ~",L"1 !",L"2 @",L"3 #",L"4 $",L"5 %",L"6 ^",L"7 &",L"8 *",L"9 (",L"0 )",L"- _",L"= +"};
 if(k.id>=19&&k.id<=31)return digits[k.id-19];
 switch(k.id){
 case 1:return L"Esc";case 37:return L"Tab";
 case 48:return L"[ {";case 49:return L"] }";
 case 65:return L"; :";case 66:return L"' \"";case 67:return L"\\ |";
 case 73:case 84:return L"⇧ Shift";
 case 81:return L", <";case 82:return L". >";case 83:return L"/ ?";
 case 85:return L"Enter ↵";case 92:return L"Win";
 case 93:return L"Alt";case 95:return L"Alt Gr";case 96:return L"Fn";
 case 103:return L"←";case 117:return L"Home";case 119:return L"Del";case 120:return L"End";
 default:return k.label;
 }
}
static int whiteCap(int i){
 return i==1||(i>=6&&i<=9)||i==37||i==55||i==73||i==84||i==85||i>=91;
}
static void board(Config p,double t){
 /* White alloy shell with a polished lip and a recessed switch plate. */
 box(245,119,730,273,25,0x080a10);
 box(246,115,728,272,24,0x808993);
 box(246,112,728,271,24,0xc3c9cd);
 box(248,112,724,268,22,0xf9fafc);
 box(250,114,720,264,18,0xe4e8ed);
 box(253,117,714,258,15,0xcbd1d9);
 box(255,119,710,254,13,0xb4bcc7);
 for(int n=0;n<83;n++){
  Key k=keys[n];
  int x=261+k.x,y=125+(k.y*96+50)/100,w=k.w+6;
  RGB light=render(p,k,t);
  /* Neutral cap pigment stays visible even with the LEDs switched off. */
  int white=whiteCap(k.id);
  RGB side=white?0xaab0b9:0x435168,face=white?0xf8fafb:0x8498b3;
  RGB shine=white?0xffffff:0xb0c1d4;
  RGB text=arcade(p.fx)?0xffffff:white?0x343b48:0x121d30;
  box(x-2,y-2,w+4,38,9,mix(0x8995a3,light,.53));
  box(x-1,y-1,w+2,36,8,light);
  box(x+1,y+1,w-2,32,7,mix(0x2a303c,light,.25));
  box(x+2,y+1,w-4,31,6,mix(side,light,.12));
  box(x+3,y+1,w-6,28,5,shine);
  box(x+3,y+2,w-6,27,5,mix(face,light,arcade(p.fx)?.91:reactive(p.fx)?.82:p.fx==14?.76:p.fx==8?.46:.18));
  box(x+5,y+26,w-10,2,2,mix(face,side,.16));
  if(k.id==94){
   box(x+w/2-12,y+6,24,2,2,0x475365);
   label(x+11,y+4,70,23,0,0x788395,L"seu884L",0);
  }else{
   label(x,y+1,w,28,0,text,capLegend(k),1);
   if(k.id==59||k.id==62)box(x+w/2-4,y+23,8,1,1,shine);
  }
 }
 /* The tiny LCD is a decorative preview, not an LCD upload. */
 box(873,122,83,41,9,0x9ca8b5);
 box(874,123,81,39,8,0x485b74);
 box(876,124,77,36,7,0x798fa9);
 box(886,127,57,30,4,0x243143);
 box(888,129,53,26,3,0x0c1525);
 label(889,128,51,17,0,0xdaedf9,L"seu884L",1);
 for(int j=0;j<11;j++){
  int h=2+(int)(2.8*(1+sin(t*3+j*.86)));
  box(893+j*4,152-h,2,h,1,render(p,keys[j+1],t));
 }
}
#endif
