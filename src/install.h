// User-initiated install. No elevation, startup change or external process.
API(int,SHGetFolderPathW,H,int,H,unsigned,W*);
API(int,CreateDirectoryW,S,H);
API(int,CopyFileW,S,S,int);
API(unsigned,GetFileAttributesW,S);
static int pathAdd(W *s,S suffix){
 int i=0;while(i<259&&s[i])i++;
 while(*suffix&&i<259)s[i++]=*suffix++;
 s[i]=0;return !*suffix;
}
static int addShortcut(S target,S path){
 Guid cls={0x00021401,0,0,{0xc0,0,0,0,0,0,0,0x46}};
 Guid linkId={0x000214f9,0,0,{0xc0,0,0,0,0,0,0,0x46}};
 Guid fileId={0x0000010b,0,0,{0xc0,0,0,0,0,0,0,0x46}};
 H link=0,file=0;int ok=0;
 if(api_CoCreateInstance(&cls,0,1,&linkId,&link)<0||!link)return 0;
 if(((int(*)(H,S))METHOD(link,20))(link,target)>=0&&
  ((int(*)(H,H,H))METHOD(link,0))(link,&fileId,&file)>=0&&file){
   ok=((int(*)(H,S,int))METHOD(file,6))(file,path,1)>=0;
   releaseCOM(file);
 }
 releaseCOM(link);return ok;
}
static void installApp(void){
 static W from[1024],to[260],shortcut[260];
 unsigned n=api_GetModuleFileNameW(0,from,1024);
 S title=L"seu884L Studio 1.1.1";
 if(!n||n>=1024||api_SHGetFolderPathW(0,28,0,0,to)||api_SHGetFolderPathW(0,2,0,0,shortcut)||
 !pathAdd(to,L"\\seu884L")||!pathAdd(shortcut,L"\\seu884L Studio.lnk"))goto fail;
 if(api_MessageBoxW(window,tr(L"Uygulama LocalAppData klasörüne kopyalansın ve Başlat menüsüne kısayol eklensin mi?"),title,0x124)!=6)return;
 if(!api_CreateDirectoryW(to,0)&&api_GetLastError()!=183)goto fail;
 if(!pathAdd(to,L"\\seu884L.exe"))goto fail;
 if(!same(from,to)){
  int exists=api_GetFileAttributesW(to)!=0xffffffffu;
  if(exists&&api_MessageBoxW(window,tr(L"Kurulu seu884L.exe değiştirilsin mi?"),title,0x134)!=6)return;
  if(!api_CopyFileW(from,to,!exists))goto fail;
 }
 if(!addShortcut(to,shortcut)){
  api_MessageBoxW(window,tr(L"Dosya hazır. Kısayol oluşturulamadı."),title,48);return;
 }
 api_MessageBoxW(window,tr(L"Kurulum tamam. Tepsiden çıkıp Başlat menüsünden aç."),title,64);return;
 fail:api_MessageBoxW(window,tr(L"Kurulum başarısız. Taşınabilir sürüm kullanılabilir."),title,48);
}
