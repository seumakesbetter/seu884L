#include <math.h>
#include <assert.h>
#include <stdio.h>
#include <string.h>
#define MOCK
#include "seu884L.c"
static int writes,reads,commands,failAt,failWrite,busy;
static void nap(int ms){}
static int success(H h){return 1;}
static H event(H h,int a,int b,S name){return (H)1;}
static unsigned error(void){return 5;}
static U ctrl(H h,H data,int n){
 U *p=data;assert(n==65&&p[0]==0&&p[1]==4);
 if(!commands)assert(p[2]==24);
 else if(commands==1)assert(p[2]==114&&p[3]==0&&word(p+9)==expectedChunks);
 else assert(p[2]==2&&writes==expectedChunks&&reads==writes);
 commands++;return 1;
}
static U ack(H h,H data,int n){((U*)data)[4]=busy?255:1;return 1;}
static int writeLCD(H h,H data,unsigned n,unsigned *written,H ov){
 assert(n==4097&&!*(U*)data&&!memcmp((U*)data+1,lcdBlob+writes*4096,4096));
 *written=n;writes++;return !failWrite;
}
static int readLCD(H h,H data,unsigned n,unsigned *read,H ov){
 assert(n==65&&writes==reads+1);*read=n;reads++;return reads!=failAt;
}
int main(int argc,char **argv){
 unsigned n=fread(gifData,1,MAXGIF,stdin);
 int result=decodeGIF(n);
 if(result!=1)return result;
 lastFrame=frameCount-1;
 expectedChunks=buildBlob();
 if(argc>1){
  assert(buildBlob()==expectedChunks);
  assert(lcdBlob[0]==frameCount);
  for(int i=0;i<frameCount;i++)for(int j=0;j<PIXELS;j++){
   int offset=256+2*(i*PIXELS+j);
   assert(lcdBlob[offset]==(U)movie[i][j]);
   assert(lcdBlob[offset+1]==(U)(movie[i][j]>>8));
  }
  api_Sleep=nap;api_CreateEventW=event;api_CloseHandle=success;api_GetLastError=error;
  api_HidD_SetFeature=ctrl;api_HidD_GetFeature=ack;api_WriteFile=writeLCD;api_ReadFile=readLCD;
  assert(sendLCD(0,0,expectedChunks)==9&&commands==3);
  writes=reads=commands=0;failAt=2;
  assert(sendLCD(0,0,expectedChunks)==8&&commands==2);
  writes=reads=commands=0;failWrite=1;
  assert(sendLCD(0,0,expectedChunks)==8&&commands==2&&reads==0);
  for(int m=0;m<3;m++){fitMode=m;assert(decodeGIF(n)==1);}
  speedIndex=5;firstFrame=lastFrame;assert(buildBlob()==8&&lcdBlob[0]==1);
  return 0;
 }
 return fwrite(lcdBlob,4096,expectedChunks,stdout)==(unsigned)expectedChunks?0:1;
}
