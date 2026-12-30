#define main suite
#include "test_display.c"
#undef main
int main(void){
 for(int mode=0;mode<3;mode++){
  mock_rows=mode==0?320:mode==1?376:400;mock_cols=mode==0?156:mode==1?188:198;
  for(int w=36;w<=111;w++){
   memset(mock_fb,0,sizeof mock_fb);
   seg(mock_fb,1,160-w,65,160+w,65,4);
   int seen=0;
   for(int y=0;y<mock_cols;y++){
    for(int s=-1;s<=1;s+=2){
     int prev=65535;
     for(int x=mock_rows/2;x>=0 && x<mock_rows;x+=s){
      int v=mock_fb[(mock_rows-1-x)*256+y];
      assert(v<=prev);prev=v;seen+=v!=0;
     }
    }
   }
   assert(seen>100);
  }
 }
 puts("228 green rails: monotonically decreasing edge coverage");
}
