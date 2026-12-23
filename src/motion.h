// Continuous functions of elapsed time. No frame history or per-key allocations.
static double cycle(double x){double f=x-(int)x;return f<0?1+f:f;}
static double wave(double x){return .5+.5*sin(x);}
static double spot(double x,double width){return exp(-width*x*x);}
static void motion(int id,double x,double y,double t,double d,unsigned key,double *h,double *lum){
 double u=x*2-1,w=y*2-1,r=u*u+.55*w*w,v=0,b=1;
 switch(id){
 case 26:{ // Molten islands
  double a=x*8+1.3*sin(y*4+t),z=y*4+.8*sin(x*5-t);
  v=clip(.46+(.2+d*.16)*(sin(a+t)+sin(z-t*.65)+sin(a+z-t*.48)));
  b=.3+.7*v;break;}
 case 27:{ // Two orbiting beams
  double a=t*1.95+r*2,dx=.72*sin(a),dy=.76*sin(a+1.5707963);
  double p=exp(-(12-9*d)*norm2(u-dx,w-dy)),q=exp(-(12-9*d)*norm2(u+dx,w+dy));
  v=.5+.5*(p-q);b=.04+.96*clip(p+q);break;}
 case 28:{ // Sun through the horizon
  double sun=.48+.42*sin(t*.86),ray=spot(x-sun,36)*(1-y);
  v=clip(y*.88+ray+.15*sin(6*x-t)+.22*d*sin(14*x-4*t+8*y));b=.56+.44*v;break;}
 case 29:{ // Snow with drifting lanes
  double lane=(int)(x*18),q=cycle(t*(.21+.19*noise(lane+34))+noise(lane+8));
  double z=q*1.55-.3-y;
  v=spot(z,75-55*d);b=.09+.91*v;break;}
 case 30:{ // Helix
  double a=12*x-3*t,p=spot(w-.8*sin(a),20-16*d),q=spot(w+.8*sin(a),20-16*d);
  v=.5+.5*(p-q)+.35*p*q;b=.055+.945*clip(p+q);break;}
 case 31:{ // Diagonal light gates
  double q=cycle(2*x+absd(w)*.38-t*.66);
  v=q;b=.05+.95*spot(q-.66,95-78*d);break;}
 case 32:{ // Fireflies
  double a=t*(1.2+noise(key+98)*2)+noise(key)*29;
  v=wave(a);b=.025+.975*spot(1-v,100-94*d)*wave(t*.93+key*12);break;}
 case 33:{ // Ripple interference
  double p=sin(18*norm2(u-.46,w*.4)-t*4),q=sin(17*norm2(u+.46,w*.4)-t*3);
  v=.5+.25*(p+q);b=.15+.85*clip(v*(.5+d));break;}
 case 34:{ // Magnetic curtain
  double a=t*.9;v=wave(11*x+sin(a+5*y)*2.8+sin(a*2+7*x)+y*4);
  b=.16+.84*clip(v*(.6+d));break;}
 case 35:{ // Sweep with a bright leading edge
  double a=t*2.2,p=u*sin(a)+w*sin(a+1.57079633),q=w*sin(a)-u*sin(a+1.57079633);
  v=spot(q,36-31*d)*clip(2*p+.4);b=.075+.925*clip(v+.6*exp(-16*r));break;}
 case 36:{ // Bursts at deterministic locations
  for(unsigned i=0;i<3;i++){
   double z=t*.66+i*.333333;unsigned n=(unsigned)z*3+i;
   double f=cycle(z),rr=norm2((x-noise(n+43))*1.55,y-noise(n+139));
   double p=spot(rr-f*f,130-98*d)*(1-f*f);
   if(p>b-1){b=1+p;v=clip(1-f+.18*noise(n));}
  }b=.04+.96*(b-1);break;}
 case 37:{ // Alternating tiles
  double cell=(int)(x*9)+(int)(y*5+.5);
  v=wave(3.14159265*cell+3*t+sin(x*8-t)*d*2);b=.18+.82*v;break;}
 }
 *h=clip(v);*lum=clip(b);
}
