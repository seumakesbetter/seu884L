#include <string.h>
#include <assert.h>
#include <stdio.h>
#include <math.h>
#include "engine.h"
#include "palettes.h"
int main(void){
 U a[10][65],b[10][65];Config p={7,50,64,100,0,{0xff0000,0,0}};
 for(int i=0;i<6;i++){
  p.colors[0]=checkColors[i];frame(p,0,a);
  assert(a[1][2]==(p.colors[0]>>16)&&a[1][3]==((p.colors[0]>>8)&255)&&a[1][4]==(p.colors[0]&255));
 }
 for(int j=0;j<2;j++){
  p.fx=j?26:0;restorePalette(&p);assert(p.colors[0]==0x930000&&p.colors[1]==0xff2500&&p.colors[2]==0xff9900);
  int maxBlue=0,magenta=0;
  for(int k=0;k<300;k++){
   swapGB=0;frame(p,k/30.,a);swapGB=1;frame(p,k/30.,b);
   for(int i=0;i<83;i++){
    U *v=a[1+i/16]+1+4*(i%16),*w=b[1+i/16]+1+4*(i%16);
    assert(v[0]==w[0]&&v[1]==w[1]&&v[2]==w[3]&&v[3]==w[2]);
    if(v[3]>maxBlue)maxBlue=v[3];
    if(v[3]>v[2]&&v[3]>50)magenta++;
   }
  }
  assert(maxBlue==0);
  printf("Mode %d peak B=%d, B>G and B>50: %d / 24900\n",p.fx,maxBlue,magenta);
 }
 for(unsigned c=0;c<=0xffffff;c+=17){
  unsigned b=c&255,r=c>>16,g=(c>>8)&255;
  RGB a0=balanceColor(c,0),a1=balanceColor(c,50),a2=balanceColor(c,100);
  assert(a0==c && a2<=a1 && a1<=a0 && (a2>>8)==(c>>8));
  if(b>=g&&b>=r)assert(a2==c);
 }
 assert(balanceColor(0xffdf7a,100)==0xffdf3a);
 assert(balanceColor(0xff5620,100)==0xff5604);
 int changed=0;
 for(int id=0;id<MODE_LIMIT;id++){
  if(id==22)continue;
  Config old={id,50,64,80,0,{0}};
  for(int j=0;j<3;j++)old.colors[j]=previousThemes[id][j];
  Config next=old;migrateDefault(&next);
  int different=memcmp(old.colors,next.colors,sizeof next.colors)!=0;
  changed+=different;assert(!memcmp(next.colors,themes[id],sizeof next.colors));
  Config custom=old;custom.colors[1]^=1;Config copy=custom;migrateDefault(&custom);
  assert(!memcmp(&copy,&custom,sizeof copy));
  if(id==5||id==19||id==34||id==37){
   assert(!different);
   for(int i=0;i<120;i++){
    frame(old,i/30.,a);frame(next,i/30.,b);assert(!memcmp(a,b,sizeof a));
   }
  }
 }
 assert(changed==27);
 puts("27 updates, protected palettes, custom colors and migration OK");
 checking=1;swapGB=0;frame(p,0,a);
 int rows[]={2,20,38,56,74,91};
 for(int row=0;row<6;row++){
  int found=0;
  for(int i=0;i<83;i++){
   U *v=a[1+i/16]+1+4*(i%16);
   if(v[0]==rows[row]){assert((RGB)(v[1]*65536+v[2]*256+v[3])==mix(0,checkColors[row],.65));found++;}
  }
  assert(found==1);
 }
 puts("Primary, secondary, white and row tests OK");
}
