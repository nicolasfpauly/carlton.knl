#include "kn_load.h"
#include <stdio.h>
#include <stdlib.h>
int main(int argc,char **argv){
 static uint8_t data[65536],out[65536];
 const kn_export services[]={{"_op1_screen_hash",0x1e00100},{"_op1_engine_shift",0x1e00140}};
 const char *err="";kn_info info;
 if(argc!=2)return 1;
 int n=fread(data,1,sizeof data,stdin);
 if(kn_parse(data,n,3,&info,&err)||kn_relocate(data,&info,out,strtoul(argv[1],0,0),sizeof out,services,2,&err)){
  fprintf(stderr,"%s\n",err);return 1;
 }
 return fwrite(out,1,info.load_size,stdout)!=info.load_size;
}
