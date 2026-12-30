// Carlton 0.1.0, nfp. GPL-3.0-or-later with OP-1 permission (NOTICE).
#ifdef TEST
#include <stdint.h>
#define OP1_BLOCK 128
static int32_t pitch[128];
#define OP1_PITCH_INC pitch
#define op1_voice_vel_gain(v) 32766
#else
#include "op1_plugin.h"
#endif
#include "coeff.h"
typedef struct {
 uint32_t vtable,phase,rng;
 int32_t z[4],env,increment;
} Voice;
_Static_assert(sizeof(Voice)==36,"R246 voice slot");
// Keep the previous increment per physical voice, independent of the stock slot data.
static int last[6];
volatile uint32_t carlton_strikes;
static inline int index_of(void *p){
#ifdef TEST
 (void)p;return 0;
#else
 return op1_voice_index(p);
#endif
}
static inline int limit(int x,int max){return x<0?0:x>max?max:x;}
static inline int mul(int x,int y){return (x*y+16384)>>15;}
static inline int step(int x){return limit((x*33)>>15,32);}
static inline int soft(int x){
 x=limit(x+16384,32768)-16384;
 return x-((((x*x)>>14)*x>>14)*10923>>15);
}
static void trigger(void *self,const int16_t *p){
 Voice *v=self;int n=index_of(self);
 v->increment=(p[7]>>8)&&n>=0&&n<6?last[n]:0;
 carlton_strikes++;
 v->env=8388608;
 v->phase=0;v->rng=0x9812abcdu+(unsigned)n;
 v->z[0]=v->z[1]=v->z[2]=v->z[3]=0;
}
// One shared ramp at half rate. Doubling its phase produces the main VCO.
// Quadratic step correction at the discontinuities. Reciprocal once per block.
static inline int edge(uint32_t phase,unsigned width,unsigned inv){
 unsigned d=phase>>16;
 if(d<width){int x=32768-(int)((d*inv)>>8);return (x*x)>>17;}
 d=65535-d;
 if(d<width){int x=32768-(int)((d*inv)>>8);return -((x*x)>>17);}
 return 0;
}
static void render(void *self,int16_t *out,const int16_t *p){
 Voice *v=self;const int32_t *pitchinc=OP1_PITCH_INC;
 const int mix=step(p[5]),sub=step(p[6]),noise=limit(p[7]&127,32);
 const int glide=limit((p[7]>>8)&127,32);
 int target=limit(pitchinc[0],1000000000);
 int inc=v->increment?v->increment:target;
 int delta=target-inc;
 int end=target;
 if(glide){
  int distance=delta<0?-delta:delta;
  int move=(distance>>15)*slew[glide]+mul(distance&32767,slew[glide]);
  end=inc+(delta<0?-move:move);
 }
 if((unsigned)(delta+32768)<65536u)end=target;
 int ramp=(end-inc)>>7;
 unsigned width=1+((unsigned)inc>>16),inv=8388608u/width;
 int level=op1_voice_vel_gain(self);
 int amount=mul(v->env>>8,p[2]);
#ifndef TEST
 // Share the stock contour with the VCA, with a separate filter decay ceiling.
 amount=mul(amount,limit(OP1_VOICE_ENV[OP1_BLOCK-1],32767));
#endif
 int fi=(limit(p[0],32767)*120+amount*84)>>15;
 int G=pole[limit(fi,140)],H=32768-G;
 int k=mul(mul(p[1],p[1]),17920); // Q12, 0..4.375
 int G2=mul(G,G),G4=mul(G2,G2);
 int norm=134217728/(4096+mul(k,G4));
 int a=v->z[0],b=v->z[1],c=v->z[2],d=v->z[3];
 uint32_t ph=v->phase,rng=v->rng;
 for(int i=0;i<OP1_BLOCK;i++){
  inc+=ramp;
  unsigned freq=glide?(unsigned)inc:(unsigned)pitchinc[i];
  ph+=freq>>1;
  uint32_t main=ph*2u;
  int wrap=edge(main,width,inv);
  int saw=(int)(main>>18)-8192-wrap;
  int pulse=(main>>31?8192:-8192)-wrap+edge(main^0x80000000u,width,inv);
  int bass=ph>>31?6144:-6144;
  rng=rng*1664525u+1013904223u;
  int input=(saw*(32-mix)+pulse*mix+bass*sub+((int)(rng>>18)-8192)*noise)>>5;
  // Four cascaded trapezoidal integrators, algebraically closed feedback.
  // Soft saturation bounds the resonant loop. State remains within +/-10924.
  int feedback=mul(H,d+mul(G,c+mul(G,b+mul(G,a))));
  int drive=limit(input-((k*feedback)>>12)+48000,96000)-48000;
  int x=soft(mul(norm,drive));
#define POLE(z) do {int u=mul(G,x-(z));x=(z)+u;(z)=x+u;}while(0)
  POLE(a);POLE(b);POLE(c);POLE(d);
#undef POLE
  out[i]=(int16_t)mul(x*2,level);
 }
 v->phase=ph;v->rng=rng;v->z[0]=a;v->z[1]=b;v->z[2]=c;v->z[3]=d;
 int rate=decay[limit((p[3]+128)>>8,128)];
 v->env-=((v->env>>12)*(rate>>6))>>5;
 v->increment=end;
 int idx=index_of(self);if(idx>=0&&idx<6)last[idx]=end;
}
#ifndef TEST
const op1_engine_t ENGINE_carlton={trigger,render,0,{0,0,0,0}};
#endif
