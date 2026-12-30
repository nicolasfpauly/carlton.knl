#define TEST
#include <stdio.h>
#include <assert.h>
#include <math.h>
#include "carlton.c"
int main(void){
 int16_t y[128]; Voice a={.vtable=0x12345678};
 int peak=0;
 for(int j=0;j<256;j++){
 int16_t p[]={j&1?32767:0,j&2?32767:0,j&4?32767:0,j&8?32767:0,0,j&16?32767:0,j&32?32767:0,(j&64?32:0)+(j&128?8192:0)};
 trigger(&a,p);
 for(int b=0;b<512;b++){
  for(int i=0;i<128;i++)pitch[i]=((b>>5)&1)?200000000:2678278;
  render(&a,y,p);
  assert(a.vtable==0x12345678 && a.env>=0 && a.env<=8388608);
  for(int k=0;k<128;k++){int z=y[k]<0?-y[k]:y[k];if(z>peak)peak=z;}
 }}
 printf("256 extreme settings, %d samples, peak %d\n",256*512*128,peak);
 for(int j=0;j<10;j++){
 int16_t p[]={0,16384,16384,16384,0,16384,9433,0};
 if(j==1)p[0]=32767;
 if(j==2)p[1]=32767;
 if(j==3)p[2]=0;
 if(j==4)p[3]=32767;
 if(j==5)p[5]=0;
 if(j==6)p[6]=0;
 if(j==7)p[7]=32;
 if(j==8)p[7]=8192;
 if(j==9)p[1]=0;
 for(int i=0;i<128;i++)pitch[i]=5356557;
 last[0]=2678278;trigger(&a,p);
 char name[16];sprintf(name,"probe%d.raw",j);FILE *f=fopen(name,"wb");assert(f);
 for(int b=0;b<1380;b++){render(&a,y,p);fwrite(y,2,128,f);}
 fclose(f);
 }
}
