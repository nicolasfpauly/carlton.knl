// Fixed, clipped 2-bit textures on the physical panel. The displayed offsets
// move in device pixels. Only translation changes, even on a 376-row raster.
static void slide(void *r,const int *levels){
 if((!levels[0]&&!levels[1]&&!levels[2])||!r||!op1_raster_live(r))return;
#ifdef DISPLAY_TEST
 uint16_t *buf=mock_fb;
 int rows=mock_rows,cols=mock_cols;
#else
 const uint32_t *q=(const uint32_t*)r;
 if(!q[0]||q[2]!=512||!q[1]||q[1]>256)return;
 uint16_t *buf=*(uint16_t**)r;
 int rows=op1_panel_rows(r),cols=(int)q[1];
 if(rows>(int)q[3])return;
#endif
 if(rows!=320&&rows!=376&&rows!=400)return;
 const uint16_t shade[]={0,0x52aa,0xad55,0xffff};
 int sc=op1_dev_scale(),inv=(1048576+sc/2)/sc,offset=0;
 for(int i=0;i<3;i++){
  const short *t=tiles[i];
  int level=levels[i];
  if(!level){offset+=t[2]*t[3];continue;}
  int x=(t[0]*sc+op1_dev_xoff()+512)>>10,y=(t[1]*sc+512)>>10;
  x+=(t[4]*(256-level)*sc+131072)>>18;
  y+=(t[5]*(256-level)*sc+131072)>>18;
  for(int u=x,a=inv/2;a<t[2]*1024;u++,a+=inv){
   if((unsigned)u>=(unsigned)rows)continue;
   uint16_t *dst=buf+((rows-1-u)<<8);
   for(int v=y,b=inv/2;b<t[3]*1024;v++,b+=inv){
    if((unsigned)v>=(unsigned)cols)continue;
    int k=offset+(b>>10)*t[2]+(a>>10);
    int val=(pattern[k>>2]>>(2*(k&3)))&3;
    if(val)dst[v]=shade[val];
   }
  }
  offset+=t[2]*t[3];
 }
}
