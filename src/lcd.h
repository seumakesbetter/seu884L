#include "gif.h"
API(int,GetOpenFileNameW,H);
API(int,GetFileSizeEx,H,N*);
API(int,ReadFile,H,H,unsigned,unsigned*,H);
API(int,WriteFile,H,H,unsigned,unsigned*,H);
API(unsigned,GetLastError,void);
API(H,CreateEventW,H,int,int,S);
API(int,CancelIoEx,H,H);
API(int,GetOverlappedResult,H,H,unsigned*,int);
API(unsigned,WaitForSingleObject,H,unsigned);
typedef struct{
 unsigned size;H owner,instance;S filter;W *custom;unsigned maxCustom,filterIndex;
 W *file;unsigned maxFile;W *title;unsigned maxTitle;S initial,caption;unsigned flags;
 unsigned short offset,extension;S ext;H data,hook,templ,reserved;unsigned dw,flagsEx;
} OpenDialog;
_Static_assert(sizeof(OpenDialog)==152,"OPENFILENAMEW layout");
static W gifPath[1024];
static int gifSize,pausedLCD,uploadBusy,expectedChunks,screenMsg;
static N nextFrame;
static _Atomic int lcdDone,lcdStatus,transferred;
static int chooseGIF(void){
 static W path[1024];path[0]=0;
 OpenDialog d={.size=sizeof d,.owner=window,.filter=L"GIF (*.gif)\0*.gif\0",.file=path,.maxFile=1024,.flags=0x8180c,.ext=L"gif"};
 if(!api_GetOpenFileNameW(&d))return 0;
 frameCount=gifSize=0;
 H f=api_CreateFileW(path,0x80000000,1,0,3,0x80,0);
 if(f==(H)-1)return 4;
 N size=0;unsigned n=0;int rc=4;
 if(api_GetFileSizeEx(f,&size)&&size){
  if(size>MAXGIF)rc=3;
  else{
   if(api_ReadFile(f,gifData,(unsigned)size,&n,0)&&n==size){
    rc=decodeGIF(n);
    if(rc==1){
     gifSize=n;firstFrame=playhead=0;lastFrame=frameCount-1;
     pausedLCD=0;nextFrame=0;
     int j=0;do{gifPath[j]=path[j];}while(path[j++]);
    }
   }
  }
 }
 api_CloseHandle(f);return rc;
}
static int lcdIO(H h,int write,U *p,unsigned size){
 struct {N status,bytes,offset;H event;} ov={0};
 ov.event=api_CreateEventW(0,1,0,0);if(!ov.event)return 0;
 unsigned n=0;
 int ok=write?api_WriteFile(h,p,size,&n,&ov):api_ReadFile(h,p,size,&n,&ov);
 if(!ok&&api_GetLastError()==997){
  if(api_WaitForSingleObject(ov.event,5000)==0)ok=api_GetOverlappedResult(h,&ov,&n,0);
  else{api_CancelIoEx(h,&ov);api_GetOverlappedResult(h,&ov,&n,1);}
 }
 api_CloseHandle(ov.event);return ok&&n==size;
}
static int lcdCmd(H h,U *cmd){
 for(int i=0;i<10;i++){
  api_Sleep(15);
  if(!api_HidD_SetFeature(h,cmd,65))return 0;
  U response[65]={0,cmd[1],cmd[2],cmd[3],cmd[4]};
  api_Sleep(15);
  if(!api_HidD_GetFeature(h,response,65))return 0;
  if(response[4]!=255)return response[4]==1;
 }
 return 0;
}
static int sendLCD(H control,H lcd,int chunks){
 static U packet[4097];
 U reply[65],begin[65]={0,4,24},select[65]={0,4,114},commit[65]={0,4,2};
 select[9]=chunks&255;select[10]=chunks>>8;
 if(!lcdCmd(control,begin)||!lcdCmd(control,select))return 7;
 for(int i=0;i<chunks;i++){
  for(int j=0;j<4096;j++)packet[1+j]=lcdBlob[4096*i+j];
  if(!lcdIO(lcd,1,packet,sizeof packet)||!lcdIO(lcd,0,reply,sizeof reply))return 8;
  transferred=i+1;
 }
 return lcdCmd(control,commit)?9:10;
}
static unsigned uploadLCD(H unused){
 int result=6;
 for(int i=0;i<500&&running;i++)api_Sleep(10);
 if(!running){
  H ctrl=openInterface(1),bulk=ctrl?openInterface(2):0;
  if(ctrl&&bulk)result=sendLCD(ctrl,bulk,expectedChunks);
  if(bulk)api_CloseHandle(bulk);
  if(ctrl)api_CloseHandle(ctrl);
 }
 lcdStatus=result;lcdDone=1;return 0;
}
static void beginUpload(void){
 if(!frameCount||uploadBusy)return;
 if(api_MessageBoxW(window,tr(L"Klavyedeki GIF değişecek. Eski GIF geri okunamaz. USB kablosunu çıkarmayın. Devam edilsin mi?"),L"seu884L LCD",0x134)!=6)return;
 expectedChunks=buildBlob();if(!expectedChunks)return;
 transferred=lcdDone=0;screenMsg=5;uploadBusy=1;stop=1;
 H h=api_CreateThread(0,0,uploadLCD,0,0,0);
 if(h)api_CloseHandle(h);else{lcdStatus=6;lcdDone=1;}
}
