#include <assert.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
#include "engine.h"
int main(void){
 for(int f=0;f<8;f++){
  Config p={f,50,65,80,0,{0x112233,0x225588,0xffffff}};
  U q[10][65],first[10][65];int changed=0;
  for(int i=0;i<120;i++){
   frame(p,i*.1,q);
   if(!i)memcpy(first,q,sizeof q);else changed|=memcmp(first,q,sizeof q)!=0;
   assert(fwrite(q,1,sizeof q,stdout)==sizeof q);
  }
  assert(changed==(f<6));
 }
}
