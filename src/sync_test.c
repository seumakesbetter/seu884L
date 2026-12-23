#include <assert.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
#define MOCK
#include "seu884L.c"
#undef sin
#undef exp
static RGB fake[320*180];
static int hidden;
static int showMock(H h,int n){hidden=n==0;return 1;}
static N timerMock(H h,N id,int ms,H cb){return 1;}
static N clockMock(void){return 15000;}
static int writeMock(H key,S sub,S name,int type,const void *p,int bytes){return 0;}
static int windowRectMock(H h,H rect){int *r=rect;r[0]=100;r[1]=100;r[2]=1120;r[3]=816;return 1;}
static int zoomMock(H h){return 0;}
int main(void){
 api_sin=sin;api_exp=exp;api_SetTimer=timerMock;api_ShowWindow=showMock;
 api_RegSetKeyValueW=writeMock;api_GetTickCount64=clockMock;
 api_GetWindowRect=windowRectMock;api_IsZoomed=zoomMock;
 assert(proc(0,0x84,0,102ull|(102ull<<16))==13);
 assert(proc(0,0x84,0,1118ull|(814ull<<16))==17);
 int minmax[10]={0};proc(0,0x24,0,(N)minmax);assert(minmax[6]==800&&minmax[7]==560);
 trayOK=running=liveWanted=continuous=1;proc(0,16,0,0);
 assert(inTray&&hidden&&running&&!stop&&!closing&&liveWanted);
 cfg.fx=8;cfg.speed=100;px=fake;
 for(int i=0;i<320*180;i++)fake[i]=i%320<160?0xff0000:0xff;
 ambient(50);assert(livePixels[1]==0xff0000&&livePixels[117]==255);
 cfg.reverse=1;ambient(100);assert(livePixels[117]==0xff0000&&livePixels[1]==255);
 cfg.reverse=0;
 cfg.speed=50;cfg.density=60;cfg.colors[0]=cfg.colors[1]=cfg.colors[2]=0xffffff;
 cfg.fx=9;visualizer(0);assert(!livePixels[91]);
 visualizer(1);assert(livePixels[91]&&livePixels[117]);
 for(int k=0;k<100;k++)visualizer(0);
 assert(!livePixels[91]&&!livePixels[117]);
 assert(ledForScan(30,0)==56&&ledForScan(72,1)==101);
 strike(60,0,1000);cfg.fx=10;playKeys(1100);assert(livePixels[59]&&livePixels[60]);
 cfg.fx=11;playKeys(1200);assert(!livePixels[59]&&livePixels[60]);
 cfg.fx=12;playKeys(1200);assert(livePixels[59]&&livePixels[61]&&!livePixels[42]);
 cfg.fx=11;playKeys(4400);assert(!livePixels[60]);
 cfg.fx=13;mazeReset(0);apple=33;advanceSnake();assert(score==1&&length==4&&body[0]==33&&!occupied(apple,length));
 for(int i=0;i<8&&!finished;i++)advanceSnake();
 assert(finished==-1);
 for(level=1;level<=3;level++){
  newLevel(0);int seen[65]={1},dirs[]={1,-1,13,-13};
  for(int a=0;a<65;a++)for(int i=0;i<65;i++)if(seen[i])for(int j=0;j<4;j++){
   int n=stepCell(i,dirs[j]);if(n>=0&&!walls[n])seen[n]=1;
  }
  for(int i=0;i<65;i++)assert(seen[i]||walls[i]);
 }
 int totals[MODE_LIMIT]={0};
 for(int i=0;i<NAV_PAGES;i++)for(int j=0;j<sizesByPage[i];j++)totals[groups[i][j]]++;
 for(int i=0;i<MODE_LIMIT;i++)assert(totals[i]==(i!=22));
 cfg.fx=15;mazeReset(0);moveHero(39,5);assert(score==1&&hero==1);moveHero(40,10);assert(hero==1);
 moveHero(82,20);assert(score==0);
 for(int i=0;i<MODE_LIMIT;i++){
  if(i==22)continue;cfg.fx=i;U packets[10][65];frame(cfg,1.,packets);
  assert(packets[0][2]==32&&packets[9][2]==2);
  for(int j=0;j<83;j++)assert(packets[1+j/16][1+4*(j%16)]==keys[j].id);
 }
 running=liveWanted=continuous=showing=inTray=0;
 selectTab(0);scrollModes(200);assert(navHit(40,109+7*52)==23);
 mx=50;my=250;proc(0,522,120ull<<16,0);assert(offsets[0]==19);
 scrollModes(-300);assert(navHit(30,125)==26);
 settingsClick(885,575);assert(developerMode);
 settingsClick(885,575);assert(!developerMode);
 settingsClick(900,180);assert(language==1);settingsClick(900,180);
 assert(same(tr(L"Ayarlar"),L"Settings"));settingsClick(700,301);assert(theme==1);
 settingsClick(840,301);assert(theme==5);settingsClick(895,301);assert(theme==6);
 settingsClick(885,615);assert(!backgroundAnimation);settingsClick(885,615);assert(backgroundAnimation);
 for(int id=26;id<STUDIO_MODE;id++){
  cfg=(Config){id,50,64,80,0,{themes[id][0],themes[id][1],themes[id][2]}};
  int diff=0;
  for(int j=0;j<83;j++)diff+=render(cfg,keys[j],.2)!=render(cfg,keys[j],1.7);
  assert(diff>3);
  for(int j=0;j<2;j++){
   rainbowMask=j?1ull<<id:0;assert(useRGB(id)==j);
   for(int k=0;k<60;k++){U packet[10][65];cfg.reverse=k%2;cfg.density=(k*7)%101;frame(cfg,k/20.,packet);}
  }
 }
 picking=1;presetPick(2);assert(hasPreset(2));
 cfg.fx=7;rainbowMask=0;presetPick(2);
 assert(cfg.fx==37&&useRGB(37)&&!running&&!liveWanted);
 selectTab(5);assert(pageFor(STUDIO_MODE)==5&&navHit(40,125)==STUDIO_MODE);
 cfg=(Config){STUDIO_MODE,50,0,80,0,{0xff0040,0x00ff80,0x0040ff}};
 studioPair=2u|(3u<<8);
 Config a=cfg,b=cfg;a.fx=studioEffects[2];b.fx=studioEffects[3];a.density=b.density=64;
 for(int k=0;k<83;k++){
  cfg.density=0;assert(render(cfg,keys[k],.3)==baseColorWithPalette(a,keys[k],.3,0));
  cfg.density=100;assert(render(cfg,keys[k],.3)==baseColorWithPalette(b,keys[k],.3,0));
  cfg.density=50;assert(render(cfg,keys[k],.3)==mix(baseColorWithPalette(a,keys[k],.3,0),baseColorWithPalette(b,keys[k],.3,0),.5));
 }
 picking=1;presetPick(1);studioPair=4u|(5u<<8);cfg.fx=7;presetPick(1);
 assert(cfg.fx==STUDIO_MODE&&studioPair==(2u|(3u<<8)));
 for(int slot=1;slot<=8;slot++){
  Config base={19,50,64,80,0,{0x020e54,0x0980ff,0x2affce}};
  layerSet(slot,50);int altered=0;
  for(int k=0;k<83;k++){
   RGB c=render(base,keys[k],.63);
   altered+=c!=baseColor(base,keys[k],.63);
   for(int shift=0;shift<24;shift+=8)assert(((c>>shift)&255)<=204);
  }
  assert(altered);
  base.fx=14;assert(render(base,keys[4],.2)==baseColor(base,keys[4],.2));
 }
 layerSet(0,50);
 selectTab(4);assert(page==4);
 frameCount=48;lastFrame=47;firstFrame=0;mx=940;my=330;lcdClick();assert(firstFrame==1);
 mx=780;my=380;lcdClick();assert(lastFrame==46);
 mx=940;my=282;lcdClick();assert(speedIndex==3);
 mx=955;my=524;lcdClick();assert(pausedLCD&&playhead<=lastFrame);
 puts("LCD controls, 8 overlays OK");
 puts("Presets, UI, scroll, localization and 1440 extra animation frames OK");
 puts("Tray, resizing, new themes, Effect Studio presets, split screen and 38 modes OK");
}
