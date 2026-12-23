#include "maze.h"
API(H,GetDC,H);API(int,ReleaseDC,H,H);
API(H,CreateDIBSection,H,H,unsigned,H,H,unsigned);
API(int,GdiFlush,void);API(int,SetBrushOrgEx,H,int,int,H);
API(int,CoInitializeEx,H,int);API(void,CoUninitialize,void);
API(int,CoCreateInstance,H,H,int,H,H);
API(H,CreatePopupMenu,void);API(int,AppendMenuW,H,int,N,S);
API(int,GetCursorPos,H);API(int,TrackPopupMenu,H,unsigned,int,int,int,H,H);
API(int,DestroyMenu,H);
#include "react.h"
static int sourceOK,sourceID=-1,measured;
static N lastPeak;
static double envelope,average;
static int isScreen(int id){return id==8;}
static H surf,bmp,oldBmp;
static RGB *px;
static void closeSurface(void){
 if(surf){if(oldBmp)api_SelectObject(surf,oldBmp);api_DeleteDC(surf);}
 if(bmp)api_DeleteObject(bmp);
 bmp=surf=oldBmp=0;px=0;
}
// The reduced primary display stays in RAM for sampling only.
static int capture(void){
 H src=api_GetDC(0);if(!src)return 0;
 if(!surf){
  int info[10]={40,320,-180,0x200001,0,0,0,0,0,0};
  surf=api_CreateCompatibleDC(src);
  bmp=api_CreateDIBSection(src,info,0,&px,0,0);
  if(!surf||!bmp||!px){closeSurface();api_ReleaseDC(0,src);return 0;}
  oldBmp=api_SelectObject(surf,bmp);
  api_SetStretchBltMode(surf,4);api_SetBrushOrgEx(surf,0,0,0);
 }
 int ok=api_StretchBlt(surf,0,0,320,180,src,0,0,api_GetSystemMetrics(0),api_GetSystemMetrics(1),0xcc0020);
 api_GdiFlush();api_ReleaseDC(0,src);return ok;
}
static RGB zone(int x,int y,int radius){
 int count=0,r=0,g=0,b=0;
 for(int j=y-radius;j<=y+radius;j+=2)for(int i=x-radius;i<=x+radius;i+=2){
  if(i<0||j<0||i>=320||j>=180)continue;
  RGB c=px[320*j+i];r+=(c>>16)&255;g+=(c>>8)&255;b+=c&255;count++;
 }
 if(!count)return 0;
 return (RGB)(r/count)<<16|(RGB)(g/count)<<8|(b/count);
}
static void ambient(N now){
 for(int i=0;i<83;i++){
  Key k=keys[i];int x=(int)((k.x+k.w*.5)*319/686),y=(k.y+15)*179/249;
  RGB c=zone(cfg.reverse?319-x:x,y,4+cfg.density/7);
  RGB output=c;
  livePixels[k.id]=mix(livePixels[k.id],output,.12+cfg.speed*.0088);
 }
}
// Windows Core Audio endpoint meter. No microphone or raw audio buffers.
static H meter;
typedef struct{unsigned d;unsigned short s,t;U b[8];} Guid;
#define METHOD(obj,slot) ((*(H**)(obj))[slot])
static void releaseCOM(H obj){if(obj)((unsigned(*)(H))METHOD(obj,2))(obj);}
static H getMeter(void){
 Guid cls={0xbcde0395,0xe52f,0x467c,{0x8e,0x3d,0xc4,0x57,0x92,0x91,0x69,0x2e}};
 Guid en={0xa95664d2,0x9614,0x4f35,{0xa7,0x46,0xde,0x8d,0xb6,0x36,0x17,0xe6}};
 Guid mi={0xc02216f6,0x8c67,0x4b5b,{0x9d,0x00,0xd0,0x08,0xe7,0x3e,0x00,0x64}};
 H e=0,dev=0,m=0;
 if(api_CoCreateInstance(&cls,0,1,&en,&e)<0||!e)return 0;
 if(((int(*)(H,int,int,H))METHOD(e,4))(e,0,1,&dev)>=0&&dev){
  ((int(*)(H,H,int,H,H))METHOD(dev,3))(dev,&mi,1,0,&m);
  releaseCOM(dev);
 }
 releaseCOM(e);return m;
}
static void visualizer(double input){
 // All columns attack on this sample. No history queue, only a release envelope.
 double v=clip(input*(.38+cfg.density*.028));measured=(int)(clip(input)*100);
 average=.925*average+.075*v;
 double hit=clip((v-average)*2.4);
 double peak=clip(v*.84+hit*.54);
 envelope=peak>envelope?peak:peak+(envelope-peak)*(.92-.005*cfg.speed);
 if(envelope<.004)envelope=0;
 for(int i=0;i<83;i++){
  Key k=keys[i];double x=(k.x+k.w*.5)/686.,y=k.y/219.;
  if(cfg.reverse)y=1-y;
  double a=clip(envelope*(1.16-.62*absd(x-.5))+.22*hit);
  double power=clip((a+y-1)*5.5+1)*clip(a*13);
  RGB c=y>.5?mix(cfg.colors[1],cfg.colors[0],2*y-1):mix(cfg.colors[2],cfg.colors[1],2*y);
  livePixels[k.id]=mix(0,c,power);
 }
}
static void updateSource(N now){
 int id=(inTray&&!running&&!liveWanted)?-1:cfg.fx;
 if(id!=sourceID){
  if(meter){releaseCOM(meter);meter=0;}
  closeSurface();sourceID=id;lastPeak=0;sourceOK=0;
  average=envelope=0;resetKeys();
  for(int i=0;i<128;i++)livePixels[i]=0;
 }
 if(isScreen(id)){
  sourceOK=capture();if(sourceOK)ambient(now);else for(int i=0;i<128;i++)livePixels[i]=0;
 }else if(id==9){
  if(!meter&&(!lastPeak||now-lastPeak>2500)){meter=getMeter();lastPeak=now;}
  float v=0;sourceOK=meter&&((int(*)(H,float*))METHOD(meter,3))(meter,&v)>=0;
  if(!sourceOK&&meter){releaseCOM(meter);meter=0;}
  visualizer(sourceOK?v:0);
 }else if(arcade(id))playMaze(now);
 else if(reactive(id))playKeys(api_timeGetTime());
}
