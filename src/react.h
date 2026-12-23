// No strings or key log. One short-lived animation clock for each physical LED.
static unsigned pressed[128];
static U downKey[128];
static int reactive(int id){return id>=10&&id<=12;}
static int ledForScan(int code,int ext){
 if(ext){
  switch(code){case 28:return 85;case 29:return 98;case 56:return 95;case 91:return 92;
   case 71:return 117;case 72:return 101;case 73:return 118;case 75:return 99;
   case 77:return 102;case 79:return 120;case 80:return 100;case 81:return 121;
   case 82:return 116;case 83:return 119;default:return 0;}
 }
 if(code>=2&&code<=13)return code+18;
 if(code>=16&&code<=27)return code+22;
 if(code>=30&&code<=40)return code+26;
 if(code>=44&&code<=53)return code+30;
 if(code>=59&&code<=68)return code-57;
 switch(code){
 case 1:return 1;case 14:return 103;case 15:return 37;case 28:return 85;case 29:return 91;
 case 41:return 19;case 42:return 73;case 43:return 67;case 54:return 84;case 56:return 93;
 case 57:return 94;case 58:return 55;case 87:return 12;case 88:return 13;default:return 0;
 }
}
static void resetKeys(void){for(int i=0;i<128;i++){pressed[i]=0;downKey[i]=0;}}
static void strike(int led,int up,unsigned now){
 if(!led||led>=128)return;
 if(up){downKey[led]=0;return;}
 if(!downKey[led])pressed[led]=now?now:1;
 downKey[led]=1;
}
static void playKeys(unsigned now){
 RGB result[128]={0};
 double speed=.45+cfg.speed*.011,spread=cfg.density*.01;
 for(int i=0;i<83;i++){
  Key a=keys[i];if(!pressed[a.id])continue;
  double age=(unsigned)(now-pressed[a.id])*.001*speed;
  if(age>4.5){pressed[a.id]=0;continue;}
  for(int j=0;j<83;j++){
   Key k=keys[j];double x=(a.x+a.w*.5-k.x-k.w*.5)/40.,y=(a.y-k.y)/40.;
   double distance=absd(x)+absd(y),power=0;
   if(cfg.fx==11){
    if(i!=j)continue;
    power=1-clip(age/(1.5+2.7*spread));
   }else if(cfg.fx==12){
    if(absd(y)>.4)continue;
    double lag=age-absd(x)*.065;
    if(lag>=0)power=clip(1-lag/(.18+.8*spread));
   }else{
    double d2=x*x+y*y;
    if(d2>norm2(1.4+5.8*spread,0))continue;
    double lag=age-(distance*.065);
    if(lag>=0)power=clip(1-lag/.68)*clip(1-d2*.016);
   }
   if(power<=0)continue;
   double u=clip(distance/7);
   RGB c=cfg.reverse?cfg.colors[2]:cfg.colors[0],e=cfg.reverse?cfg.colors[0]:cfg.colors[2];
   RGB light=cfg.fx==11?c:u<.5?mix(c,cfg.colors[1],2*u):mix(cfg.colors[1],e,2*u-1);
   RGB lit=mix(0,light,power),old=result[k.id];
   for(int shift=0;shift<24;shift+=8){unsigned mask=255u<<shift;if((lit&mask)>(old&mask))old=(old&~mask)|(lit&mask);}
   result[k.id]=old;
  }
 }
 for(int i=0;i<83;i++)livePixels[keys[i].id]=result[keys[i].id];
}
API(int,RegisterRawInputDevices,H,unsigned,unsigned);
API(unsigned,GetRawInputData,H,unsigned,H,H,unsigned);
static int backgroundKeys,registered;
static void syncInput(void){
 int want=backgroundKeys&&reactive(cfg.fx)&&running&&!showing;
 if(registered==want)return;
 struct{unsigned short page,usage;unsigned flags;H hwnd;} device={1,6,want?256u:1u,want?window:0};
 if(api_RegisterRawInputDevices(&device,1,sizeof device)){registered=want;resetKeys();}
}
static void keyboardEvent(N l){
 if(!backgroundKeys||!registered||!reactive(cfg.fx)||!running)return;
 struct{unsigned type,bytes;H dev;N w;unsigned short code,flags,reserved,vkey;unsigned message,extra;} r;
 unsigned n=sizeof r;
 if(api_GetRawInputData((H)l,0x10000003,&r,&n,24)==sizeof r&&r.type==1)
  strike(ledForScan(r.code,r.flags&2),r.flags&1,api_timeGetTime());
}
