#define main run_suite
#include "test_display.c"
#undef main
int main(void){
 for(int panel=0;panel<3;panel++){
  mock_rows=panel==0?320:panel==1?376:400;mock_cols=panel==0?156:panel==1?188:198;
  int16_t patch[8]={0,16384,16384,16384,0,16384,9270,0};
  memcpy(words,patch,sizeof words);
  init(NULL);
  preview=0;
  int last=-1;
  for(int i=0;i<=64;i++){
   int n=i<=32?i:64-i;
   words[7]=n;
   memset(mock_fb,0,sizeof mock_fb);
   for(int z=0;z<14;z++){
    memset(mock_fb,0,sizeof mock_fb);
    update(NULL,70);
    for(int l=0;l<3;l++)assert(phase[l]>=0&&phase[l]<=256);
   }
   for(int l=0;l<3;l++)assert(phase[l]==n*8);
   int total=0;
   for(int x=0;x<400;x++)for(int y=0;y<256;y++)if(mock_fb[x*256+y]){
     assert(x<mock_rows && y<mock_cols);
     if(mock_fb[x*256+y]==65535)total++;
   }
   if(n==0)assert(!total);
   if(i<=32)assert(total>=last);else assert(total<=last);
   last=total;
   if(!panel&&i<=32){
    preview=1;memset(mock_fb,0,sizeof mock_fb);update(NULL,16);
    save(100+i);preview=0;
   }
  }
  printf("Panel %d: noise sweep 0 to 32 to 0 passed\n",mock_rows);
 }
 mock_rows=320;mock_cols=156;init(NULL);preview=1;
 int last=0;
 for(int j=0;j<112;j++){
  if(j==5||j==50)carlton_strikes++;
  words[7]=j<14?0:j<30?(j-14)*2:j<77?32:j<93?(93-j)*2:0;
  words[0]=j<35?0:j<51?(j-35)*1800:j<60?28800:j<76?(76-j)*1800:0;
  memset(mock_fb,0,sizeof mock_fb);
  update(NULL,33);save(200+j);
  if(j<77)assert(phase[0]>=last);else assert(phase[0]<=last);
  last=phase[0];
  if(j==49)assert(last==256);
 }
 assert(last==0);
 return 0;
}
