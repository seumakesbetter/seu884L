#include <assert.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
#define MOCK
#include "seu884L.c"
#undef sin
#undef exp
static N ticks;
static int scenario,sent,reads;
static N clockMock(void){return ticks;}
static void pauseMock(int t){ticks+=t;if(scenario==8||(scenario==9&&ticks>=12500))stop=1;}
static void guidMock(H g){}
static H getList(H a,H b,H c,int d){return (H)1;}
static int item(H a,H b,H c,int i,H d){return !i&&scenario!=1;}
static int detail(H a,H b,H c,int d,H e,H f){
 W path[]=L"hid#VID_05AC&PID_024F&mi_03";
 memcpy((char*)c+4,path,sizeof path);return 1;
}
static H openMock(S a,unsigned flags,int b,H c,int d,int e,H f){return flags&&scenario==2?(H)-1:(H)2;}
static int ok(H a){return 1;}
static U getPP(H a,H b){return 1;}
static U freePP(H a){return 1;}
static int capsMock(H a,H b){unsigned short *c=b;c[0]=1;c[1]=0xff13;c[4]=scenario==3?64:65;return 1;}
static U tx(H a,H b,int n){
 U *p=b;assert(n==65&&!p[0]);
 if(!(sent%10))assert(p[1]==4&&p[2]==32&&p[9]==8);
 if(scenario==7)assert(p[2]==32);else if(sent%10==9)assert(p[1]==4&&p[2]==2);
 sent++;return scenario!=4;
}
static U rx(H a,H b,int n){reads++;((U*)b)[4]=scenario==6?0:scenario==7?255:1;return scenario!=5;}
static unsigned now(void){return ticks;} static unsigned timer(unsigned v){return 0;}
static Profile store;
static int putProfile(H key,S sub,S name,int type,const void *p,int size){
 assert(type==3&&size==sizeof store);memcpy(&store,p,size);return 0;
}
static int readProfile(H key,S sub,S name,int flags,H kind,H dest,H bytes){
 if(flags!=8)return 2;
 memcpy(dest,&store,sizeof store);return 0;
}
static int pathMock(H h,W *dest,int size){S s=L"C:\\RGB Studio\\seu884L.exe";int n=0;while(*s)dest[n++]=*s++;dest[n]=0;return n;}
static S argMock(void){return cmd;}
int main(void){
 api_timeGetTime=now;api_timeBeginPeriod=api_timeEndPeriod=timer;
 api_GetTickCount64=clockMock;api_Sleep=pauseMock;api_HidD_GetHidGuid=guidMock;
 api_SetupDiGetClassDevsW=getList;api_SetupDiEnumDeviceInterfaces=item;
 api_SetupDiGetDeviceInterfaceDetailW=detail;api_SetupDiDestroyDeviceInfoList=ok;
 api_CreateFileW=openMock;api_CloseHandle=ok;api_HidD_GetPreparsedData=getPP;
 api_HidD_FreePreparsedData=freePP;api_HidP_GetCaps=capsMock;
 api_HidD_SetFeature=tx;api_HidD_GetFeature=rx;api_sin=sin;api_exp=exp;
 int expected[]={9,2,3,2,4,5,6,7,10};
 for(fast=0;fast<=1;fast++)for(scenario=0;scenario<9;scenario++){
  running=state=1;stop=count=sent=reads=ticks=0;job=cfg;worker(0);
  assert(!running&&state==expected[scenario]);
  if(!scenario&&fast)assert(count==304&&sent==3040);else if(!scenario)assert(sent==1000&&reads==200&&count==100);
  if(scenario==8)assert(sent==10&&count==1);
  if(scenario==7)assert(sent==10&&!count);
 }
 showing=1;running=0;proc(0,513,0,(560ULL<<16)|720);assert(!running);
 ticks=9000;proc(0,256,27,0);assert(ticks-introStart==INTRO_MS);
 intro(810);assert(screenPixels[260][340]!=0);intro(2600);assert(!screenPixels[260][340]);puts("Intro checks OK");
 puts("18 mock tests OK");
 api_RegSetKeyValueW=putProfile;api_RegGetValueW=readProfile;
 api_GetModuleFileNameW=pathMock;api_GetCommandLineW=argMock;
 assert(startupCommand()&&trayLaunch());
 assert(same(cmd,L"\"C:\\RGB Studio\\seu884L.exe\" --tray"));
 cfg.fx=4;cfg.colors[2]=0x12abcd;cfg.bright=61;fast=1;liveWanted=1;
 Config desired=cfg;origin=ticks-4500;saveProfile();assert(validProfile(store));
 cfg.fx=0;cfg.colors[2]=0;fast=liveWanted=0;ticks=50;restoreProfile();
 assert(liveWanted&&fast&&ticks-origin==4500&&!memcmp(&cfg,&desired,sizeof cfg));
 store.data.fx=MODE_LIMIT;assert(!validProfile(store));
 assert(colorsClick(460,469));colorsClick(410,537);colorsEnd();assert(colorSlot==0);
 assert(colorsClick(515,469));assert(colorSlot==1);
 assert(colorsClick(445,601)&&cfg.colors[1]==colorPresets[0]);
 for(int i=0;i<2;i++){
  scenario=9;continuous=running=1;stop=count=sent=reads=ticks=0;cfg.fx=i?7:4;
  origin=0;publish();worker(0);assert(state==10&&ticks>=12500);
  if(i)assert(sent>=10&&sent<=150);else assert(count>240);
 }
 puts("Profile, auto-start arguments, color wheel and continuous mode OK");
 // A cable removal can fail either the write or the reply of an active frame.
 for(int failure=4;failure<=5;failure++){
  scenario=failure;continuous=running=liveWanted=1;stop=count=sent=reads=ticks=0;nextTry=0;
  cfg=desired;origin=0;publish();worker(0);
  assert(!running&&state==failure&&liveWanted);
  assert(!reconnectDue(ticks));N due=nextTry;
  assert(!reconnectDue(due-1)&&reconnectDue(due));
  // Remain unplugged through more than the old ten-retry limit.
  for(int attempt=0;attempt<15;attempt++){
   scenario=1;running=state=1;worker(0);assert(state==2&&liveWanted);
   assert(!reconnectDue(due));due+=2500;assert(reconnectDue(due));
  }
  scenario=9;stop=count=sent=reads=ticks=0;running=1;publish();worker(0);
  assert(sent>0&&count>0&&!memcmp(&cfg,&desired,sizeof cfg));
  state=4;assert(!reconnectDue(due));liveWanted=0;assert(!reconnectDue(due+2500)&&!nextTry);
 }
 puts("Disconnect, 15 missing-device retries, profile resume and manual stop OK");
}
