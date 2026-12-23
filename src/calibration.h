// Logical colors stay RGB in the editor, presets and previews.
// Pack a single snapshot of both output options per complete HID frame.
static _Atomic int swapGB,checking;
static const RGB checkColors[]={0xff0000,0x00ff00,0x0000ff,0xffff00,0xff4800,0xffffff};
static RGB checkColor(Key k){
 int row=k.y<26?0:k.y<72?1:k.y<111?2:k.y<150?3:k.y<195?4:5;
 return mix(0,checkColors[row],.65);
}
// Attenuate blue only when red or green is stronger. Never change a neutral
// gray or a primary. The default level (0) leaves USB bytes untouched.
static _Atomic int blueLevel;
static RGB balanceColor(RGB c,int level){
 unsigned r=c>>16,g=(c>>8)&255,b=c&255,peak=r>g?r:g;
 if(!level||b>=peak)return c;
 unsigned den=peak*100;
 unsigned reduction=(b*(unsigned)level*(peak-b)+den/2)/den;
 return (c&0xffff00)|(b-reduction);
}
