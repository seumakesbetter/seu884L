// A quiet, theme-tinted studio surface. Recompute only when the accent changes.
static void themeBackdrop(void){
 enum {W=340,HGT=221};
 static RGB wash[HGT][W],last;
 static N lastFrame;
 static int lastAnimation=-1;
 N frame=api_GetTickCount64()/180;
 if(last!=ACC||lastAnimation!=backgroundAnimation||(backgroundAnimation&&frame!=lastFrame)){
  last=ACC;
  lastAnimation=backgroundAnimation;lastFrame=frame;
  double q=(frame%48)/48.,open=1-ease((q-.86)/.04)+ease((q-.91)/.08);
  double gaze=.025*sin(frame%70*6.2831853/70.);
  for(int j=0;j<HGT;j++)for(int i=0;i<W;i++){
   double x=i/(double)W,y=j/(double)HGT;
   double light=.067*exp(-sq((x-.74)*3)-sq(y*3.3))+
                .031*exp(-sq((x-.28)*4)-sq((y-.65)*3));
   RGB c=mix(0x0c0e12,last,light);
   if(backgroundAnimation){
    double dx=(x-.58)/.36,dy=(y-.56)/.24;
    double arch=clip(1-dx*dx),lid=mag(dy)-open*.70*arch;
    double iris=sq(dx-gaze)+sq(dy*.75);
    double eye=exp(-sq(lid*5))*clip((1.12-mag(dx))*6)*.12;
    eye+=exp(-sq((iris-.095)*7))*clip((.11-lid)*5)*.11;
    c=mix(c,0xbf2638,eye);
   }
   wash[j][i]=c;
  }
 }
 int h[10]={40,W,-HGT,0x200001,0,W*HGT*4,0,0,0,0};
 api_StretchDIBits(dc,0,54,1020,662,0,0,W,HGT,wash,h,0,0xcc0020);
}

static void ambientEye(int x,int y,int w,int h){
 enum {EW=87,EH=52};
 static RGB eye[EW*EH];
 static N cached=(N)-1;
 N step=api_GetTickCount64()/120;
 if(step!=cached){
  cached=step;
  double q=(step%70)/70.,open=1-ease((q-.86)/.04)+ease((q-.90)/.08);
  for(int j=0;j<EH;j++)for(int i=0;i<EW;i++){
   double a=(i-43.)/38,b=(j-26.)/20.;
   double shape=clip(1-a*a),edge=mag(b)-.65*open*shape;
   double radius=sq(a-.07*sin(step%70*.08976))+sq(b*.8);
   double rim=exp(-sq(edge*5))*clip((1-mag(a))*8)*.32;
   double iris=exp(-sq((radius-.11)*11))*clip(-edge*5)*.35;
   eye[j*EW+i]=mix(0x121419,0xc6223a,rim+iris);
  }
 }
 int info[10]={40,EW,-EH,0x200001,0,EW*EH*4,0,0,0,0};
 api_StretchDIBits(dc,x,y,w,h,0,0,EW,EH,eye,info,0,0xcc0020);
}

// Rounded, stepped logo strokes. The mark is rasterised without temporary GDI objects.
static int brandStroke(double x,double y,double w,double h,double r){
 double a=mag(x)-w+r,b=mag(y)-h+r;
 return sq(a>0?a:0)+sq(b>0?b:0)<=r*r;
}
static int brandLetter(double x,double y){
 if(x<23)
  return (brandStroke(x-11,y-5.5,10,5.5,4.5)&&
          !(x>=6&&y>=4&&y<=7))
      || (brandStroke(x-11,y-12.5,10,5.5,4.5)&&
          !(x<=16&&y>=11&&y<=14));
 if(x<47){
  x-=24;
  return brandStroke(x-10,y-9,10,9,6)&&
   !(x>=5&&x<=15&&y>=4&&y<=7)&&
   !(x>=5&&y>=10.5&&y<=14)&&!(x>18&&y>=14);
 }
 x-=47;
 return (brandStroke(x-10,y-9,10,9,5)&&!(x>=5&&x<=15&&y<13.5))
     ||(x>=0&&x<=20&&y>=0&&y<=6&&(x<=5||x>=15))
     ||(x>=15&&x<20&&y>=10&&y<18);
}
static int brandDigit(int x,int y,unsigned tick){
 static const U rows[2][5]={{7,5,5,5,7},{2,6,2,2,7}};
 int col=x/4;
 int stream=y+1200+(col*17)%43-(int)(tick%(col&1?240:300))*(1+(col&1));
 int digit=(col*7+(stream/6)*13+col*col/5)&1;
 return x%4<3&&stream%6<5&&(rows[digit][stream%6]&(4>>(x%4)));
}
static void themeBrand(void){
 enum {W=162,HGT=44};
 static RGB raster[HGT][W],prev;
 static N last;
 N clock=api_GetTickCount64()/65;
 if(clock!=last||prev!=ACC){
  prev=ACC;last=clock;
  unsigned tick=(unsigned)(clock%1200);
  double q=(clock%80)/80.,open=1-ease((q-.87)/.05)+ease((q-.92)/.08);
  double gaze=1.7*sin(clock%240*6.2831853/240.);
  for(int j=0;j<HGT;j++)for(int i=0;i<W;i++){
   RGB c=0x060709;
   if(i<72){
    double x=i-35.5,y=j-21.5,arch=clip(1-sq(x/30.));
    double dy=mag(y)-open*11*arch;
    double r=sq(x-gaze)+sq(y);
    double lid=clip(1.4-mag(dy))*clip(30.5-mag(x));
    double inside=clip(.5-dy)*clip(30.5-mag(x));
    int binary=brandDigit(i,j,tick);
    double glow=exp(-sq(x/24)-sq(y/13));
    double iris=clip(1.3-mag(r-55)/30.);
    double v=.12*glow+.74*lid;
    v+=inside*(r<26?.02:r<101?.24+.48*iris:.36);
    v+=binary*(.13*glow+inside*(r<26?.02:.39));
    c=mix(c,ACC,v);
    if(inside>.8&&sq(x-gaze+3)+sq(y+3)<3)c=0xecffff;
   }else{
    int x=i-80,y=j-12;
    if(brandLetter(x-2,y-3))c=0x15181b;
    if(brandLetter(x-1,y-2))c=0x24282b;
    if(brandLetter(x,y)){
     int v=69-y+(brandDigit(i,j,tick)?32:0);
     if(!brandLetter(x,y-1))v+=19;
     c=(RGB)v*0x010101;
    }
   }
   raster[j][i]=c;
  }
 }
 colorBlit(6,5,W,HGT,&raster[0][0]);
}
