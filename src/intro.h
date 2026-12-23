// Procedural 98 x 60 binary display, 32-bit BGRX scan lines.
#define INTRO_MS 2600
static RGB screenPixels[600][980];
static double ease(double t){
 double a=clip(t);return a*a*(3-2*a);
}
static double sq(double a){return a*a;}
static double mag(double a){return a<0?-a:a;}
static RGB ember(double a){
 unsigned r=255*clip(a*1.50),g=255*clip(.04*a+1.5*clip(a-.69)),b=255*clip(.115*a+1.24*clip(a-.72));
 return (r<<16)|(g<<8)|b;
}
static void intro(int ms){
 static const U bits[2][7]={{14,17,19,21,25,17,14},{4,12,4,4,4,4,14}};
 static const U logo[7][7]={{0,0,15,16,14,1,30},{0,0,14,17,31,16,15},{0,0,17,17,17,17,15},{14,17,17,14,17,17,14},{14,17,17,14,17,17,14},{2,6,10,18,31,2,2},{16,16,16,16,16,16,31}};
 double t=ms*.001,fade=ease(t/.22)*(1-ease((t-2.31)/.29));
 double open=ease((t-.12)/.45)-ease((t-1.11)/.135)+ease((t-1.31)/.235)-ease((t-2.19)/.29);
 double gaze=1.8*(ease((t-.58)/.17)-ease((t-1.18)/.17));
 for(int i=0;i<60;i++)for(int j=0;j<98;j++){
  double x=j-48.5,y=i-25.5;
  unsigned seed=i*98+j;
  double rand=noise(seed),wave=sin(t*3.3+j*.33-i*.38);
  int bit=noise(seed+5903*(int)(t*(1.2+rand*2)+noise(j)*10))>.5;
  double field=exp(-sq(x/41)-sq((y-3)/24));
  double stream=exp(-sq((i-85*noise(j+124)+20-16*t)/6));
  double light=(.04+.19*rand*rand+.085*wave+.45*stream)*(.22+.78*field);
  double arch=clip(1-sq(x/25.5));
  double lid=2.2*arch;
  double top=lid-11.8*open*arch,bottom=lid+6.7*open*arch;
  double range=clip((25.6-mag(x))*1.4);
  double mask=range*clip(y-top+.53)*clip(bottom-y+.53);
  double edge=range*(exp(-sq((y-top)/.86))+.62*exp(-sq((y-bottom)/.79)));
  double dx=x-gaze,r2=sq(dx)+sq(y);
  double spokes=sin(2.1*dx+3*y)*sin(4*dx-y+t*2);
  double iris=.32+.23*rand+.14*spokes+.33*exp(-sq((r2-45)/10));
  double body=(r2>62?.89+.15*rand-.27*sq(x/25):r2<18?.025:iris);
  if(sq(dx+2.7)+sq(y+2.8)<1.7||sq(dx-2.8)+sq(y-2.4)<.45)body=1.45;
  double halo=exp(-sq(x/23)-sq(y/10))*.24*open;
  light=(light+halo)*(1-mask)+mask*body+.59*edge;
  light*=fade*(.91+.09*rand);
  RGB bg=ember(light*.18),cell=ember(light*.39),ink=ember(light*1.52);
  for(int v=0;v<10;v++){
   int row=v>=1&&v<=7?bits[bit][v-1]:0;
   for(int u=0;u<10;u++){
    int glyph=u>=2&&u<=6&&(row&(1<<(6-u)));
    screenPixels[i*10+v][j*10+u]=glyph?ink:(v==9||u==9?bg:cell);
   }
  }
 }
 for(int side=-1;side<=1;side+=2)for(int q=0;q<36;q++){
  int x=490+side*(296-q);
  for(int dir=-1;dir<=1;dir+=2){
   int y=260+dir*128;
   screenPixels[y][x]=ember(.77*fade);
   screenPixels[y-dir*q][490+side*296]=ember(.77*fade);
  }
 }
 for(int x=200;x<780;x+=2)screenPixels[140+(int)(t*94)][x]=ember(.39*fade);
 double a=fade*ease((t-.31)/.41);
 for(int n=0;n<7;n++)for(int v=0;v<28;v++)for(int u=0;u<20;u++)
  if(logo[n][v/4]&(16>>(u/4)))screenPixels[436+v][384+32*n+u]=ember(1.26*a);
 for(int s=-1;s<=1;s+=2)for(int u=0;u<86;u++)
  screenPixels[449][490+s*(130+u)]=ember(a*.62*(1-u/86.));
}
