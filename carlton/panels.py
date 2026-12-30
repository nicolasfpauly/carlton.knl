# Extract only the three visible monochrome patches from our 320x160 Figma reference.
import subprocess
rgb=subprocess.check_output(['convert','reference.png','-background','black','-alpha','remove','-depth','8','rgb:-'])
assert len(rgb)==320*160*3
tiles=[(0,48,39,112,-39,13),(9,0,94,18,0,-18),(246,0,74,38,30,-38)]
print('static const unsigned char pattern[] = {')
for (x,y,w,h,dx,dy),(x,y) in zip(tiles,[(16,48),(9,10),(224,18)]):
 assert w*h%4==0
 packed=[]
 for j in range(y,y+h):
  for i in range(x,x+w):
   off=(j*320+i)*3
   r,g,b=rgb[off:off+3]
   packed.append((r+42)//85 if max(r,g,b)-min(r,g,b)<6 else 0)
 for i in range(0,len(packed),64):
  print(','.join(str(sum(packed[k+m]<<(2*m) for m in range(4))) for k in range(i,min(i+64,len(packed)),4))+',')
print('};')
print('static const short tiles[][6]={'+','.join('{%d,%d,%d,%d,%d,%d}'%p for p in tiles)+'};')
