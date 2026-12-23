// Live colors are produced by the UI timer, never by the HID transport.
static _Atomic RGB livePixels[128];
static double norm2(double a,double b){return a*a+b*b;}
static double absd(double x){return x<0?-x:x;}
static RGB flagPixel(Key k,double time,double strength){
 double x=(k.x+k.w*.5)/40.,y=(k.y-7)/41.;
 double wave=sin(x*.55-time*2.1);
 double u=x-6.8,v=y-2.67-.18*wave*strength;
 double outer=clip((4.85-norm2(u,v))*.9+.45);
 double cut=clip((norm2(u-.73,v)-3.12)*.98+.52);
 double a=x-10.32;
 // Implicit five-point star with one point facing the hoist.
 double ray=a*(a*a*a*a-10*a*a*v*v+5*v*v*v*v);
 double r=a*a+v*v;
 double star=clip(4.2*(.93-r-.83*ray/(r*r+.07))+.22);
 double cloth=.91+strength*(.12*wave+.05*sin(x*.84-time*2+y*.3));
 return mix(0,mix(0xe60020,0xfffbf4,clip(outer*cut+star)),cloth);
}
