// T1, GPL-3.0-or-later with OP-1 permission. All coordinates in design pixels.
#ifndef DISPLAY_TEST
#include "op1_plugin.h"
#endif
extern const op1_engine_t ENGINE_carlton;
#include "marks.h"
extern volatile uint32_t carlton_strikes;
static uint32_t seen;
static int age;
static const uint8_t col[][4]={{85,168,255,255},{79,225,138,255},{244,244,241,255},{255,120,78,255},{205,204,199,255}};
#include "round.h"
#include "slide.h"
// Two damped stages, visual only. Seed at the saved preset.
static int ready,drag[8],pos[8],phase[3];
static int follow(int x,int y,int k){
 int d=y-x;
 if(!d)return x;
 int step=((d<0?-d:d)*k+4095)>>12;
 return x+(d<0?-step:step);
}
static void motion(int16_t *p,int dt){
 int n=p[7]&127,g=(p[7]>>8)&127;
 int t[]={p[0],p[1],p[2],p[3],(p[5]*33>>15)*1024,(p[6]*33>>15)*1024,(n>32?32:n)*1024,(g>32?32:g)*1024};
 if(dt<1)dt=1;
 if(dt>100)dt=100;
 int fast=4096*dt/(dt+18),slow=4096*dt/(dt+53);
 for(int i=0;i<8;i++){
  int k=i==6?slow:fast;
  if(!ready)drag[i]=pos[i]=t[i];
  drag[i]=follow(drag[i],t[i],k);
  pos[i]=follow(pos[i],drag[i],k);
  if(i<4)p[i]=pos[i];
 }
 ready=1;
 for(int i=0;i<3;i++)phase[i]=(pos[6]+64)>>7;
}
static void init(void *scr){
 (void)scr;ready=0;seen=carlton_strikes;age=2000;
 for(int i=0;i<4;i++)op1_engine_shift(&ENGINE_carlton,i,33);
}
// Figma 733:11902. Centre at (160,37.03), scale 196/206.
static int X(int x,int y){(void)y;return 160*1024+(((x-160*1024)*974)>>10);}
static int Y(int y){return 37*1024+(((y-36*1024)*974)>>10);}
// Use the stroke's transformed Q10 coordinates and width, without pixel rounding.
// Closed paths contribute one cap per vertex, never one per incident edge.
static void endcap(void *r,const op1_pt *p,int width,int ink){
 capsule(r,p->x,p->x,p->y,width,0,ink);
}
static void stroke(void *r,op1_pt *a,op1_pt *b,int first,int last){
 a->x=X(a->x,a->y);a->y=Y(a->y);b->x=X(b->x,b->y);b->y=Y(b->y);
 op1_raster_line(r,a,b,5*974,col[0]);
 if(first)endcap(r,a,5*974,0);
 if(last)endcap(r,b,5*974,0);
}
static void cap(void *r,int x,int y,int d,int hole,int i){
 round_mark(r,(X(x*1024,y*1024)+512)>>10,(Y(y*1024)+512)>>10,d,hole,i);
}
static void seg(void *r,int i,int x,int y,int u,int v,int w){
 op1_pt a={X(x*1024,y*1024),Y(y*1024)},b={X(u*1024,v*1024),Y(v*1024)};
 if(y==v){
  capsule(r,x<u?a.x:b.x,x<u?b.x:a.x,a.y,w*974,0,i);
  return;
 }
 op1_raster_line(r,&a,&b,w*974,col[i]);
 // The orange base already rounds its corners. Both white ends meet rails.
 if(i==1 || (i==3 && y==106))endcap(r,&a,w*974,i);
 if(i==1 && v==18)endcap(r,&b,w*974,i);
}
static int scale(int a,int n){return (a*n+16384)>>15;}
// Smooth fixed-point ripple, including exact arm attachment points.
static const int16_t wave[104]={0,2982,5864,8550,10951,12986,14587,15701,16291,16336,15836,14808,13284,11317,8972,6328,3472,500,-2489,-5394,-8120,-10574,-12675,-14353,-15551,-16230,-16367,-15957,-15015,-13571,-11673,-9386,-6785,-3958,-999,1994,4920,7682,10187,12352,14105,15386,16154,16382,16063,15208,13844,12018,9791,7237,4441,1497,-1497,-4441,-7237,-9791,-12018,-13844,-15208,-16063,-16382,-16154,-15386,-14105,-12352,-10187,-7682,-4920,-1994,999,3958,6785,9386,11673,13571,15015,15957,16367,16230,15551,14353,12675,10574,8120,5394,2489,-500,-3472,-6328,-8972,-11317,-13284,-14808,-15836,-16336,-16291,-15701,-14587,-12986,-10951,-8550,-5864,-2982,0};
static int blue(int x,int cut,int tilt){
 int ix=(x-57)>>1;
 int sn=wave[ix];
 if((x-57)&1)sn=(sn+wave[ix+1])>>1;
 return 104*1024-((cut*3)>>5)+(((tilt-16384)*(x-160)*14)>>10)+(((sn*23)>>5)*cut>>14);
}
static void ripple(void *r,int cut,int tilt){
 if(!cut && tilt==16384)seg(r,0,57,104,263,104,5);
 int step=cut?2:206;
 int x=57,y=blue(57,cut,tilt);
 while((cut||tilt!=16384)&&x<263){
  int u=x+step,v=blue(u,cut,tilt);
  int ext=step==2?480:0,ey=ext?((v-y)*ext>>11):0;
  op1_pt start={x*1024-(x==57?0:ext),y-(x==57?0:ey)};
  op1_pt end={u*1024+(u==263?0:ext),v+(u==263?0:ey)};
  stroke(r,&start,&end,x==57,u==263);
  x=u;y=v;
 }
 for(int j=-1;j<=1;j+=2){
  int at=160+j*68,tip=160+j*102,yy=blue(at,cut,tilt);
  op1_pt a={at*1024,yy},b={tip*1024,48*1024+((j*102*(tilt-16384)*10)>>10)};
  stroke(r,&a,&b,1,1);

 }
}
static void update(void *scr,int dt){
 int slot=OP1_SCREEN_SLOT&7;
 int16_t p[8];
 const int16_t *stored=op1_synth_knobs(slot);
 op1_synth_knobs_live(slot,p);
 for(int j=4;j<8;j++)p[j]=stored[j];
 op1_screen_draw(scr,dt);
 void *r=op1_raster();
 motion(p,dt);
 int a=p[0],s=16+scale(p[1],68),top=57-scale(p[2],42),w=44+scale(p[3],62);
 if(seen!=carlton_strikes){seen=carlton_strikes;age=0;}
 int duration=70+scale(p[3],850);
 int kick=age<duration?scale(p[2],7)*(duration-age)/duration:0;
 if(age<2000)age+=dt<1?1:dt>100?100:dt;
 top-=kick;
 op1_screen_hash(scr,kick);
 int tilt=pos[4],sub=pos[5];
 int span=sub<=9216?36+(39*sub+4608)/9216:75+(36*(sub-9216)+11776)/23552;
 int cx=160+((38*pos[7]+16384)>>15),cy=48-scale(p[3],24);
 for(int j=0;j<8;j++)op1_screen_hash(scr,pos[j]);
 slide(r,phase);
 seg(r,2,113,139,207,139,4);seg(r,2,160,139,160,top,4);seg(r,2,121,top,199,top,4);
 ripple(r,a,tilt);
 seg(r,1,160-span,65,160+span,65,4);
 seg(r,1,160-s,18,160,104,4);seg(r,1,160,104,160+s,18,4);
 cap(r,cx,cy,42,34,3);
 for(int j=-1;j<=1;j+=2){
  int x=160+j*w;seg(r,3,x-18,139,x,106,4);seg(r,3,x,106,x+18,139,4);seg(r,3,x+18,139,x-18,139,4);

 }
}
const op1_screen_t SCREEN_carlton={init,update};
