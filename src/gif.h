// Bounded GIF87a/89a reader. Stores only the scaled animation and two
// compositing canvases, never a full-resolution movie. One decoder at a time.
enum { PIXELS=160*96,MAXGIF=16*1024*1024,MAXCANVAS=4194304 };
typedef unsigned short Pixel;
typedef struct {const U *data;int pos,size;} Stream;
static const U *take(Stream *s,int n){
 if(n<0||n>s->size-s->pos)return 0;
 const U *p=s->data+s->pos;s->pos+=n;return p;
}
static int getByte(Stream *s){const U *p=take(s,1);return p?*p:-1;}
static int word(const U *p){return p[0]+256*p[1];}
static Pixel pack565(RGB c){return ((c>>8)&0xf800)|((c>>5)&0x7e0)|((c>>3)&31);}
static RGB unpack565(Pixel p){return ((p>>11)*255/31<<16)|(((p>>5)&63)*255/63<<8)|(p&31)*255/31;}
static Pixel canvas[MAXCANVAS],backup[MAXCANVAS],movie[255][PIXELS];
static U gifData[MAXGIF],indices[MAXCANVAS],lcdBlob[1913*4096];
static int delays[255],frameCount,fitMode,speedIndex=2,firstFrame,lastFrame,playhead;
static int skipBlocks(Stream *s){
 for(;;){int n=getByte(s);if(!n)return 1;if(!take(s,n))return 0;}
}
static int table(Stream *s,Pixel *dest,int n){
 const U *p=take(s,n*3);if(!p)return 0;
 for(int i=0;i<n;i++,p+=3)dest[i]=pack565((p[0]<<16)|(p[1]<<8)|p[2]);
 return n;
}
static int expandGIF(Stream *s,int total){
 static Pixel prefix[4096];static U tail[4096],stack[4097];
 int bits=getByte(s);if(bits<2||bits>8)return 0;
 int clear=1<<bits,end=clear+1,next=end+1,width=bits+1,prev=-1,head=0;
 int left=0,available=0,out=0;unsigned buf=0;
 for(;;){
  while(available<width){
   if(!left){left=getByte(s);if(left<=0)return 0;}
   int a=getByte(s);if(a<0)return 0;
   buf|=(unsigned)a<<available;available+=8;left--;
  }
  int raw=buf&((1u<<width)-1);buf>>=width;available-=width;
  if(raw==end)return out==total&&take(s,left)&&skipBlocks(s);
  if(raw==clear){next=end+1;width=bits+1;prev=-1;continue;}
  if(raw>next||(raw==next&&prev<0))return 0;
  int code=raw,n=0;
  if(code==next){stack[n++]=head;code=prev;}
  while(code>=clear){
   if(code<=end||code>=next||n>=4096)return 0;
   stack[n++]=tail[code];code=prefix[code];
  }
  stack[n++]=head=code;
  if(n>total-out)return 0;
  while(n)indices[out++]=stack[--n];
  if(prev>=0&&next<4096){
   prefix[next]=prev;tail[next++]=head;
   if(next==(1<<width)&&width<12)width++;
  }
  prev=raw;
 }
}
static int coord(int p,int span,int actual){
 long long z=(long long)(2*p+1)*actual*128/span-128;
 return z<0?0:z>(actual-1)*256?(actual-1)*256:(int)z;
}
static Pixel blend565(Pixel p,Pixel q,int f){
 int r=((p>>11)*(256-f)+(q>>11)*f+128)>>8;
 int g=(((p>>5)&63)*(256-f)+((q>>5)&63)*f+128)>>8;
 int b=((p&31)*(256-f)+(q&31)*f+128)>>8;
 return (r<<11)|(g<<5)|b;
}
static void scaleGIF(int w,int h,Pixel *dst){
 if(w==160&&h==96){for(int i=0;i<PIXELS;i++)dst[i]=canvas[i];return;}
 int dw=160,dh=96;
 if(fitMode!=2){
  if((w*96>h*160)==(fitMode==0))dh=(160*h+w/2)/w;
  else dw=(96*w+h/2)/h;
 }
 if(!dh)dh=1;
 if(!dw)dw=1;
 for(int y=0;y<96;y++)for(int x=0;x<160;x++){
  int a=x-(160-dw)/2,b=y-(96-dh)/2;
  if(a<0||b<0||a>=dw||b>=dh){*dst++=0;continue;}
  int fx=coord(a,dw,w),fy=coord(b,dh,h),sx=fx>>8,sy=fy>>8;
  int i=sy*w+sx,j=i+(sx+1<w),stride=sy+1<h?w:0;
  Pixel top=blend565(canvas[i],canvas[j],fx&255);
  Pixel bottom=blend565(canvas[i+stride],canvas[j+stride],fx&255);
  *dst++=blend565(top,bottom,fy&255);
 }
}
// 1 OK, 2 invalid, 3 exceeds resource limit. Transparent pixels use a black matte.
static int decodeGIF(int size){
 static Pixel global[256],local[256];Stream st={gifData,0,size};
 const U *p=take(&st,13);
 if(!p||p[0]!='G'||p[1]!='I'||p[2]!='F'||p[3]!='8'||(p[4]!='7'&&p[4]!='9')||p[5]!='a')return 2;
 int w=word(p+6),h=word(p+8),gn=0,background=p[11];
 if(!w||!h||w>MAXCANVAS/h)return 3;
 if(p[10]&128){gn=table(&st,global,2<<(p[10]&7));if(!gn)return 2;}
 int transparent=-1,delay=100,dispose=0,count=0,budget=120000000;
 for(;;){
  int marker=getByte(&st);
  if(marker==59){if(!count)return 2;frameCount=count;return 1;}
  if(marker==33){
   int tag=getByte(&st);
   if(tag!=249){if(!skipBlocks(&st))return 2;continue;}
   p=take(&st,6);if(!p||*p!=4||p[5])return 2;
   dispose=(p[1]>>2)&7;transparent=(p[1]&1)?p[4]:-1;
   delay=word(p+2)*10;if(!delay)delay=100;
   continue;
  }
  if(marker!=44)return 2;
  if(count==255)return 3;
  p=take(&st,9);if(!p)return 2;
  int x=word(p),y=word(p+2),a=word(p+4),b=word(p+6),flags=p[8];
  if(!a||!b||x+a>w||y+b>h)return 2;
  budget-=a*b;if(budget<0)return 3;
  int n=gn;Pixel *colors=global;
  if(flags&128){colors=local;n=table(&st,local,2<<(flags&7));}
  if(!n||!expandGIF(&st,a*b))return 2;
  Pixel bg=transparent<0&&background<gn?global[background]:0;
  if(!count)for(int i=0;i<w*h;i++)canvas[i]=bg;
  int passes=flags&64?4:1,k=0;
  int starts[]={0,4,2,1},steps[]={8,8,4,2};
  for(int pass=0;pass<passes;pass++)for(int j=starts[pass];j<b;j+=passes==1?1:steps[pass]){
   for(int i=0;i<a;i++){
    int idx=(y+j)*w+x+i,c=indices[k++];
    if(dispose==3)backup[idx]=canvas[idx];
    if(c==transparent)continue;
    if(c>=n)return 2;
    canvas[idx]=colors[c];
   }
  }
  scaleGIF(w,h,movie[count]);delays[count++]=delay;
  if(dispose==2||dispose==3)for(int j=0;j<b;j++)for(int i=0;i<a;i++){
   int idx=(y+j)*w+x+i;canvas[idx]=dispose==3?backup[idx]:bg;
  }
  dispose=0;transparent=-1;delay=100;
 }
}
static const int rates[]={50,75,100,125,150,200};
static int durationMS(int i){
 int d=delays[i]*100/rates[speedIndex];
 return d<30?30:d>500?500:d&~1;
}
static int buildBlob(void){
 int frames=lastFrame-firstFrame+1;
 if(firstFrame<0||lastFrame>=frameCount||frames<1||frames>255)return 0;
 int chunks=(256+frames*30720+4095)/4096;
 for(int i=0;i<256;i++)lcdBlob[i]=255;
 lcdBlob[0]=frames;int pos=256;
 for(int i=firstFrame;i<=lastFrame;i++){
  lcdBlob[i-firstFrame+1]=durationMS(i)/2;
  for(int j=0;j<PIXELS;j++){
   Pixel p=movie[i][j];
   lcdBlob[pos++]=p;
   lcdBlob[pos++]=p>>8;
  }
 }
 while(pos<chunks*4096)lcdBlob[pos++]=255;
 return chunks;
}
