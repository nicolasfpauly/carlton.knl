#define TEST
#include "carlton.c"
#include <stdio.h>
#include <assert.h>
int main(void){
 int16_t p[8],out[128];int probe[3]={2678278,5356557,12740999};
 for(int i=0;i<10;i++){
  for(int k=0;k<8;k++)assert(scanf("%hd",&p[k])==1);
  for(int h=0;h<3;h++){
   Voice v={0};last[0]=0;
   for(int k=0;k<128;k++)pitch[k]=probe[h];
   trigger(&v,p);int peak=0;long long sum=0;
   for(int b=0;b<690;b++){render(&v,out,p);
    for(int k=0;k<128;k++){int a=out[k];if(a<0)a=-a;if(a>peak)peak=a;sum+=a*a;}
   }
   assert(peak<32767 && sum>0);printf("%d %d %d %lld\n",i+1,h,peak,sum);
  }
 }
}
