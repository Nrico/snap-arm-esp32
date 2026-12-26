#pragma once
static const char PAGE[] = R"HTML(<!doctype html><html lang=en><meta charset=utf-8>
<meta name=viewport content="width=device-width,initial-scale=1"><title>Robot arm</title><style>
body{font:17px system-ui;margin:0 auto;max-width:30rem;padding:1rem;background:#f6f1ea;color:#33302d}
h1{font-size:1.3rem}label{display:flex;justify-content:space-between;margin-top:1.1rem;font-weight:600}
input[type=range]{width:100%;height:2.4rem;accent-color:#d9583f}
.b{display:grid;grid-template-columns:1fr 1fr;gap:.6rem;margin:1rem 0}
button{font:inherit;padding:.8rem;border:0;border-radius:.7rem;background:#fff;color:inherit}
#stop{background:#d9583f;color:#fff;font-weight:700;grid-column:1/3}
details{margin-top:1rem}.r{display:flex;gap:.7rem;align-items:center;margin:.6rem 0}.r b{width:3.2rem}
.r input[type=number]{width:4rem;font:inherit}</style>
<h1>Robot arm</h1><div id=s></div>
<div class=b><button id=stop onclick="go('stop')">Stop</button>
<button onclick="go('home')">Center</button><button onclick="go('relax')">Relax servos</button>
<button onclick="go('hello')">Say hello</button><button onclick="go('fetch')">Fetch</button>
<button onclick="go('save')">Save pose</button><button onclick="go('play')">Play poses</button>
<button onclick="go('clear')">Clear poses</button><span id=n style="align-self:center"></span></div>
<details><summary>Setup</summary><p>If a joint moves the wrong way, tick Reverse. If it sits a few degrees off, trim it.</p><div id=u></div></details>
<script>
const N=['Turn','Lift','Elbow','Jaw'],$=i=>document.getElementById(i);let held=-1,busy=false,next=null,built=false;
function show(d){if(!built){built=true;N.forEach((n,j)=>{
$('s').insertAdjacentHTML('beforeend',`<label for=j${j}>${n}<span id=v${j}></span></label><input type=range id=j${j} min=${d.lo[j]} max=${d.hi[j]}>`);
$('u').insertAdjacentHTML('beforeend',`<div class=r><b>${n}</b><label style="margin:0"><input type=checkbox id=f${j}>&nbsp;Reverse</label><input type=number id=t${j} min=-20 max=20 aria-label="${n} trim"> °</div>`);
const e=$('j'+j);e.oninput=()=>{held=j;$('v'+j).textContent=e.value+'°';send(`/set?j=${j}&a=${e.value}`)};e.onchange=()=>held=-1;
$('f'+j).checked=d.flip[j];$('t'+j).value=d.trim[j];
$('f'+j).onchange=$('t'+j).onchange=()=>send(`/tune?j=${j}&flip=${$('f'+j).checked?1:0}&trim=${$('t'+j).value||0}`)})}
N.forEach((n,j)=>{if(held!=j){$('j'+j).value=d.want[j];$('v'+j).textContent=Math.round(d.want[j])+'°'}});
$('n').textContent=d.poses+' saved'}
async function send(u){if(busy){next=u;return}busy=true;try{show(await(await fetch(u,{method:'POST'})).json())}catch(e){}
busy=false;if(next){const x=next;next=null;send(x)}}
const go=c=>{held=-1;next=null;send('/do?c='+c)};
send('/state');setInterval(()=>{if(!busy&&held<0)send('/state')},700);
</script></html>)HTML";
