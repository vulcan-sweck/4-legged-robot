#pragma once
#include <Arduino.h>

// The whole web page. Three parts: <style> = looks, <body> = layout, <script> = behaviour.
// No internet is available on the robot's Wi-Fi, so nothing is loaded from outside.
static const char PAGE[] PROGMEM = R"HTML(<!DOCTYPE html>
<html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<title>4 Legged Robot</title>
<style>
/* Change colours here */
:root{--bg:#171320;--panel:#221c2e;--key:#2f2740;--line:#3d3352;--text:#ece8f4;--dim:#a69dbb;--accent:#ff8a3d;--good:#6fe3b2;--stop:#e5484d;color-scheme:dark}
*{box-sizing:border-box}
body{margin:0;background:var(--bg);color:var(--text);font:15px/1.45 system-ui,-apple-system,"Segoe UI",Roboto,sans-serif;padding-bottom:calc(92px + env(safe-area-inset-bottom))}
main{max-width:980px;margin:auto;padding:16px;display:grid;gap:18px}
header{display:flex;justify-content:space-between;align-items:center}
h1{font-size:24px;margin:0;letter-spacing:-.02em}
h2{font-size:16px;margin:20px 0 10px}
#link{display:flex;gap:8px;align-items:center;color:var(--dim)}
#link i{width:10px;height:10px;border-radius:50%;background:var(--stop)}
#link.on i{background:var(--good);box-shadow:0 0 10px var(--good)}
canvas{display:block;width:100%;aspect-ratio:4/3;border-radius:22px;background:radial-gradient(circle at 50% 60%,#352b4a,var(--panel) 70%);touch-action:none;cursor:grab}
#status{margin:10px 4px;min-height:44px}
.slider{background:var(--panel);border-radius:14px;padding:12px;margin:10px 0}
.slider .row{display:flex;justify-content:space-between}
.slider p{margin:2px 0 8px;color:var(--dim);font-size:13px}
select{font:inherit;color:var(--text);background:var(--key);border:0;border-radius:12px;padding:12px}
.frame{display:flex;align-items:center;gap:6px;margin:6px 0}
.frame span{flex:1}
.frame button{padding:8px 10px}
.hint{color:var(--dim);font-size:13px;margin:4px}
nav{display:flex;background:var(--panel);border-radius:14px;padding:4px}
nav button{flex:1;background:none;padding:12px 2px;font-size:13px}
nav button.sel{background:var(--key)}
button{font:inherit;color:var(--text);background:var(--key);border:1px solid transparent;border-radius:12px;padding:12px 8px;cursor:pointer;touch-action:manipulation;text-transform:capitalize}
button:hover{border-color:var(--line)}
button:active{transform:scale(.96)}
button:focus-visible,input:focus-visible{outline:2px solid var(--accent);outline-offset:2px}
button.on{background:var(--accent);color:#231004;font-weight:600}
.pad{display:grid;grid-template-columns:repeat(3,1fr);gap:8px}
.pad button{height:72px}
.pad b{display:block;font-size:22px;line-height:1.1}
.grid{display:grid;grid-template-columns:repeat(auto-fill,minmax(96px,1fr));gap:8px}
input[type=range]{width:100%;accent-color:var(--accent)}
.legs{display:grid;gap:10px}
.leg{background:var(--key);border-radius:14px;padding:12px}
.steps{list-style:none;padding:0;margin:14px 0 0;display:grid;gap:14px;counter-reset:s}
.steps>li{background:var(--panel);border-radius:16px;padding:14px 14px 14px 54px;position:relative;counter-increment:s}
.steps>li::before{content:counter(s);position:absolute;left:14px;top:14px;width:28px;height:28px;border-radius:50%;background:var(--accent);color:#231004;font-weight:700;display:grid;place-items:center}
.steps h3{margin:0 0 4px;font-size:16px}
.steps p{margin:4px 0 12px;color:var(--dim)}
button.go{background:var(--good);color:#06281a;font-weight:600}
.leg h3{margin:0 0 4px;font-size:15px}
.joint{display:grid;grid-template-columns:92px 34px 36px 34px 1fr;gap:5px;align-items:center;margin-top:8px}
.joint button{padding:7px 0}
.joint output{text-align:center;font-variant-numeric:tabular-nums}
.joint .rev{font-size:12px;padding:7px 2px}
.leg .joint:first-of-type{margin-top:6px}
[hidden]{display:none!important}
#stop{position:fixed;left:50%;transform:translateX(-50%);bottom:calc(14px + env(safe-area-inset-bottom));width:min(440px,92%);height:62px;background:var(--stop);font-size:20px;font-weight:700;box-shadow:0 8px 30px #0008}
#stop:active{transform:translateX(-50%) scale(.97)}
@media(min-width:760px){main{grid-template-columns:1.1fr 1fr;align-items:start}header{grid-column:1/-1}.stage{position:sticky;top:16px}}
@media(prefers-reduced-motion:reduce){button:active{transform:none}}
</style></head><body>
<main>
<header><h1>4 Legged Robot</h1><div id="link"><i></i><span>Connecting</span></div></header>
<section class="stage">
 <canvas id="view" aria-label="Drawing of the robot's commanded position"></canvas>
 <p id="status" role="status">Waiting for the robot.</p>
 <p class="hint">Drag to turn the view. This shows what the servos are told to do; orange feet are on the ground, white ones are lifted.</p>
</section>
<section>
 <nav><button data-tab="drive" class="sel">Drive</button><button data-tab="tricks">Tricks</button><button data-tab="rec">Record</button><button data-tab="cal">Calibrate</button><button data-tab="tune">Tune</button></nav>
 <div id="drive">
  <h2>Walk</h2>
  <div class="pad">
   <button data-c="left"><b>&#8634;</b>Turn left</button><button data-c="forward"><b>&#8593;</b>Forward</button><button data-c="right"><b>&#8635;</b>Turn right</button>
   <button data-c="sleft"><b>&#8592;</b>Step left</button><button data-c="back"><b>&#8595;</b>Back</button><button data-c="sright"><b>&#8594;</b>Step right</button>
  </div>
  <h2>Speed <output id="sp">100%</output></h2>
  <input id="speed" type="range" min="0.25" max="2" step="0.25" value="1" aria-label="Speed">
  <p class="hint">Keyboard: arrow keys walk and turn, space stops.</p>
 </div>
 <div id="tricks" hidden>
  <h2>Poses</h2><div class="grid" id="poses"></div>
  <h2>Tricks</h2><div class="grid" id="acts"></div>
 </div>
 <div id="rec" hidden>
  <h2>Record your own movement</h2>
  <p class="hint">A movement is a list of poses called frames. The robot glides from each frame to the next. Prop the robot up while you experiment.</p>
  <ol class="steps">
   <li><h3>Pose the robot</h3>
    <p>Drag the sliders and the robot follows. <b>Hip</b> swings the leg forward (+) or back (-). <b>Lift</b> swings link 2 down (+) or up (-).</p>
    <div class="grid"><button data-c="stand">Start from standing</button><button data-c="center">Start from zero</button></div>
    <div class="legs" id="posers"></div></li>
   <li><h3>Add it as a frame</h3>
    <p>Choose how long the robot takes to reach this pose, then add it. Repeat steps 1 and 2 for each pose of your movement (up to 16).</p>
    <div class="grid"><select id="dur" aria-label="Time to reach this pose"><option value="300">0.3 seconds</option><option value="600" selected>0.6 seconds</option><option value="1000">1 second</option><option value="2000">2 seconds</option></select><button id="addf" class="go">Add frame</button></div></li>
   <li><h3>Your frames</h3>
    <p id="nof">No frames yet.</p><div id="frames"></div></li>
   <li><h3>Play and save</h3>
    <p>The robot first glides to frame 1, then through the rest. Press <b>Save</b> to keep the movement after power-off.</p>
    <div class="grid"><button data-c="play">Play once</button><button data-c="playloop">Play on loop</button><button data-c="saveseq" class="go">Save</button><button id="clr">Clear all</button></div></li>
  </ol>
 </div>
 <div id="tune" hidden>
  <h2>Tune the movement</h2>
  <p class="hint">Change one slider at a time, then press Forward on the Drive tab and watch. Changes apply from the next movement. Press Save to keep them.</p>
  <div id="sliders"></div>
  <div class="grid"><button data-c="savetune" class="go">Save settings</button><button data-c="resettune">Back to defaults</button></div>
 </div>
 <div id="cal" hidden>
  <h2>Calibrate the legs</h2>
  <p class="hint">Calibrating tells the robot where "straight" is for each joint. Prop the robot on a box so its feet hang in the air, then follow the steps in order.</p>
  <ol class="steps">
   <li><h3>Move all joints to zero</h3>
    <p>Sends every servo to its middle position, which is zero. Fit the legs while it is active: link 1 pointing out in an X shape, link 2 angled slightly down.</p>
    <button data-c="center">Move all to zero</button></li>
   <li><h3>Fine-tune each joint</h3>
    <p>If a leg is a few degrees off zero, press <b>+</b> or <b>&minus;</b> to nudge it by 1 degree until it looks right. The number is how far you have nudged it.</p>
    <div class="legs" id="legs"></div></li>
   <li><h3>Check the directions</h3>
    <p>Press <b>Stand up</b>. Link 2 on every leg should swing down. If one swings up, press <b>Flip direction</b> on that leg's <b>lift</b> row. Then press <b>Swing hips forward</b>. Every foot should move toward the front. If one swings back, flip that leg's <b>hip</b> row.</p>
    <div class="grid"><button data-c="center">Back to zero</button><button data-c="stand">Stand up</button><button data-c="hipsfwd">Swing hips forward</button></div></li>
   <li><h3>Save</h3>
    <p>Keeps your nudges and flips on the robot, even after it is switched off.</p>
    <div class="grid"><button data-c="save" class="go">Save calibration</button><button id="reset">Erase saved calibration</button></div></li>
  </ol>
 </div>
</section>
</main>
<button id="stop" data-c="stop">Stop</button>
<script>
const $=id=>document.getElementById(id);
const all=s=>document.querySelectorAll(s);
let joints=null, yaw=-0.45, walking='';

function fill(box,words){for(const w of words){const b=document.createElement('button');
 b.textContent=w.replace('pushup','push-up');b.dataset.c=w;$(box).appendChild(b);}}
// Add your own command words to these lists
fill('poses',['stand','sit','lean front','lean back','lean left','lean right','relax']);
fill('acts',['wave','pushup','bow','stretch','wiggle','dance']);

const NAMES=['Front left','Front right','Hind left','Hind right'], IDS=['fl','fr','hl','hr'];
const PARTS={hip:'Hip (swing)',lift:'Lift (up/down)'};
NAMES.forEach((name,leg)=>{
 const card=document.createElement('div');card.className='leg';card.innerHTML='<h3>'+name+' leg</h3>';
 ['hip','lift'].forEach((part,p)=>{
  const i=leg*2+p, id=IDS[leg]+' '+part, row=document.createElement('div');row.className='joint';
  row.innerHTML='<span>'+PARTS[part]+'</span><button aria-label="nudge less">&minus;</button><output id="t'+i+'">0</output><button aria-label="nudge more">+</button><button class="rev">Flip direction</button>';
  const b=row.querySelectorAll('button');
  const trim=step=>{if(joints)send('trim '+id+' '+(joints[i][1]+step));};
  b[0].onclick=()=>trim(-1);b[1].onclick=()=>trim(1);b[2].onclick=()=>send('dir '+id);
  card.appendChild(row);
 });
 $('legs').appendChild(card);
});

// Sliders: [command name, title, explanation, min, max, step, unit]
const TUNE=[
 ['height','Body height','How high the body stands. Too high and it wobbles.',0,45,1,'deg'],
 ['stride','Step length','How far each leg swings per step. Longer is faster but less stable.',5,35,1,'deg'],
 ['raise','Foot lift','How high a foot is raised during a step.',10,70,1,'deg'],
 ['tilt','Weight shift','How far the body leans away from the lifted leg.',0,20,1,'deg'],
 ['step','Step time','Time for each part of a step. Larger is slower and smoother.',80,400,10,'ms']];
TUNE.forEach((t,i)=>{
 const box=document.createElement('div');box.className='slider';
 box.innerHTML='<div class="row"><b>'+t[1]+'</b><span><output id="o'+i+'"></output> '+t[6]+'</span></div><p>'+t[2]+'</p>'
  +'<input type="range" id="r'+i+'" min="'+t[3]+'" max="'+t[4]+'" step="'+t[5]+'" aria-label="'+t[1]+'">';
 $('sliders').appendChild(box);
 const r=$('r'+i);
 r.oninput=()=>$('o'+i).textContent=r.value;
 r.onchange=()=>send('tune '+t[0]+' '+r.value);
});
// Record tab: one slider per joint (index = leg*2 + 0 for hip, 1 for lift)
NAMES.forEach((name,leg)=>{
 const card=document.createElement('div');card.className='leg';card.innerHTML='<h3>'+name+' leg</h3>';
 ['hip','lift'].forEach((part,p)=>{
  const i=leg*2+p, lo=p?-45:-45, hi=p?60:45, row=document.createElement('div');
  row.innerHTML='<div class="row"><span>'+(p?'Lift (link 2 up/down)':'Hip (swing)')+'</span><output id="q'+i+'">0</output></div>'
   +'<input type="range" id="p'+i+'" min="'+lo+'" max="'+hi+'" step="1" aria-label="'+name+' '+part+'">';
  card.appendChild(row);
 });
 $('posers').appendChild(card);
});
function poseValues(){const v=i=>$('p'+i).value;
 return [0,2,4,6].map(v).concat([1,3,5,7].map(v)).join(' ');}   // hips, then lifts
let poseWait=false;
for(let i=0;i<8;i++){const r=$('p'+i);
 r.oninput=()=>{$('q'+i).textContent=r.value;
  if(!poseWait){poseWait=true;setTimeout(()=>{poseWait=false;call('/cmd?c='+encodeURIComponent('pose '+poseValues()));},120);}};}
$('addf').onclick=()=>send('addframe '+$('dur').value+' '+poseValues());
$('clr').onclick=e=>{const b=e.target;
 if(b.classList.toggle('on')){b.textContent='Press again to clear';setTimeout(()=>{b.classList.remove('on');b.textContent='Clear all';},3000);}
 else{b.textContent='Clear all';send('clearframes');}};
let seqv=-1, loadingSeq=false;
function loadSeq(){if(loadingSeq)return;loadingSeq=true;
 fetch('/seq').then(r=>r.json()).then(d=>{seqv=d.v;showFrames(d.frames);}).catch(()=>{}).finally(()=>loadingSeq=false);}
function showFrames(list){
 $('nof').hidden=list.length>0;$('frames').textContent='';
 list.forEach((f,n)=>{const row=document.createElement('div');row.className='frame';
  row.innerHTML='<span>'+(n+1)+'. &nbsp;'+(f[0]/1000)+' s</span><button>Go to</button><button>Delete</button>';
  const b=row.querySelectorAll('button');
  b[0].onclick=()=>call('/cmd?c='+encodeURIComponent('pose '+f.slice(1).join(' ')));
  b[1].onclick=()=>send('delframe '+(n+1));
  $('frames').appendChild(row);});}
all('[data-c]').forEach(b=>b.onclick=()=>send(b.dataset.c));
all('[data-tab]').forEach(t=>t.onclick=()=>all('[data-tab]').forEach(o=>{
 o.classList.toggle('sel',o===t);$(o.dataset.tab).hidden=o!==t;}));
$('speed').oninput=e=>$('sp').textContent=Math.round(e.target.value*100)+'%';
$('speed').onchange=e=>send('speed '+e.target.value);
// Reset needs two presses so calibration is not lost by accident
$('reset').onclick=e=>{const b=e.target;
 if(b.classList.toggle('on')){b.textContent='Press again to erase';setTimeout(()=>{b.classList.remove('on');b.textContent='Erase saved calibration';},3000);}
 else{b.textContent='Erase saved calibration';send('reset');}};
const KEYS={ArrowUp:'forward',ArrowDown:'back',ArrowLeft:'left',ArrowRight:'right',' ':'stop'};
onkeydown=e=>{const c=KEYS[e.key];if(c&&!e.repeat&&e.target.tagName!=='INPUT'){e.preventDefault();send(c);}};

function online(ok){$('link').className=ok?'on':'';$('link').lastChild.textContent=ok?'Connected':'No connection';}
function call(url){return fetch(url).then(r=>r.json()).then(s=>{
 joints=s.joints;online(true);$('status').textContent=s.status;
 joints.forEach((j,i)=>$('t'+i).textContent=j[1]);
 joints.forEach((j,i)=>{const r=$('p'+i);if(document.activeElement!==r){r.value=j[0];$('q'+i).textContent=j[0];}});
 if(s.seqv!==seqv)loadSeq();
 s.tune.forEach((v,i)=>{const r=$('r'+i);if(document.activeElement!==r){r.value=v;$('o'+i).textContent=v;}});
 all('.pad button').forEach(b=>b.classList.toggle('on',b.dataset.c===walking&&s.status.startsWith('Moving')));
 draw();}).catch(()=>online(false));}
function send(c){
 if(!/^(speed|trim|dir|tune|save|reset|pose|addframe|delframe|clearframes|play)/.test(c))walking=c;
 call('/cmd?c='+encodeURIComponent(c));}
function poll(){call('/state').then(()=>setTimeout(poll,200));}

// ---------- drawing ----------
const cv=$('view'), g=cv.getContext('2d');
let dragX=null;
cv.onpointerdown=e=>{dragX=e.clientX;cv.setPointerCapture(e.pointerId);};
cv.onpointerup=cv.onpointercancel=()=>dragX=null;
cv.onpointermove=e=>{if(dragX!==null){yaw+=(e.clientX-dragX)*0.01;dragX=e.clientX;draw();}};
// turns a 3D point (x = right, y = front, z = up) into a screen point
function P(x,y,z){const c=Math.cos(yaw),s=Math.sin(yaw),X=x*c-y*s,Y=x*s+y*c;
 return [200+X*1.45, 185-Y*0.75-z*1.3];}
function shape(points,stroke,width,fill){g.beginPath();points.forEach((p,i)=>i?g.lineTo(...p):g.moveTo(...p));
 if(fill){g.closePath();g.fillStyle=fill;g.fill();}
 g.strokeStyle=stroke;g.lineWidth=width;g.stroke();}
function dot(p,r,color){g.fillStyle=color;g.beginPath();g.arc(p[0],p[1],r,0,7);g.fill();}
function draw(){
 const k=devicePixelRatio||1, w=cv.clientWidth, h=cv.clientHeight;
 cv.width=w*k;cv.height=h*k;g.setTransform(k*w/400,0,0,k*h/300,0,0);
 g.lineCap=g.lineJoin='round';
 // the floor is a spider web
 const ring=(r)=>[...Array(9)].map((_,i)=>P(r*Math.cos(i*Math.PI/4),r*Math.sin(i*Math.PI/4),0));
 [35,70,105,140].forEach(r=>shape(ring(r),'#4a3f63',1));
 ring(140).forEach(p=>shape([P(0,0,0),p],'#4a3f63',1));
 if(!joints)return;
 const base=[135,45,225,315], turn=[-1,1,-1,1];
 const legs=base.map((deg,i)=>{
  const a=(deg+turn[i]*joints[i*2][0])*Math.PI/180;
  const x=Math.cos(a)>0?28:-28, y=Math.sin(a)>0?38:-38;
  return {x,y,depth:14+55*Math.sin((joints[i*2+1][0]+30)*Math.PI/180),
          knee:[x+48*Math.cos(a),y+48*Math.sin(a)],foot:[x+78*Math.cos(a),y+78*Math.sin(a)]};
 });
 const z=Math.max(...legs.map(l=>l.depth));   // lowest foot touches the floor
 legs.forEach(l=>{
  const up=z-l.depth, hip=P(l.x,l.y,z), knee=P(...l.knee,z+16), foot=P(...l.foot,up);
  dot(P(...l.foot,0),up>4?4:8,'#0006');
  shape([hip,knee],'#cfc5e6',10);shape([knee,foot],'#8d7fb0',6);
  dot(hip,7,'#ff8a3d');dot(knee,5,'#ff8a3d');dot(foot,5,up>4?'#fff':'#ff8a3d');
 });
 const body=up=>[[-28,38],[-14,50],[14,50],[28,38],[28,-38],[-28,-38]].map(p=>P(...p,z+up));
 shape(body(-8),'#1d1729',2,'#2a2239');shape(body(8),'#ff8a3d',2,'#4b3d69');
 dot(P(-8,40,z+9),3.5,'#6fe3b2');dot(P(8,40,z+9),3.5,'#6fe3b2');   // eyes mark the front
}
onresize=draw;draw();poll();
</script></body></html>)HTML";
