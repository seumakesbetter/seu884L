typedef unsigned char U;
typedef unsigned int RGB;
typedef __WCHAR_TYPE__ W;
typedef struct {int id,x,y,w; const W *label;} Key;
static const Key keys[]={
#include "layout.h"
};
typedef struct {int fx,speed,density,bright,reverse; RGB colors[3];} Config;
static double clip(double v){return v<0?0:v>1?1:v;}
static double noise(unsigned n){
 n=(n^(n>>16))*0x7feb352dU;n=(n^(n>>15))*0x846ca68bU;
 return (n^(n>>16))/4294967296.;
}
static RGB mix(RGB a,RGB b,double v){
 RGB c=0;v=clip(v);
 for(int j=0;j<=16;j+=8)c|=(RGB)(((a>>j)&255)*(1-v)+((b>>j)&255)*v+.5)<<j;
 return c;
}
#include "extra.h"
#include "motion.h"
enum { STUDIO_MODE=38, MODE_LIMIT=39 };
static const int studioEffects[]={0,2,3,4,5,6,7,16,17,18,19,20,21,23,26,27,28,29,30,31,32,33,34,35,36,37};
#define STUDIO_EFFECTS (sizeof studioEffects/sizeof studioEffects[0])
static _Atomic unsigned studioPair=3u|(4u<<8);
static int validStudioPair(unsigned pair){return (pair&255)<STUDIO_EFFECTS&&(pair>>8)<STUDIO_EFFECTS;}
static int spectrum(int id){return id==24||id==25;}
static _Atomic unsigned long long rainbowMask;
static int rainbowAllowed(int id){return id!=STUDIO_MODE&&id!=8&&id!=13&&id!=14&&id!=15&&id!=22&&!spectrum(id)&&id>=0&&id<MODE_LIMIT;}
static int useRGB(int id){return rainbowAllowed(id)&&((rainbowMask>>id)&1);}
static RGB rainbow(double phase){
 static const RGB stops[]={0xff0000,0xffee00,0x00ff22,0x00eaff,0x2300ff,0xff00c8,0xff0000};
 phase-= (int)phase;if(phase<0)phase+=1;
 double f=phase*6;int j=(int)f;
 if(j>=6)return stops[0];
 return mix(stops[j],stops[j+1],f-j);
}
#include "palettes.h"
static RGB baseColorWithPalette(Config p,Key k,double time,int automatic){
 if(p.fx==STUDIO_MODE){
  unsigned pair=studioPair;
  if(!validStudioPair(pair))pair=3u|(4u<<8);
  Config a=p,b=p;
  a.fx=studioEffects[pair&255];b.fx=studioEffects[pair>>8];
  a.density=b.density=64;
  return mix(baseColorWithPalette(a,k,time,0),baseColorWithPalette(b,k,time,0),p.density*.01);
 }
 double x=(k.x+k.w*.5-15)/656.,y=k.y/219.,d=p.density*.01;
 double t=time*(.25+.015*p.speed),v=0,b=1;
 if(p.reverse){if(p.fx<3)y=1-y;else x=1-x;}
 if(p.fx==24||p.fx==25){
  double pos=p.fx==24?x*(.5+d*1.55):0;
  return mix(0,rainbow(pos-t*.18),p.bright*.01);
 }
 int rgb=automatic&&useRGB(p.fx);
 double phase=x*.75-t*.17;
 if(rgb)for(int j=0;j<3;j++)p.colors[j]=rainbow(phase+.13*j);
 unsigned col=(unsigned)(x*16+.5);
 switch(p.fx){
 case 0:{
  double z=t*4+y*5;
  double flame=.18*sin(23*x+z+sin(9*x-t*2))+.11*sin(x*49+z*1.7)+.08*sin(8*t+x*74+y*4);
  v=clip(y*.87+d*.56-.25+flame);b=clip(v*2.8);break;}
 case 1:{
  double step=t*(.23+.27*d),a=step-(int)step;
  unsigned seed=(int)step+11;
  double base=.2+.6*noise(seed),path=base+.08*sin(y*12+seed)+.1*(y-.5);
  double u=(x-path)*22,w=(x-base+.29*(y-.35))*26;
  double arc=exp(-u*u)+.68*exp(-w*w)*clip((y-.32)*8);
  v=clip(arc*1.6*exp(-a*6)*clip((a*16-y)*3)); b=.26+.74*clip(v*4);break;}
 case 2:{
  double z=t*(.55+.48*noise(col+80))+noise(col+3)*10;
  double gap=3.6-d*2.2,head=(z/gap-(int)(z/gap))*gap;
  double diff=head-y;
  v=diff<0?exp(18*diff):exp(-5*diff);b=.28+.72*clip(v*4);break;}
 case 3:v=.5+.5*sin(6.28*(x*(.5+2*d)-t*.34)+y*2);break;
 case 4:v=.5+.5*sin(6*x+1.7*t+sin(x*9-t)+y*3);b=.5+.5*clip(.5+d*sin(y*5+x*12-t));break;
 case 5:{double s=.5+.5*sin(noise(k.id)*80+t*(1+noise(k.id+99)*3));v=s*s*s*s; b=clip(.1+v*(.2+d*2));break;}
 case 6:v=x;break;
 case 8:case 9:case 10:case 11:case 12:case 13:case 15:
  {RGB c=livePixels[k.id];
   if(rgb){
    unsigned peak=c&255;if(((c>>8)&255)>peak)peak=(c>>8)&255;if((c>>16)>peak)peak=c>>16;
    c=mix(0,rainbow(phase+y*.16),peak/255.);
   }
   return mix(0,c,p.bright*.01);}
 case 14:return mix(0,flagPixel(k,p.reverse?-t:t,d),p.bright*.01);
 case 16:v=.5+.5*sin(t*2.4);b=.07+.93*v;v=clip(v*d*1.6);break;
 case 17:{double a=2*x-1,z=y-.5;v=.5+.5*sin((a*a+z*z)*(9+d*16)-t*4);b=.12+.88*v*v;break;}
 case 18:{double s=t*.35+x*1.4+noise(col+41)*.14;s-= (int)s;v=clip(1-s*(2.2-d));b=v*v;break;}
 case 19:v=.5+.5*sin(x*11+y*3+t*2+2*sin(y*6-t));b=.5+.5*clip(.5+d*sin(t*2.8-x*24));break;
 case 20:{double s=t*.5+noise(5+col)*17;s-=(int)s;v=clip(1-(s*1.9-y)*2.9);b=s*1.9<y?.02:v*(.45+.55*d);break;}
 case 21:{double a=x-(.5+.49*sin(t*1.9));v=exp(-a*a*(200-160*d));b=.035+.965*v;break;}
 case 23:{double z=x*2.4+y+t*.55;int j=(int)z;v=z-j;return mix(0,mix(p.colors[j%3],p.colors[(j+1)%3],v),(.7+.3*sin(9*z)*d)*p.bright*.01);}
 default:if(p.fx>=26)motion(p.fx,x,y,t,d,k.id,&v,&b);break;
 }
 RGB c=v<.5?mix(p.colors[0],p.colors[1],2*v):mix(p.colors[1],p.colors[2],2*v-1);
 return mix(0,c,b*p.bright*.01);
}
static RGB baseColor(Config p,Key k,double time){return baseColorWithPalette(p,k,time,1);}
#include "layers.h"
#include "calibration.h"
// Each row includes the Windows report ID.
static void frame(Config p,double t,U out[10][65]){
 for(int i=0;i<10;i++)for(int j=0;j<65;j++)out[i][j]=0;
 int test=checking,rbg=swapGB,level=blueLevel;
 out[0][1]=4;out[0][2]=32;out[0][9]=8;
 for(int i=0;i<83;i++){
  U *q=&out[1+i/16][1+4*(i%16)];RGB c=test?checkColor(keys[i]):balanceColor(render(p,keys[i],t),level);
  q[0]=keys[i].id;q[1]=c>>16;q[2]=rbg?c:c>>8;q[3]=rbg?c>>8:c;
 }
 out[9][1]=4;out[9][2]=2;
}
