// Palette editor. Hue is in sixths of a turn; S and V are in [0,1].
static int colorSlot, colorDrag;
static RGB colorSeen[3]={0xffffffffU,0xffffffffU,0xffffffffU};
static double colorH[3],colorS[3],colorV[3];
static const RGB colorPresets[9]={0xff0014,0xff7100,0xffda00,0x12ea81,0x00dafa,0x256bff,0x973bff,0xff2499,0xffffff};

static double ringHue(double x,double y){
 double ax=x<0?-x:x,ay=y<0?-y:y;
 if(ax+ay==0)return 0;
 double z=ax>ay?ay/ax:ax/ay;
 double a=z*(.7853981634+.273*(1-z))*.9549296586;
 if(ay>ax)a=1.5-a;
 if(x<0)a=3-a;
 if(y<0)a=6-a;
 return a>=6?0:a;
}
static RGB hueRGB(double h){
 static const RGB stops[]={0xff0000,0xffff00,0x00ff00,0x00ffff,0x0000ff,0xff00ff,0xff0000};
 int i=(int)h;
 if(i<0||i>=6)return 0xff0000;
 return mix(stops[i],stops[i+1],h-i);
}
static void colorsSync(void){
 if(cfg.fx==7)colorSlot=0;
 for(int i=0;i<3;i++){
  RGB c=cfg.colors[i];
  if(c==colorSeen[i])continue;
  colorSeen[i]=c;
  int r=c>>16,g=(c>>8)&255,b=c&255;
  int hi=r>g?r:g,lo=r<g?r:g;
  if(b>hi)hi=b;
  if(b<lo)lo=b;
  double d=hi-lo;
  colorV[i]=hi/255.;
  colorS[i]=hi?d/hi:0;
  if(d>0){
   double h=hi==r?(g-b)/d:hi==g?2+(b-r)/d:4+(r-g)/d;
   colorH[i]=h<0?h+6:h;
  }
 }
}
static void colorBlit(int x,int y,int w,int h,RGB *pixels){
 int info[10]={40,w,-h,0x200001,0,w*h*4,0,0,0,0};
 api_StretchDIBits(dc,x,y,w,h,0,0,w,h,pixels,info,0,0xcc0020);
}
static void colorsPanel(void){
 static RGB ring[163*163],tracks[2][193*8];
 static int built;
 colorsSync();
 int i=colorSlot;
 RGB c=cfg.colors[i],hue=hueRGB(colorH[i]);
 box(236,413,424,225,18,CARD);
 label(254,423,160,24,1,MUTED,L"RENK PALETİ",0);
 label(551,423,92,24,1,ACC,L"Paleti sıfırla",1);
 if(!built){
  for(int y=-81;y<=81;y++)for(int x=-81;x<=81;x++){
   int rr=x*x+y*y;
   double alpha=clip((6480-rr)/160.)*clip((rr-2756)/106.);
   ring[(y+81)*163+x+81]=mix(CARD,hueRGB(ringHue(x,-y)),alpha);
  }
  built=1;
 }
 colorBlit(254,456,163,163,ring);
 box(293,495,84,84,84,c);
 int lum=299*(int)(c>>16)+587*(int)((c>>8)&255)+114*(int)(c&255);
 label(293,524,84,26,1,lum>147000?0x0e1016:0xffffff,hex(c),1);
 double a=colorH[i]*1.0471975512;
 int px=(int)(335.5+66*sin(a+1.5707963268)),py=(int)(537.5-66*sin(a));
 box(px-8,py-8,16,16,16,0x10121a);
 box(px-7,py-7,14,14,14,0xffffff);
 box(px-4,py-4,8,8,8,hue);
 int n=cfg.fx==7?1:3;
 for(int j=0;j<n;j++){
  int x=441+j*69,w=n==1?201:63;
  box(x,455,w,29,10,j==i?WHITE:0x30343e);
  box(x+2,457,w-4,25,9,CARD);
  box(x+4,459,w-8,21,7,cfg.colors[j]);
 }
 for(int j=0;j<2;j++){
  int y=492+j*44;
  double f=j?colorV[i]:colorS[i];
  label(444,y,129,21,1,WHITE,j?L"Renk değeri":L"Doygunluk",0);
  label(588,y,55,21,1,MUTED,number((int)(100*f+.5),L"%"),1);
  RGB from=j?0:0xffffff,to=j?mix(0xffffff,hue,colorS[i]):hue;
  for(int x=0;x<=192;x++){
   RGB tint=mix(from,to,x/192.);
   for(int row=0;row<8;row++)tracks[j][193*row+x]=tint;
  }
  colorBlit(445,y+26,193,8,tracks[j]);
  int x=445+(int)(f*192+.5);
  box(x-8,y+22,16,16,16,0x10121a);
  box(x-7,y+23,14,14,14,WHITE);
  box(x-4,y+26,8,8,8,mix(from,to,f));
 }
 for(int j=0;j<9;j++)box(441+23*j,596,17,20,7,colorPresets[j]);
}
static void colorsEnd(void){colorDrag=0;}
static void colorsMove(int x,int y){
 if(!colorDrag)return;
 int i=colorSlot;
 if(colorDrag==1){
  if(x==335&&y==537)return;
  colorH[i]=ringHue(x-335,537-y);
  if(colorS[i]==0)colorS[i]=1;
  if(colorV[i]==0)colorV[i]=1;
 }else if(colorDrag==2)colorS[i]=clip((x-445)/192.);
 else colorV[i]=clip((x-445)/192.);
 cfg.colors[i]=colorSeen[i]=mix(0,mix(0xffffff,hueRGB(colorH[i]),colorS[i]),colorV[i]);
}
static int colorsClick(int x,int y){
 if(x<236||x>=660||y<413||y>=638)return 0;
 colorsEnd();colorsSync();
 int r=(x-335)*(x-335)+(y-537)*(y-537);
 if(r>=48*48&&r<=85*85)colorDrag=1;
 else if(x>=435&&x<=647&&y>=510&&y<=534)colorDrag=2;
 else if(x>=435&&x<=647&&y>=554&&y<=578)colorDrag=3;
 else if(x>=441&&x<642&&y>=453&&y<=486)colorSlot=cfg.fx==7?0:(x-441)/69;
 else if(x>=441&&x<642&&y>=593&&y<=620)cfg.colors[colorSlot]=colorPresets[(x-441)/23];
 else if(x>=551&&x<=643&&y>=423&&y<=447){
  for(int j=0;j<3;j++)cfg.colors[j]=themes[cfg.fx][j];
  colorSlot=0;
 }else return 0;
 colorsMove(x,y);
 return 1;
}
