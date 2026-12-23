// Optional second animation, packed into a single atomic UI setting.
static _Atomic unsigned layerChoice=50u<<8;
static const int overlays[]={0,5,20,21,17,32,29,36,30};
static RGB render(Config p,Key key,double time){
 RGB base=baseColor(p,key,time);
 unsigned option=layerChoice,index=option&255,amount=(option>>8)&255;
 if(!index||index>=sizeof overlays/sizeof overlays[0]||!amount||p.fx==STUDIO_MODE||p.fx==13||p.fx==14||p.fx==15||p.fx==overlays[index])return base;
 p.fx=overlays[index];
 for(int i=0;i<3;i++)p.colors[i]=themes[p.fx][i];
 RGB top=baseColor(p,key,time),result=0;
 for(int shift=0;shift<24;shift+=8){
  int a=(base>>shift)&255,b=(top>>shift)&255;
  int limit=(255*p.bright+50)/100;
  if(!limit)return 0;
  int v=a+((limit-a)*b*amount+50*limit)/(100*limit);
  result|=(RGB)(v>limit?limit:v)<<shift;
 }
 return result;
}
