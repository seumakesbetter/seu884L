// The playfield spans Escape–F12, the number row and three typing rows.
enum {COLS=13,ROWS=5,CELLS=65};
static const int cells[CELLS]={
 1,2,3,4,5,6,7,8,9,10,11,12,13,
 19,20,21,22,23,24,25,26,27,28,29,30,31,
 37,38,39,40,41,42,43,44,45,46,47,48,49,
 55,56,57,58,59,60,61,62,63,64,65,66,85,
 73,74,75,76,77,78,79,80,81,82,83,84,101};
static U walls[CELLS],lights[CELLS];
static int hero,score,goal,finished,level,lives,remaining,paused;
static int body[CELLS],length,dir,queued,apple,foe[2],playing;
static N lastStep,shield;
static unsigned rng;
static int arcade(int id){return id==15||id==13;}
static int stepCell(int i,int d){
 if((d==-1&&i%COLS==0)||(d==1&&i%COLS==12))return -1;
 i+=d;return i>=0&&i<CELLS?i:-1;
}
static int occupied(int p,int n){
 for(int j=0;j<n;j++)if(body[j]==p)return 1;
 return 0;
}
static void feed(void){
 rng=rng*1664525u+1013904223u;
 int start=(int)((rng>>8)%CELLS);
 for(int j=0;j<CELLS;j++){
  int p=(start+j)%CELLS;if(!occupied(p,length)){apple=p;return;}
 }
 apple=-1;finished=1;
}
static void newLevel(N now){
 static const char *maps[3][5]={
 {".............",".##..#.#..##.","...#.....#...",".#...###...#.","............."},
 {".............","..#.#...#.#..",".#....#....#.","...##...##...","............."},
 {".............",".###..#..###.","....#...#....","..#...#...#..","............."}};
 hero=0;foe[0]=64;foe[1]=12;remaining=0;
 for(int i=0;i<CELLS;i++){
  walls[i]=maps[(level-1)%3][i/13][i%13]=='#';
  lights[i]=!walls[i]&&i!=0;if(lights[i])remaining++;
 }
 lights[52]=lights[12]=2;goal=remaining;shield=0;lastStep=now;playing=0;
}
static void mazeReset(N now){
 score=finished=paused=0;level=1;lives=3;rng=(unsigned)now;
 newLevel(now);length=3;dir=queued=1;body[0]=32;body[1]=31;body[2]=30;feed();
}
static void collision(N now){
 for(int j=0;j<2;j++)if(hero==foe[j]){
  if(now<shield){score+=5;foe[j]=hero<32?64:0;}
  else if(--lives==0)finished=-1;
  else {hero=0;foe[0]=64;foe[1]=12;playing=0;lastStep=now;}
 }
}
static void moveHero(int key,N now){
 if(key==82||key==13){mazeReset(now);return;}
 if(finished)return;
 if(key==32){paused=!paused;lastStep=now;return;}
 if(paused||key<37||key>40)return;
 int d=key==37?-1:key==39?1:key==38?-13:13;
 if(!playing)lastStep=now;
 playing=1;
 if(cfg.fx==13){if(d!=-dir)queued=d;return;}
 int p=stepCell(hero,d);if(p<0||walls[p])return;
 hero=p;if(lights[p]==2)shield=now+4200;
 collision(now);if(!playing||finished)return;
 if(lights[p]){
  score+=lights[p]==2?3:1;lights[p]=0;
  if(!--remaining){if(level==3)finished=1;else {level++;newLevel(now);}}
 }
}
static void advanceSnake(void){
 dir=queued;int p=stepCell(body[0],dir),eat=p==apple;
 if(p<0||occupied(p,length-1+eat)){finished=-1;return;}
 if(eat){length++;score++;}
 for(int i=length-1;i>0;i--)body[i]=body[i-1];
 body[0]=p;if(eat)feed();
}
static int distanceTo(int a,int b){
 int u=a%13-b%13,v=a/13-b/13;return u*u+v*v;
}
static void patrol(N now){
 int dirs[]={1,-1,13,-13};
 for(int j=0;j<2;j++){
  int pick=foe[j],best=-10000;
  for(int i=0;i<4;i++){
   int p=stepCell(foe[j],dirs[i]);if(p<0||walls[p]||p==foe[1-j])continue;
   rng=rng*1664525u+1013904223u;
   int rank=distanceTo(p,hero)*(now<shield?1:-1)+(int)((rng>>24)%(j?30:6));
   if(rank>best){best=rank;pick=p;}
  }
  foe[j]=pick;
 }
 collision(now);
}
static void playMaze(N now){
 if(!goal)mazeReset(now);
 int snake=cfg.fx==13;
 int wait=snake?490-3*cfg.speed-score*5:1080-5*cfg.speed-level*90;
 if(wait<115)wait=115;
 if(playing&&!paused&&!finished&&now-lastStep>=(N)wait){
  lastStep=now;if(snake)advanceSnake();else patrol(now);
 }
 for(int i=0;i<83;i++)livePixels[keys[i].id]=0x030912;
 RGB pulse=mix(0x950725,0xff3960,.55+.45*sin(now*.007));
 for(int i=0;i<CELLS;i++){
  RGB c=0x010309;
  if(snake){
   if(i==apple)c=pulse;
   for(int j=0;j<length;j++)if(body[j]==i)c=j?mix(0x00ff80,0x005633,j/(double)length):0xffff20;
  }else{
   c=walls[i]?0x2531be:lights[i]==2?0x05ffff:lights[i]?0x382227:0;
   if(i==foe[0]||i==foe[1])c=now<shield?0x2affb5:i==foe[0]?0xff007d:0xff3707;
   if(i==hero)c=0xffeb00;
  }
  if(finished)c=finished>0?0x06f284:pulse;
  livePixels[cells[i]]=c;
 }
 livePixels[94]=paused?0xff9200:0x104759;
 for(int i=0;i<3;i++)livePixels[91+i]=(snake?i<length/3:i<lives)?0x00ffab:0x160201;
}
