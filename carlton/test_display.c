#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>
typedef int op1_engine_t;
typedef struct {int x,y;} op1_pt;
typedef struct { void (*init)(void *);void (*update)(void *,int);} op1_screen_t;
static int16_t words[8],sine[8192];
static int count,setup;
const op1_engine_t ENGINE_carlton=0;
volatile uint32_t carlton_strikes;
#define OP1_SCREEN_SLOT 0
#define OP1_SINE_TABLE sine
#define op1_synth_knobs(slot) words
#define op1_synth_knobs_live(slot,p) do{(void)slot;for(int z=0;z<4;z++)p[z]=words[z];}while(0)
#define op1_engine_shift(e,k,n) do{assert(n==33);setup|=1<<k;}while(0)
#define op1_screen_hash(scr,h) ((void)0)
#define op1_screen_draw(scr,dt) ((void)scr)
static uint16_t mock_fb[400*256];
static int mock_rows=320,mock_cols=156,live=1,preview;
#define op1_raster() ((void*)mock_fb)
#define op1_raster_live(r) live
#define op1_dev_scale() (mock_rows==400?1280:mock_rows==376?1203:1024)
#define op1_dev_xoff() ((-320*op1_dev_scale())&1023)
#include <string.h>
static void op1_raster_line(void *r,const op1_pt *a,const op1_pt *b,int w,const uint8_t *c){
 (void)c;(void)r;count++;
 for(int i=0;i<2;i++){const op1_pt *p=i?a:b;
 assert(p->x>=w/2&&p->x<=320*1024-w/2&&p->y>=w/2&&p->y<=160*1024-w/2);}
 assert(a->x!=b->x||a->y!=b->y);
 if(!preview)return;
 // Approximate only the firmware line function for the preview.
 double sc=op1_dev_scale()/1048576.,x=a->x*sc,y=a->y*sc,dx=(b->x-a->x)*sc,dy=(b->y-a->y)*sc;
 double len=hypot(dx,dy),width=w*sc*.5;
 for(int i=0;i<mock_rows;i++)for(int j=0;j<mock_cols;j++){
  double u=i+.5-x,v=j+.5-y,t=(u*dx+v*dy)/len;
  if(t<0||t>len)continue;
  double q=width+.5-fabs(u*dy-v*dx)/len;
  if(q>0){
   if(q>1)q=1;
   uint16_t *z=mock_fb+(mock_rows-1-i)*256+j;
   int a1=q*(c[0]>>3)+(1-q)*(*z>>11),a2=q*(c[1]>>2)+(1-q)*((*z>>5)&63),a3=q*(c[2]>>3)+(1-q)*(*z&31);
   *z=(a1<<11)|(a2<<5)|a3;
  }
 }
}
#define DISPLAY_TEST
#include "display.c"
static void save(int t){
 char name[50];sprintf(name,"view%d-%d.ppm",mock_rows,t);
 FILE *f=fopen(name,"wb");assert(f);
 fprintf(f,"P6\n%d %d\n255\n",mock_rows,mock_rows/2);
 for(int y=0;y<mock_rows/2;y++)for(int x=0;x<mock_rows;x++){
  int z=mock_fb[(mock_rows-1-x)*256+y];
  fputc((z>>11)*255/31,f);fputc(((z>>5)&63)*255/63,f);fputc((z&31)*255/31,f);
 }
 fclose(f);
}
static void test_ring(void){
 int worst=0;
 for(int gl=0;gl<=32;gl++)for(int cy=24;cy<=48;cy++){
  int cx=160+((38*gl+16)>>5);
  memset(mock_fb,0,sizeof mock_fb);
  round_mark(mock_fb,cx,cy,42,34,3);
  int l=400,r=-1,b=-1,t=400,area=0;
  for(int x=0;x<mock_rows;x++)for(int y=0;y<256;y++){
   int z=mock_fb[(mock_rows-1-x)*256+y];if(!z)continue;
   assert(y<mock_cols);
   if((z>>11)<16)continue;
   double dist=hypot((x+.5-op1_dev_xoff()/1024.)*1024/op1_dev_scale()-cx,(y+.5)*1024/op1_dev_scale()-cy);
   assert(dist>16.8&&dist<21.2);
   if(x<l)l=x;
   if(x>r)r=x;
   if(y<t)t=y;
   if(y>b)b=y;
   area++;
  }
  int diff=r-l-b+t;if(diff<0)diff=-diff;
  if(diff>worst)worst=diff;
  assert(diff<=1 && area>420 && area<850);
 }
 printf("panel %d / 825 rings / largest diameter difference %d px\n",mock_rows,worst);
}
int main(void){
 for(int mode=0;mode<3;mode++){
 mock_rows=mode==0?320:mode==1?376:400;mock_cols=mode==0?156:mode==1?188:198;
 test_ring();preview=0;
 for(int i=0;i<8192;i++)sine[i]=lrint(sin(6.283185307*i/8192)*32767);
 init(NULL);assert(setup==15);
 for(int i=0;i<256;i++){
 for(int k=0;k<4;k++)words[k]=i&(1<<k)?32767:0;
 words[5]=i&16?32767:0;words[6]=i&32?32767:0;
 words[7]=(i&64?32:0)+(i&128?8192:0);
 carlton_strikes++;
 for(int j=0;j<12;j++)update(NULL,100);
 }
 preview=1;
 for(int j=0;j<2;j++){
  int16_t patch[8]={0,16384,16384,16384,0,16384,9270,j?32:0};
  memcpy(words,patch,sizeof words);init(NULL);memset(mock_fb,0,sizeof mock_fb);update(0,100);save(j);
 }
 }
 printf("9216 stress frames and 6 previews, %d lines\n",count);
 return 0;
}
