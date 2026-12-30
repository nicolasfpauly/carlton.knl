// Reserve the whole travel of the sculpture, including the empty space inside.
// Keep entire laminate marks or reject them as a unit.
function outsideShelf(x,y){
 const edge=Math.min(x,319-x)
 if(edge<2 || y<2 || y>157)return false
 if(y>=151)return edge<35||edge>55
 if(y<10)return edge<125
 if(y<18)return edge<55
 if(y<94)return edge<36
 return edge<23
}
function preparePattern(marks){
 for(const z of marks){
   z.points=z.a.map(p=>[p%256+z.x,Math.floor(p/256)+z.y])
 }
 const sorted=marks.filter(z=>z.points.every(([x,y])=>outsideShelf(x,y)))
 sorted.sort((a,b)=>a.order-b.order)
 return sorted
}
function scatter(ctx,marks,value){
 if(!value)return
 ctx.fillStyle='#eae9e3'
 const level=value*marks.length
 for(let i=0;i<level;i++){
   ctx.globalAlpha=.87*Math.min(1,level-i)
   for(const [x,y] of marks[i].points)ctx.fillRect(x,y,1,1)
 }
 ctx.globalAlpha=1
}
function subRail(value){
 const span=value<=.28?36+39*value/.28:75+36*(value-.28)/.72
 line(1,160-span,65,160+span,65)
}
