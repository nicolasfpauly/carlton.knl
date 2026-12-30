// Carlton · Signal confetti. Run node panels.js > marks.h. GPL-3.0-or-later.
// Three independent fields of tiny signal traces. No external image inputs.
const tiles=[[0,48,39,112,-39,13],[9,0,94,18,0,-18],[246,0,74,38,30,-38]]
const traces=[
 [[-5,1],[-2,1],[-2,-2],[2,-2],[2,1],[5,1]],
 [[-4,2],[-1,-2],[1,2],[4,-2]],
 [[-4,-2],[-4,2],[0,2],[0,-1],[4,-1]],
 [[-4,1],[-2,-2],[0,-2],[2,1],[4,1]],
 [[-3,3],[-3,-2],[1,-2],[1,1],[4,1]],
 [[-4,0],[0,0],[0,-3],[3,1],[3,3]]
]
const groups=[
 [[4,5,0,24],[19,10,1,80],[32,14,4,-23],[9,21,3,-52],[23,27,2,19],[2,34,2,57],[14,42,5,-19],[4,53,1,-28],[14,58,3,53],[6,70,0,72],[1,85,5,-15],[3,101,3,74]],
 [[3,3,2,64],[16,10,0,-21],[29,3,3,49],[43,10,1,4],[56,4,4,115],[72,10,5,-30],[85,2,3,53]],
 [[2,2,3,-22],[17,5,4,22],[31,5,0,-50],[44,13,1,43],[53,2,3,30],[66,8,5,-20],[59,20,2,48],[71,27,0,73]]
]
const masks=[(x,y)=>y>2+.34*x&&x<39-.34*(y-15),(x,y)=>x>y*.32&&x<94-y*.47,(x,y)=>x>y*.65&&y<3+x*.47]
function tile(index,w,h){
 const lines=[]
 for(const [x,y,id,angle] of groups[index]){
  const a=angle*Math.PI/180,c=Math.cos(a),s=Math.sin(a)
  let prev
  for(const [u,v] of traces[id]){
   const p=[x+c*u-s*v,y+s*u+c*v]
   if(prev)lines.push([...prev,p[0]-prev[0],p[1]-prev[1]])
   prev=p
  }
 }
 function white(x,y){
  if(!masks[index](x,y))return 0
  for(const [a,b,u,v] of lines){
   const t=Math.max(0,Math.min(1,((x-a)*u+(y-b)*v)/(u*u+v*v)))
   if((x-a-u*t)**2+(y-b-v*t)**2<1.45)return 0
  }
  return 1
 }
 let packed=[]
 for(let pixel=0;pixel<w*h;pixel++){
  let n=0
  for(let j=0;j<6;j++)for(let i=0;i<6;i++)n+=white(pixel%w+(i+.5)/6,Math.floor(pixel/w)+(j+.5)/6)
  packed[pixel>>2]=(packed[pixel>>2]||0)|(Math.round(n/12)<<((pixel&3)*2))
 }
 return packed
}
console.log('static const unsigned char pattern[] = {')
tiles.forEach(([x,y,w,h],i)=>{const data=tile(i,w,h);for(let j=0;j<data.length;j+=16)console.log(data.slice(j,j+16).join(',')+',')})
console.log('};\nstatic const short tiles[][6]={'+tiles.map(t=>'{'+t.join(',')+'}').join(',')+'};')
