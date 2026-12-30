const $=s=>document.querySelector(s),cn=$('canvas'),g=cn.getContext('2d'),C=['#55a8ff','#4fe18a','#f4f4f1','#ff784e'],init=[0,.5,.5,.5,.5,.28,0,0],v=init.slice(),names=['cutoff','reso','env','decay','saw / pulse','sub','noise','glide']
let AC,osc=[],mix=[],gate,filters,noise,playing=-1,env=0,start=-1000,oct=0,hold=false,lock=false,press=false,used=false,shifted=()=>lock||press,grain=[]
const im=new Image()

im.src='noise106.png'
let drag=init.slice(),pos=init.slice(),clock=performance.now()
function motion(){
 const now=performance.now(),dt=Math.max(1,Math.min(100,now-clock))
 clock=now
 for(let i=0;i<8;i++){
  const k=dt/(dt+(i===6?53:18))
  drag[i]+=(v[i]-drag[i])*k
  pos[i]+=(drag[i]-pos[i])*k
  if(Math.abs(v[i]-pos[i])+Math.abs(v[i]-drag[i])<.0001)pos[i]=drag[i]=v[i]
 }
}
function panels(){
 if(!im.naturalWidth||!pos[6])return
 const t=1-pos[6]
 for(let [sx,sy,x,y,w,h,dx,dy] of [[16,48,0,48,39,112,-39,13],[9,10,9,0,94,18,0,-18],[224,18,246,0,74,38,30,-38]]){
   g.drawImage(im,sx,sy,w,h,x+Math.round(dx*t),y+Math.round(dy*t),w,h)
 }
}
function line(i,...p){g.strokeStyle=C[i];g.lineWidth=i===0?5:4;g.beginPath();for(let j=0;j<p.length;j+=2)g.lineTo(p[j],p[j+1]);g.stroke()}
function circle(x,y,r){g.beginPath();g.lineWidth=4;g.strokeStyle=C[3];g.arc(x,y,r,0,Math.PI*2);g.stroke()}
function paint(){
 g.fillStyle='black';g.fillRect(0,0,320,160);g.lineJoin=g.lineCap='round'
 motion();panels();g.save();g.translate(160,37.029);g.scale(196/206,196/206);g.translate(-160,-36)
 let e=playing<0?0:Math.exp(-(performance.now()-start)/(65+900*v[3]**2))
 env+=(e-env)*.32

 let top=36-(pos[2]-.5)*42-7*env*pos[2],s=16+68*pos[1],w=75+(pos[3]-.5)*62
 line(2,113,139,207,139);line(2,160,139,160,top);line(2,121,top,199,top)
 let angle=(pos[4]-.5)*.44,y=x=>101+3*(1-pos[0])+angle*(x-160)+pos[0]*23*Math.sin((x-57)*6*Math.PI/206),p=[]
 for(let x=57;x<=263;x++)p.push(x,y(x))
 line(0,...p)
 for(let j of [-1,1])line(0,160+j*68,y(160+j*68),160+j*102,48+angle*73*j)
 subRail(pos[5]);line(1,160-s,18,160,104,160+s,18)
 circle(160+38*pos[7],36-(pos[3]-.5)*24,20)
 for(let x of [160-w,160+w])line(3,x-18,139,x,106,x+18,139,x-18,139)
 g.restore();cn.style.opacity=1;requestAnimationFrame(paint)
}

paint()
function audio(){
 if(!AC){
 AC=new (window.AudioContext||window.webkitAudioContext)()
 filters=[AC.createBiquadFilter(),AC.createBiquadFilter()];gate=AC.createGain();gate.gain.value=0
 filters[0].connect(filters[1]);filters[1].connect(gate);let limit=AC.createDynamicsCompressor();limit.threshold.value=-11;limit.ratio.value=10;gate.connect(limit);limit.connect(AC.destination)
 for(let i=0;i<4;i++){
 let a=i<3?AC.createOscillator():AC.createBufferSource(),m=AC.createGain();m.gain.value=0
 if(i<3){a.type=i?'square':'sawtooth';osc.push(a)}else{let b=AC.createBuffer(1,AC.sampleRate*2,AC.sampleRate),d=b.getChannelData(0);for(let j=0;j<d.length;j++)d[j]=Math.random()*2-1;a.buffer=b;a.loop=true}
 a.connect(m);m.connect(filters[0]);mix.push(m);a.start()
 }}
 
 AC.onstatechange=showState
 if(AC.state!=='running')AC.resume().then(showState).catch(showState)
 showState()
}
function sound(hit=false){
 if(!AC)return
 const t=AC.currentTime
 mix.forEach((m,i)=>m.gain.setTargetAtTime([1-v[4],v[4],v[5]*.8,v[6]*.95][i],t,.009))
 filters.forEach((f,i)=>{
 f.Q.setTargetAtTime(i?0:2+v[1]*19,t,.01)
 let base=155*2**(v[0]*6.25),peak=Math.min(16000,base*2**(v[2]*4))
 let freq=f.frequency;freq.cancelScheduledValues(t)
 freq.setTargetAtTime(hit?peak:Math.min(16000,base*2**(v[2]*4*env)),t,.006)
 freq.setTargetAtTime(base,t+.018,.065+.9*v[3]**2)
 })
}
function note(n){
 audio();let t=AC.currentTime,leg=playing>=0;playing=n;start=performance.now()
 osc.forEach((a,i)=>a.frequency.setTargetAtTime(440*2**((n-69)/12)/(i===2?2:1),t,leg?.003+v[7]**2*.23:.001))
 gate.gain.cancelScheduledValues(t);gate.gain.setTargetAtTime(.22,t,.004);sound(true);lights()
}
function off(){playing=-1;if(AC)gate.gain.setTargetAtTime(0,AC.currentTime,.025);lights()}
const notes=new Map(),keys=$('#keys')
function lights(){for(let el of keys.children)el.classList.toggle('active',playing===+el.dataset.n+oct*12)}
function touch(e){
 let el=document.elementFromPoint(e.clientX,e.clientY)?.closest('.key');if(!el)return
 let n=+el.dataset.n+oct*12,id=e.pointerId;if(notes.get(id)===n)return
 notes.delete(id);notes.set(id,n);if(hold&&playing===n&&e.type==='pointerdown')off();else note(n)
}
keys.onpointerdown=e=>{keys.setPointerCapture(e.pointerId);touch(e)}
keys.onpointermove=e=>{if(keys.hasPointerCapture(e.pointerId))touch(e)}
keys.onlostpointercapture=e=>{notes.delete(e.pointerId);if(notes.size){let n=Array.from(notes.values()).pop();if(n!==playing)note(n)}else if(!hold)off()}
function stop(){notes.clear();hold=false;$('#hold').classList.remove('on');off()}
$('#hold').onclick=()=>{hold=!hold;$('#hold').classList.toggle('on',hold);if(!hold&&!notes.size)off()}
$('#mute').onclick=stop
document.onvisibilitychange=()=>{if(document.hidden)stop()}
for(let id of ['up','down'])$('#'+id).onclick=()=>{oct=Math.min(3,Math.max(-2,oct+(id==='up'?1:-1)));$('#oct').textContent=oct>0?'+'+oct:oct;lights()}
const knobs=C.map((color,i)=>{
 let k=$('#dials').children[i];k.style.setProperty('--c',color);k.tabIndex=0;k.setAttribute('role','slider')
 let base,y,index;k.onpointerdown=e=>{k.setPointerCapture(e.pointerId);if(press)used=true;index=i+4*shifted();y=e.clientY;base=v[index]}
 k.onpointermove=e=>{if(k.hasPointerCapture(e.pointerId)){v[index]=Math.max(0,Math.min(1,base+(y-e.clientY)/125));refresh()}}
 k.onkeydown=e=>{if(e.key.startsWith('Arrow')){e.preventDefault();let n=i+4*(shifted()||e.shiftKey);v[n]=Math.max(0,Math.min(1,v[n]+(/Up|Right/.test(e.key)?.02:-.02)));refresh()}}
 return k})
function refresh(){knobs.forEach((k,i)=>{let n=i+4*shifted(),a=Math.round(v[n]*100);k.style.setProperty('--a',v[n]*270-135+'deg');k.children[1].textContent=names[n];k.lastChild.textContent=a;k.setAttribute('aria-label',names[n]);k.setAttribute('aria-valuenow',a)})
 $('#shift').classList.toggle('on',shifted());$('#shift').ariaPressed=String(shifted());sound()}
let sh=$('#shift'),when
sh.onpointerdown=e=>{sh.setPointerCapture(e.pointerId);when=performance.now();used=false;press=true;refresh()}
sh.onpointerup=()=>{if(!used&&performance.now()-when<390)lock=!lock;press=false;refresh()}
sh.onpointercancel=()=>{press=false;refresh()}
$('#reset').onclick=()=>{stop();start=-1000;oct=0;$('#oct').textContent='0';lock=press=false;init.forEach((a,i)=>v[i]=a);refresh()}
document.oncontextmenu=e=>e.preventDefault();refresh()

function showState(){
 const ok=AC&&AC.state==='running'
 $('#enable').textContent=ok?'son ✓':'▶ son'
 $('#enable').classList.toggle('on',!!ok)
 $('#tip').textContent=ok?'Joue une touche. Maintiens Shift ou touche-le pour le verrouiller.':'Touche ▶ son pour activer l’audio.'
}
$('#enable').onclick=()=>{try{audio();const a=AC.createBufferSource();a.buffer=AC.createBuffer(1,16,AC.sampleRate);a.connect(AC.destination);a.start()}catch(e){$('#tip').textContent='Audio indisponible. Ouvre cette page dans Safari.'}}
