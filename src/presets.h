// A preset changes the visual parameters only. It never grants input permissions
// or enables live USB output, auto-start or background capture by itself.
static Profile slots[3];
static int picking;
static int hasPreset(int i){
 return validProfile(slots[i])&&slots[i].data.fx!=22;
}
static void readPresets(void){
 unsigned n=sizeof slots;
 if(api_RegGetValueW(CURRENT,prefs,L"Presets7",8,0,slots,&n)||n!=sizeof slots)
  for(int i=0;i<3;i++)slots[i].signature=0;
}
static void presetBar(void){
 label(438,663,108,40,1,picking?ACC:MUTED,picking?L"Profil seç":L"Profiller",1);
 for(int i=0;i<3;i++){
  int x=546+42*i,used=hasPreset(i);
  box(x,664,37,40,10,picking||hover(x,664,37,40)?mix(CARD,ACC,.20):0x292e37);
  label(x,664,37,used?32:40,2,used||picking?WHITE:MUTED,number(i+1,L""),1);
  if(used)for(int j=0;j<3;j++)box(x+5+9*j,695,9,3,2,slots[i].resume?rainbow(j*.33):slots[i].data.colors[j]);
 }
 button(674,664,103,40,picking?L"İptal":L"Kaydet",0);
}
static void presetPick(int i){
 if(picking||!hasPreset(i)){
  Profile original=slots[i];
  slots[i]=(Profile){.signature=0x53455505,.data=cfg,.resume=useRGB(cfg.fx)};
  if(cfg.fx==STUDIO_MODE)slots[i].position=(N)studioPair+1;
  if(api_RegSetKeyValueW(CURRENT,prefs,L"Presets7",3,slots,sizeof slots)){
   slots[i]=original;loadError=1;
  }
  picking=0;return;
 }
 cfg=slots[i].data;colorSlot=0;
 if(cfg.fx==STUDIO_MODE&&slots[i].position>0&&slots[i].position<=65536&&validStudioPair((unsigned)slots[i].position-1))studioPair=(unsigned)slots[i].position-1;
 if(slots[i].resume)rainbowMask|=1ull<<cfg.fx;
 else rainbowMask&=~(1ull<<cfg.fx);
 saveOptions();origin=api_GetTickCount64();
 if(arcade(cfg.fx))mazeReset(origin);
 selectTab(pageFor(cfg.fx));ensureSelected(cfg.fx);
 syncInput();updateSource(origin);edited();
}
