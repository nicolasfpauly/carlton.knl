// GPL-3.0-or-later with OP-1 permission. Device coordinates in 1/16 pixel.
// A 4x4 coverage grid is needed only at the two edges of the annulus.
static void capsule(void *r,int x0,int x1,int y,int width,int hole,int colour){
 if(!r||!op1_raster_live(r))return;
#ifdef DISPLAY_TEST
 uint16_t *pixels=mock_fb;
 int rows=mock_rows,cols=mock_cols;
#else
 const uint32_t *q=(const uint32_t*)r;
 if(!q[0]||q[2]!=512||!q[1]||q[1]>256)return;
 uint16_t *pixels=*(uint16_t**)r;
 int rows=op1_panel_rows(r),cols=(int)q[1];
 if(rows>(int)q[3])return;
#endif
 if(rows!=320&&rows!=376&&rows!=400)return;
 int sc=op1_dev_scale(),lo=(x0*sc+(op1_dev_xoff()<<10)+32768)>>16;
 int hi=(x1*sc+(op1_dev_xoff()<<10)+32768)>>16,cy=(y*sc+32768)>>16;
 int out=(width*sc+65536)>>17,in=(hole*sc+64)>>7;
 int outer=out*out,inner=in*in;
 int far=(out+12)*(out+12),near=in?(in-12)*(in-12):0;
 int full=(out-12)*(out-12),empty=in?(in+12)*(in+12):0;
 int R=col[colour][0]>>3,G=col[colour][1]>>2,B=col[colour][2]>>3;
 for(int u=(lo-out)>>4;u<=((hi+out)>>4);u++){
  if((unsigned)u>=(unsigned)rows)continue;
  int qx=u*16+8,dx=qx<lo?qx-lo:qx>hi?qx-hi:0;
  for(int v=(cy-out)>>4;v<=((cy+out)>>4);v++){
   if((unsigned)v>=(unsigned)cols)continue;
   int dy=v*16+8-cy,d=dx*dx+dy*dy;
   if(d>far||d<near)continue;
   uint16_t *p=pixels+((rows-1-u)<<8)+v;
   if(d<=full&&d>=empty){*p=(R<<11)|(G<<5)|B;continue;}
   int a=0;
   for(int i=-6;i<=6;i+=4)for(int j=-6;j<=6;j+=4){
    int xx=qx+i<lo?qx+i-lo:qx+i>hi?qx+i-hi:0;
    int t=xx*xx+(dy+j)*(dy+j);
    a+=(t>=inner && t<outer);
   }
   if(a){
    int bg=*p,b=16-a;
    int red=(a*R+b*(bg>>11)+8)>>4;
    int green=(a*G+b*((bg>>5)&63)+8)>>4;
    int blue=(a*B+b*(bg&31)+8)>>4;
    *p=(red<<11)|(green<<5)|blue;
   }
  }
 }
}
static void round_mark(void *r,int x,int y,int diameter,int hole,int colour){
 capsule(r,x*1024,x*1024,y*1024,diameter*1024,hole,colour);
}
