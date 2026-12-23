API(unsigned short,GetUserDefaultUILanguage,void);
static int language,systemLang=1,scaleChoice,theme;
static S languageNames[]={L"Sistem dili",L"Türkçe",L"English",L"Deutsch",L"Español",L"Français"};
static const RGB accents[]={0x56e9cb,0xff984a,0xff6699,0x73baff,0xb89aff,0xf4f4f6,0xff334f};
#define THEMES (sizeof accents/sizeof accents[0])
static void detectLanguage(void){
 switch(api_GetUserDefaultUILanguage()&1023){
 case 31:systemLang=1;break;case 7:systemLang=3;break;
 case 10:systemLang=4;break;case 12:systemLang=5;break;default:systemLang=2;
 }
}
static S tr(S s){
 static S const lines[][5]={
 #include "dictionary.h"
 };
 int lang=language?language:systemLang;
 if(lang<=1||!s||!*s)return s;
 for(unsigned i=0;i<sizeof lines/sizeof lines[0];i++){
  S a=lines[i][0],b=s;if(*a!=*b)continue;
  while(*a&&*a==*b){a++;b++;}
  if(!*a&&!*b)return lines[i][lang-1];
 }
 return s;
}
