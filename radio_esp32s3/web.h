// DarkNeon V2 by Haczek - (c) 2026 Haczek. Wszelkie prawa zastrzezone. Patrz LICENSE.txt.
// web.h - panel WWW DarkNeon V2 i konfiguracja Wi-Fi. Dolaczany z radio_esp32s3.ino
#pragma once
#include "WebBg.h"
#include "IconPng.h"

static String layoutJson() {
  String s = "{\"o\":[";
  for (int g = 0; g < LO_N; g++) { if (g) s += ","; s += "[" + String(LO[g][0]) + "," + String(LO[g][1]) + ",0]"; }
  s += "],\"e\":[";
  for (int e = 0; e < E_N; e++) { if (e) s += ","; s += "[" + String(LE[e][0]) + "," + String(LE[e][1]) + "," + String(LE[e][2]) + "," + String(LE[e][3]) + "]"; }
  return s + "],\"bgy\":" + BGY + ",\"bgh\":" + BGH + "}";
}
static String layoutDefJson() {
  String s = "{\"o\":[";
  for (int g = 0; g < LO_N; g++) { if (g) s += ","; s += "[" + String(LODEF[g][0]) + "," + String(LODEF[g][1]) + ",0]"; }
  s += "],\"e\":[";
  for (int e = 0; e < E_N; e++) { if (e) s += ","; s += "[" + String(LEDEF[e][0]) + "," + String(LEDEF[e][1]) + "," + String(LEDEF[e][2]) + "," + String(LEDEF[e][3]) + "]"; }
  return s + "],\"bgy\":244,\"bgh\":36}";
}
static void layoutApply(JsonDocument &d) {
  for (int g = 0; g < LO_N; g++) for (int k = 0; k < 2; k++) LO[g][k] = d["o"][g][k] | 0;
  if (d["e"].is<JsonArray>()) for (int e = 0; e < E_N; e++) for (int k = 0; k < 4; k++) LE[e][k] = d["e"][e][k] | 0;
  BGY = d["bgy"] | 244; BGH = d["bgh"] | 36;
  loClamp();
}
static void layoutLoad() {
  String t = storeLoad("layout"); if (!t.length()) return;
  JsonDocument d;
  if (deserializeJson(d, t) != DeserializationError::Ok || !d["o"].is<JsonArray>()) return;
  layoutApply(d);
}

const char PORTAL_HTML[] PROGMEM = R"rawliteral(<!doctype html><meta charset=utf-8><meta name=viewport content="width=device-width,initial-scale=1">
<style>body{font-family:system-ui,sans-serif;background:#0e1116;color:#eee;padding:18px;max-width:480px;margin:auto}
input,button{width:100%;box-sizing:border-box;padding:12px;margin:5px 0;border-radius:8px;border:1px solid #2a313c;background:#151a21;color:#eee;font:inherit}
button{background:#19b8ff;color:#001;font-weight:700;border:0}.n{text-align:left;background:#151a21;color:#eee;font-weight:400;border:1px solid #2a313c}</style>
<h2>📻 DarkNeon V2 – konfiguracja Wi-Fi</h2><div style="color:#8e9aae;margin:-8px 0 10px">by Haczek</div><div id=l>Szukam sieci…</div><button class=n onclick=sc(1)>↻ Szukaj ponownie</button>
<form method=post action=/save><input id=s name=ssid placeholder="Nazwa sieci"><input name=pass type=password placeholder="Hasło">
<button>Zapisz i uruchom ponownie</button></form>
<script>
async function sc(f){document.getElementById('l').textContent='Szukam sieci…';const r=await(await fetch('/api/wifi/scan'+(f?'?fresh=1':''))).json();
if(r.scanning){setTimeout(()=>sc(0),1500);return}
const l=document.getElementById('l');l.innerHTML='';r.nets.sort((a,b)=>b.rssi-a.rssi).forEach(n=>{const b=document.createElement('button');b.className='n';b.textContent=(n.open?'🔓 ':'🔒 ')+n.ssid+'  ('+n.rssi+' dBm)';b.onclick=()=>{document.getElementById('s').value=n.ssid};l.appendChild(b)})}
sc(0)
</script>)rawliteral";

const char INDEX_HTML[] PROGMEM = R"rawliteral(<!doctype html><html lang=pl><meta charset=utf-8><meta name=viewport content="width=device-width,initial-scale=1"><title>DarkNeon V2 by Haczek</title>
<link rel=manifest href=/manifest.json><link rel=icon href=/icon-192.png><link rel=apple-touch-icon href=/icon-180.png><meta name=theme-color content="#070b14"><link rel=stylesheet href="https://fonts.googleapis.com/css2?family=Orbitron:wght@600;800&display=swap"><meta name=mobile-web-app-capable content=yes><meta name=apple-mobile-web-app-capable content=yes><meta name=apple-mobile-web-app-title content=DarkNeon>
<style>
:root{--bg:#070b14;--p:rgba(14,21,38,.74);--a:#19b8ff;--o:#ff9f1a;--t:#eaf0ff;--m:#93a1bd;--l:rgba(120,150,210,.24)}
*{box-sizing:border-box}
body{margin:0;color:var(--t);font:15px/1.45 system-ui,-apple-system,"Segoe UI",sans-serif;background:linear-gradient(rgba(5,8,18,.12),rgba(5,8,18,.62)),url(/bg.jpg) center/cover fixed #070b14;min-height:100vh}
header{padding:12px 18px;border-bottom:1px solid var(--l);display:flex;gap:14px;align-items:center;flex-wrap:wrap;position:sticky;top:0;background:rgba(7,11,20,.78);backdrop-filter:blur(14px);-webkit-backdrop-filter:blur(14px);z-index:5;box-shadow:0 2px 24px rgba(25,184,255,.18)}
header b{font-size:21px;letter-spacing:.3px;background:linear-gradient(90deg,var(--a),var(--o));-webkit-background-clip:text;background-clip:text;color:transparent;text-shadow:none}
header>small{font-size:12px}
.np{flex:1;min-width:200px}.np span{font-weight:600}.np small{color:var(--m);display:block;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
nav{display:flex;gap:8px;padding:12px 18px;overflow:auto;max-width:1000px;margin:auto}
nav button{border-radius:20px;padding:8px 16px}
main{padding:0 18px 50px;max-width:1000px;margin:auto}
button,.btn{background:rgba(22,32,56,.8);color:var(--t);border:1px solid var(--l);border-radius:10px;padding:8px 13px;cursor:pointer;font:inherit;white-space:nowrap;transition:.15s}
button:hover{border-color:var(--a);box-shadow:0 0 12px rgba(25,184,255,.35)}
button.on,button.pri{background:linear-gradient(135deg,var(--a),#3d7bff);color:#001;border-color:transparent;font-weight:700;box-shadow:0 0 14px rgba(25,184,255,.4)}
input,select{background:rgba(10,16,30,.7);color:var(--t);border:1px solid var(--l);border-radius:10px;padding:9px;font:inherit;min-width:0}
input:focus,select:focus{outline:none;border-color:var(--a);box-shadow:0 0 10px rgba(25,184,255,.35)}
input[type=range]{padding:0;accent-color:var(--a)}input[type=color]{padding:2px;height:36px;width:56px;cursor:pointer}
.row{display:grid;grid-template-columns:1.2fr 2fr 1fr auto auto auto auto auto;gap:6px;margin:6px 0;align-items:center}
.card{background:var(--p);backdrop-filter:blur(12px);-webkit-backdrop-filter:blur(12px);border-radius:16px;padding:16px;margin:14px 0;border:1px solid var(--l);box-shadow:0 8px 30px rgba(0,0,0,.35)}
details.card>summary{cursor:pointer;font-weight:700;list-style:none;font-size:16px}
details.card>summary::before{content:"▸ ";color:var(--o)}details.card[open]>summary::before{content:"▾ "}
.res{display:flex;gap:12px;align-items:center;padding:10px;border-bottom:1px solid var(--l)}
.res img{width:44px;height:44px;border-radius:8px;object-fit:contain;background:#000}.res div{flex:1;min-width:0}
.res small{color:var(--m);display:block}.res b{display:block;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
label{display:block;margin:10px 0 4px;color:var(--m)}.hide{display:none}.f{display:flex;gap:8px;flex-wrap:wrap;align-items:center}
table td{padding:5px 16px 5px 0}td:first-child{color:var(--m)}
.cg{display:grid;grid-template-columns:repeat(auto-fill,minmax(270px,1fr));gap:2px 26px}.cg .f{justify-content:flex-start}.cg .f span{width:170px}
header::after{content:"";position:absolute;left:0;right:0;bottom:-1px;height:2px;background:linear-gradient(90deg,transparent,var(--a),var(--o),#b36bff,transparent);background-size:200% 100%;animation:sh 7s linear infinite}
@keyframes sh{to{background-position:200% 0}}
.card{border-left:3px solid var(--a);transition:.2s}.card:hover{box-shadow:0 8px 34px rgba(25,184,255,.22)}
main>section>.card:nth-of-type(2n){border-left-color:var(--o)}main>section>.card:nth-of-type(3n){border-left-color:#b36bff}
nav button.on{box-shadow:0 0 18px rgba(25,184,255,.6)}
#toast{position:fixed;bottom:18px;left:50%;transform:translateX(-50%);background:linear-gradient(135deg,var(--a),#3d7bff);color:#001;padding:10px 20px;border-radius:22px;font-weight:700;opacity:0;transition:.3s;pointer-events:none;box-shadow:0 0 20px rgba(25,184,255,.5)}
@media(max-width:760px){.row{grid-template-columns:1fr 1fr}}
:root{--bg:#050a1c;--p:rgba(8,16,38,.82);--l:rgba(25,184,255,.3)}
body{background:radial-gradient(ellipse at 20% 0,rgba(25,184,255,.13),transparent 55%),radial-gradient(ellipse at 90% 100%,rgba(255,159,26,.10),transparent 50%),linear-gradient(rgba(4,7,18,.80),rgba(4,7,18,.90)),url(/bg.jpg) center/cover fixed #050a1c}
header{border-bottom:1.5px solid rgba(25,184,255,.55)}
header b{font-family:Orbitron,system-ui,sans-serif;font-weight:800;letter-spacing:2px;font-size:20px;background:linear-gradient(90deg,#19b8ff,#ff9f1a);-webkit-background-clip:text;background-clip:text;color:transparent;filter:drop-shadow(0 0 8px rgba(25,184,255,.55))}
header>small{font-family:Orbitron,system-ui,sans-serif;color:var(--o)!important;letter-spacing:2px;font-size:11px}
.card{border-radius:18px;border:1.5px solid rgba(25,184,255,.5);box-shadow:0 0 18px rgba(25,184,255,.16),inset 0 0 22px rgba(25,184,255,.05)}
.neo{font-family:Orbitron,system-ui,sans-serif;letter-spacing:1.5px;color:var(--a);text-shadow:0 0 10px rgba(25,184,255,.6);font-size:14px}
.tiles{display:grid;grid-template-columns:repeat(auto-fill,minmax(150px,1fr));gap:12px;margin:14px 0}
.tile{display:block;text-align:left;white-space:normal;padding:14px;border-radius:18px;background:var(--p);border:1.5px solid rgba(25,184,255,.55);box-shadow:0 0 16px rgba(25,184,255,.18),inset 0 0 18px rgba(25,184,255,.05);min-height:104px}
.tile:nth-child(even){border-color:rgba(255,159,26,.6);box-shadow:0 0 16px rgba(255,159,26,.16),inset 0 0 18px rgba(255,159,26,.05)}
.tile:hover{transform:translateY(-2px);box-shadow:0 0 24px rgba(25,184,255,.45)}.tile:nth-child(even):hover{box-shadow:0 0 24px rgba(255,159,26,.45)}
.tile i{font-style:normal;font-size:26px;display:block;margin-bottom:4px}.tile b{font-family:Orbitron,system-ui,sans-serif;font-size:13px;letter-spacing:1px;display:block}
.tile small{color:var(--m);display:block;margin-top:3px;font-size:12px;line-height:1.3}
nav{align-items:center}nav b{font-family:Orbitron,system-ui,sans-serif;color:var(--a);letter-spacing:1.5px;font-size:15px}
#plbox{height:340px;overflow-y:auto;position:relative;border-radius:14px;border:1.5px solid var(--lfr,rgba(255,159,26,.5));background:var(--lbg,rgba(3,8,22,.6));margin-top:10px;overscroll-behavior:contain}
#pl{padding:6px 8px}
.pr{display:flex;align-items:center;gap:10px;height:46px;padding:0 10px;border-radius:12px;cursor:pointer;border:1.5px solid transparent;color:var(--lt,var(--m));transition:background .2s,border-color .2s,color .2s}
.pr:hover{background:rgba(25,184,255,.08)}
.pr .n{color:var(--ln,inherit);width:34px;text-align:right;font-variant-numeric:tabular-nums;font-size:13px}
.pr canvas,.pr .ph{width:34px;height:34px;border-radius:50%;flex:none;background:#000;display:flex;align-items:center;justify-content:center;font-size:13px;color:var(--m)}
.pr .nm{flex:1;min-width:0;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.pr .lv{display:none;font:800 10px Orbitron,system-ui,sans-serif;letter-spacing:1px;color:var(--llv,var(--o));align-items:center;gap:4px}
.pr.cur{background:var(--lcb,rgba(25,184,255,.14));border-color:var(--lcbd,var(--a));color:var(--lc,#fff);font-weight:700;box-shadow:0 0 16px var(--lcbd,rgba(25,184,255,.4))}.pr.cur .n{color:var(--lc,#fff)}
.pr.cur .lv{display:flex}.pr.cur .lv::after{content:"";border-left:11px solid var(--llv,var(--o));border-top:7px solid transparent;border-bottom:7px solid transparent;filter:drop-shadow(0 0 5px var(--o))}
.pr.cur .lv::before{content:"";width:7px;height:7px;border-radius:50%;background:#ff3b3b;box-shadow:0 0 8px #ff3b3b;animation:bl 1.2s infinite}
@keyframes bl{50%{opacity:.25}}
#lm{position:fixed;inset:0;background:rgba(2,5,14,.82);backdrop-filter:blur(6px);z-index:20;display:flex;align-items:center;justify-content:center;padding:14px}
#lm.hide{display:none}
.cg .f span.f{width:auto}.cg{grid-template-columns:repeat(auto-fill,minmax(400px,1fr))!important}
input[id^=h_],input[id^=lh_]{width:108px!important;font-size:14px}
.hg{display:grid;grid-template-columns:minmax(0,1fr) 340px;gap:14px;align-items:start}.hl{min-width:0}
#pcard{position:sticky;top:76px;margin:14px 0}
.pn{font-weight:700;font-size:17px;margin-top:8px}.pt{color:var(--m);min-height:1.4em;margin-bottom:8px}
.pb{gap:8px;justify-content:space-between}.pb button{flex:1;font-size:18px}
@media(max-width:900px){.hg{grid-template-columns:1fr}#pcard{position:static;order:-1}.hl{order:1}.cg{grid-template-columns:1fr!important}}
.pr,.pr:hover{margin:4px 0;border:1.5px solid transparent;background:linear-gradient(var(--lrb,#050c1e),var(--lrb,#050c1e)) padding-box,linear-gradient(90deg,var(--lb1,#19b8ff) 50%,var(--lb2,#ff9f1a) 50%) border-box}
.pr:hover{filter:brightness(1.3)}
.pr.cur,.pr.cur:hover{background:linear-gradient(var(--lcb,#0f3550),var(--lcb,#0f3550)) padding-box,linear-gradient(90deg,var(--lb1,#19b8ff) 50%,var(--lb2,#ff9f1a) 50%) border-box;border-color:transparent}
button.sm{padding:4px 8px}.tile.on{background:linear-gradient(135deg,rgba(25,184,255,.35),rgba(255,159,26,.25));color:var(--t)}
html[data-th=pc]{--a:#00e5ff;--o:#ff8a00;--p:rgba(4,12,34,.9)}
html[data-th=pc] body{background:radial-gradient(ellipse at 50% -10%,rgba(0,229,255,.2),transparent 60%),#030a1f}
html[data-th=syn]{--a:#ff2bd6;--o:#ffe600;--p:rgba(24,6,40,.86);--l:rgba(255,43,214,.35)}
html[data-th=syn] body{background:linear-gradient(180deg,#1a0533 0%,#2d0b4e 55%,#5b0f55 100%) fixed #1a0533}
#lm .card{max-width:520px;width:100%;max-height:92vh;overflow:auto;margin:0}
.lmt{display:flex;gap:6px;margin:10px 0}.lmt button{flex:1;padding:8px 6px;white-space:normal}
.lmg{display:grid;grid-template-columns:repeat(auto-fill,minmax(64px,1fr));gap:8px;margin-top:8px}
.lmg img{width:100%;aspect-ratio:1;object-fit:contain;background:#000;border-radius:10px;border:1.5px solid var(--l);cursor:pointer}.lmg img:hover{border-color:var(--o)}
/* ===== v5 ===== */
:root{--cb:#070e22}html[data-th=pc]{--cb:#040c20}html[data-th=syn]{--cb:#1b0733}
html,body{height:100%}
body{display:flex;flex-direction:column;overflow:hidden}
header{position:relative;flex:none;padding:8px 16px}
.hr{display:flex;flex-direction:column;align-items:flex-end;line-height:1.25;margin-left:auto;font-size:12px;color:var(--m)}
.hr b{font:700 17px Orbitron,system-ui,sans-serif;letter-spacing:1px;background:none;color:var(--t);filter:none;-webkit-text-fill-color:currentColor}
#tiles{flex:none;display:flex;gap:8px;padding:8px 14px;overflow-x:auto}
#tiles .tile{flex:1 1 0;min-width:118px;min-height:0;padding:7px 10px;display:flex;align-items:center;gap:8px;border-radius:12px}
#tiles .tile i{font-size:22px;margin:0}#tiles .tile b{font-size:11px;white-space:nowrap}#tiles .tile small{font-size:10px;margin:0;white-space:nowrap;overflow:hidden;text-overflow:ellipsis;max-width:120px}
#tiles .tile>div{min-width:0}
.tile.on{background:linear-gradient(var(--cb),var(--cb)) padding-box,linear-gradient(var(--gd,90deg),var(--a) 30%,var(--o) 70%) border-box!important;box-shadow:0 0 18px var(--a)}
main{flex:1;min-height:0;overflow:hidden;padding:0 14px 6px;max-width:none;width:100%;margin:0}
main>section{height:100%;overflow-y:auto}
#sh{overflow:hidden}
.hg{height:100%;display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:12px}
.hg>.col{min-height:0;display:flex;flex-direction:column;overflow:hidden;margin:0}
#pcard{position:static;overflow-y:auto}
#lcard #plbox{flex:1;height:auto;min-height:0}
#scard>.card{flex:none;margin:0 0 10px}#scard #res{flex:1;min-height:0;overflow:auto;margin:0}
footer{flex:none;padding:4px 10px 6px!important}
#toast{z-index:50}
.card,.tile,.row,.res{border:1.5px solid transparent!important;background:linear-gradient(var(--cb),var(--cb)) padding-box,linear-gradient(var(--gd,90deg),var(--a) 30%,var(--o) 70%) border-box!important}
.card:nth-child(even),.tile:nth-child(even),.row:nth-child(even),.res:nth-child(even),.pr:nth-child(even){--gd:270deg}
.row{padding:6px;border-radius:12px;grid-template-columns:44px 1.2fr 2fr 1fr auto auto auto auto auto}
canvas.rl,span.rl{width:40px;height:40px;border-radius:50%;background:#000;display:block}
.pr,.pr:hover{background:linear-gradient(var(--lrb,#050c1e),var(--lrb,#050c1e)) padding-box,linear-gradient(var(--gd,90deg),var(--lb1,#19b8ff) 30%,var(--lb2,#ff9f1a) 70%) border-box}
.pr.cur,.pr.cur:hover{background:linear-gradient(var(--lcb,#0f3550),var(--lcb,#0f3550)) padding-box,linear-gradient(var(--gd,90deg),var(--lb1,#19b8ff) 30%,var(--lb2,#ff9f1a) 70%) border-box}
#s1:not(.hide){display:flex;flex-direction:column;overflow:hidden}
#s1>.f{flex:none;margin-bottom:8px}#s1 #rows{flex:1;min-height:0;overflow-y:auto}#s1>.card{flex:none;margin:8px 0 0}
.nets{display:grid;grid-template-columns:repeat(auto-fill,minmax(260px,1fr));gap:8px;max-height:340px;overflow-y:auto}
.net{display:flex;align-items:center;gap:10px;padding:9px 12px;border-radius:12px;cursor:pointer;border:1.5px solid var(--l);background:rgba(8,16,38,.6)}
.net:hover,.net.sel{border-color:var(--o);box-shadow:0 0 12px rgba(255,159,26,.35)}
.net .nn2{flex:1;min-width:0;white-space:nowrap;overflow:hidden;text-overflow:ellipsis;font-weight:600}.net small{color:var(--m)}
@media(max-width:900px){body{overflow:auto;display:block}#tiles{position:sticky;top:0;z-index:6;background:rgba(5,8,20,.94)}main{overflow:visible}main>section{height:auto}#sh{overflow:visible}.hg{display:block;height:auto}.hg>.col{margin:10px 0;overflow:visible}#lcard #plbox{height:340px;flex:none}#scard #res{max-height:420px}#s1:not(.hide){display:block}#s1 #rows{max-height:none}.header .hr{display:none}.row{grid-template-columns:44px 1fr 1fr}}
/* ===== v6 ===== */
.hg{grid-template-rows:minmax(0,1fr)}
.card,.tile,.row,.res{background:linear-gradient(var(--cb),var(--cb)) padding-box,linear-gradient(var(--gd,90deg),color-mix(in srgb,var(--a) 50%,#0a1226) 30%,color-mix(in srgb,var(--o) 50%,#0a1226) 70%) border-box!important;box-shadow:0 0 10px rgba(25,184,255,.06)}
.pr,.pr:hover{background:linear-gradient(var(--lrb,#050c1e),var(--lrb,#050c1e)) padding-box,linear-gradient(var(--gd,90deg),color-mix(in srgb,var(--lb1,#19b8ff) 50%,#0a1226) 30%,color-mix(in srgb,var(--lb2,#ff9f1a) 50%,#0a1226) 70%) border-box}
.pr.cur,.pr.cur:hover{background:linear-gradient(var(--lcb,#0f3550),var(--lcb,#0f3550)) padding-box,linear-gradient(var(--gd,90deg),var(--lb1,#19b8ff) 30%,var(--lb2,#ff9f1a) 70%) border-box}
.tile.on{box-shadow:0 0 12px rgba(25,184,255,.35)}
/* naglowek */
header{display:grid!important;grid-template-columns:1fr auto 1fr;align-items:center;gap:12px;padding:8px 16px}
header::after{display:none}
.hl2{display:flex;flex-direction:column;min-width:0}.hl2 .tt{display:flex;align-items:baseline;gap:10px}
.neon,header b.neon{background:linear-gradient(90deg,var(--a),var(--o),var(--a));background-size:200% 100%;-webkit-background-clip:text;background-clip:text;color:transparent!important;-webkit-text-fill-color:transparent;animation:nm 7s linear infinite;filter:drop-shadow(0 0 6px color-mix(in srgb,var(--a) 45%,transparent))}
@keyframes nm{to{background-position:200% 0}}
.hl2 .tt b{font-size:22px}.hl2 .np{min-width:0;margin-top:2px}
.hc{display:flex;flex-direction:column;align-items:center;line-height:1.2;text-align:center}
.hc #hclk{font:800 34px Orbitron,system-ui,sans-serif;letter-spacing:3px}.hc #hdt{font:600 15px Orbitron,system-ui,sans-serif;letter-spacing:1px}
.hc .hl3{font:600 14px Orbitron,system-ui,sans-serif;letter-spacing:1px;display:flex;gap:10px}
.hr2{justify-self:end;position:relative}
.thm{position:absolute;right:0;top:44px;z-index:30;min-width:210px;padding:6px;border-radius:14px;background:var(--cb);border:1.5px solid color-mix(in srgb,var(--a) 50%,#0a1226);box-shadow:0 8px 30px rgba(0,0,0,.5)}
.thm.hide{display:none}.thm button{display:flex;gap:10px;align-items:center;width:100%;margin:2px 0;text-align:left;border-color:transparent;background:transparent}
.thm button.on{border-color:var(--o)}
/* odtwarzacz */
#pcard:not(.x){display:flex;flex-direction:column;gap:8px;overflow:hidden;position:relative}
.pdisc{position:relative;width:min(220px,44%);aspect-ratio:1;margin:2px auto 0;flex:none}
.vinyl{position:absolute;inset:0;border-radius:50%;background:repeating-radial-gradient(circle,#0b0f1c 0 2px,#151b2e 2px 4px);box-shadow:0 0 0 3px color-mix(in srgb,var(--a) 55%,#0a1226),0 0 26px color-mix(in srgb,var(--a) 40%,transparent),0 0 50px color-mix(in srgb,var(--o) 22%,transparent)}
.vinyl::before{content:"";position:absolute;inset:0;border-radius:50%;background:conic-gradient(from 0deg,transparent 0 20%,rgba(255,255,255,.08) 25%,transparent 30% 70%,rgba(255,255,255,.08) 75%,transparent 80%)}
.vinyl.spin{animation:sp 6s linear infinite}@keyframes sp{to{transform:rotate(360deg)}}
#pdl{position:absolute;left:30%;top:30%;width:40%;height:40%;border-radius:50%;background:#000;box-shadow:0 0 0 3px var(--o)}
.eqv{flex:1;min-height:70px;display:flex;align-items:flex-end;gap:3px;padding:4px 2px}
.eqv i{flex:1;height:100%;transform-origin:bottom;transform:scaleY(.05);border-radius:3px 3px 1px 1px;background:linear-gradient(to top,var(--a),var(--o));box-shadow:0 0 8px color-mix(in srgb,var(--a) 40%,transparent)}
.pn{font-size:20px;text-align:center;margin:2px 0 0;min-height:1.3em}.pt{text-align:center;margin:0;min-height:1.3em}
.pb{gap:8px;justify-content:center}.pb button{flex:1;font-size:18px;padding:8px}
.tone{display:grid;grid-template-columns:62px 1fr 50px;gap:6px;align-items:center;font-size:13px;color:var(--m)}.tone b{color:var(--t);text-align:right}
.tone input{width:100%}
/* Moje stacje: przeciaganie */
.dh{cursor:grab;touch-action:none;user-select:none;color:var(--m);font-size:18px;text-align:center;padding:6px 0}
.row{grid-template-columns:22px 44px 1.2fr 2fr 1fr auto auto auto auto auto}
.row.drag{position:relative;z-index:10;box-shadow:0 10px 30px rgba(0,0,0,.6),0 0 16px var(--a)!important;opacity:.96}
/* status 2 kolumny */
.st2{display:grid;grid-template-columns:1fr 1fr;gap:0 28px}
/* pogoda */
#wxc{flex:none;margin:0 0 10px}#wxc .f{flex-wrap:nowrap;justify-content:space-between}#wxt{font-size:15px;margin-top:4px}
/* uklad */
#s5:not(.hide){display:grid;grid-template-columns:minmax(0,1.5fr) minmax(300px,1fr);gap:12px;overflow:hidden}
#s5>.card{margin:0;overflow:auto;min-height:0}.lr{overflow-y:auto;min-height:0;padding-right:4px}.lr>.card{margin:0 0 10px}
#lob{width:min(100%,calc((100vh - 290px)*1.5))!important;max-width:none!important}
@media(max-width:900px){header{display:block!important}.hc{margin:8px 0}.hr2{margin-top:6px;justify-self:auto}.pdisc{width:150px}.eqv{min-height:60px;flex:none;height:60px}#s5:not(.hide){display:block;overflow:visible}#lob{width:100%!important}.st2{grid-template-columns:1fr}.row{grid-template-columns:22px 44px 1fr 1fr}}
/* v6 fix: wysokosci przez flex, nie procenty */
.hg{align-items:stretch}
#pcard,#lcard,#scard{margin:0!important}#pcard{top:auto!important}#pcard:not(.x){overflow-y:auto}.pdisc{width:min(170px,21vh)!important}.eqv{min-height:50px}.pb button{padding:6px}.tone{font-size:12px}#pcard:not(.x){gap:6px}
main{display:flex;flex-direction:column}
main>section{height:auto;flex:1 1 0;min-height:0}
#sh:not(.hide){display:flex;flex-direction:column;overflow:hidden}
#sh .hg{flex:1 1 0;min-height:0;height:auto}
#s5:not(.hide){grid-template-rows:minmax(0,1fr)}
@media(max-width:900px){main{display:block}main>section{flex:none}#sh:not(.hide){display:block}#sh .hg{display:block}}
#wmap{border-radius:14px;border:1.5px solid var(--l);overflow:hidden;background:#0a1226}#gres{max-height:300px;overflow:auto}@media(max-width:900px){.wg{grid-template-columns:1fr}}

/* ===== v9 ===== */
#wxc{display:flex;align-items:center;gap:8px;margin:0!important;padding:0;border:0!important;background:none!important;box-shadow:none!important}
#wxt{font-size:12px;line-height:1.25;margin:0;text-align:right}
button.ic{padding:4px 9px;font-size:16px;line-height:1;border-radius:10px}
.hr2{display:flex;align-items:center;gap:12px}
#scard #res{padding:2px 8px}.res{padding:4px 8px;gap:8px}.res img{width:30px;height:30px}.res small{font-size:11px}.res b{font-size:13px}.res button{padding:3px 10px;font-size:12px}
/* pogoda: dwie kolumny */
#s3.ww:not(.hide){display:flex;flex-direction:column;overflow:hidden;font-size:13px}
#s3.ww>.card.pw{flex:1;min-height:0;margin:0;display:grid;grid-template-columns:minmax(0,1fr) minmax(0,1fr);gap:16px}
.pw .pwl{grid-column:1;min-height:0;overflow:auto;padding-right:6px}
.pw .pwr{grid-column:2;display:flex;flex-direction:column;min-height:0}
.pw{overflow:hidden}#wmap{flex:1;min-height:220px;height:auto}#gres{max-height:96px;overflow:auto;margin-top:6px}
#s3.ww label{margin-top:6px;font-size:12px}#s3.ww input,#s3.ww select,#s3.ww button{padding:5px 8px;font-size:13px}
#s3.ww>div[data-g=all]{margin:8px 0 0!important}
/* wyglad: podglad po lewej, ustawienia po prawej */
#s3.wa:not(.hide){display:grid;grid-template-columns:min(480px,40vw) minmax(0,1fr);grid-template-rows:auto minmax(0,1fr) auto;gap:12px;overflow:hidden}
#s3.wa>#subt{grid-column:1/-1;grid-row:1;margin:0!important}
#s3.wa>[data-pin]{grid-column:1;grid-row:2;align-self:start;margin:0}
#s3.wa>.card[data-sub]{grid-column:2;grid-row:2;margin:0;overflow:auto;min-height:0}
#s3.wa>div[data-g=all]{grid-column:1/-1;grid-row:3;margin:0!important}
#s3 [data-pin].hide{display:none}
#subt{margin:0 0 8px!important}#subt button.tile{display:flex;flex-direction:row;align-items:center;gap:8px;padding:6px 14px!important;min-height:0!important;height:auto}#subt button.tile i{font-size:18px}#subt button.tile b{font-size:12px}
#s3.wa>[data-pin] canvas#lvc{width:min(100%,calc((100vh - 520px)*1.5))!important;min-width:300px}
#s3.wa [data-pin] label{font-size:12px;margin-top:4px}#s3.wa [data-pin] .f button{padding:4px 10px;font-size:13px}
.pw{grid-template-rows:minmax(0,1fr)}
/* system: status mniejszy */
#st table td{font-size:12px;padding:2px 8px}#st.st2{gap:0 18px}
@media(max-width:900px){#s3.wa:not(.hide),#s3.ww:not(.hide){display:block;overflow:visible}#s3.ww>.card.pw{display:block}.pw .pwr{margin-top:10px}#wmap{height:260px;flex:none}}

/* ===== v10 ===== */
.hl2 .np{display:flex;flex-direction:column;gap:3px;margin-top:5px;min-width:0}
.np .r1{display:flex;align-items:center;gap:12px;min-width:0}
#npn{font:700 18px Orbitron,system-ui,sans-serif;letter-spacing:1.5px;color:var(--t);text-shadow:0 0 10px color-mix(in srgb,var(--a) 55%,transparent);white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
#npk{flex:none;font:700 12px Orbitron,system-ui,sans-serif;letter-spacing:1px;padding:3px 10px;border-radius:999px;border:1.5px solid color-mix(in srgb,var(--o) 75%,transparent);color:var(--o);box-shadow:0 0 10px color-mix(in srgb,var(--o) 30%,transparent)}#npk:empty{display:none}
#npt{font:500 13px Orbitron,system-ui,sans-serif;color:var(--m);letter-spacing:.5px}
#wxt{text-align:right}.wr1{display:flex;justify-content:flex-end;align-items:center;gap:10px}.wi{font-size:34px;line-height:1}
.wc{font:700 22px Orbitron,system-ui,sans-serif;letter-spacing:1px}.wtp{font:700 24px Orbitron,system-ui,sans-serif;color:var(--t)}
.wr2{font-size:13px;color:var(--m);margin-top:5px}
#pp{font-size:14px!important;white-space:nowrap}
#rows .row,#rows .row:nth-child(n){grid-template-columns:22px 44px 1.2fr 2fr auto auto auto!important}
.row .rl{cursor:grab;touch-action:none}.dh{padding:10px 0}
#s3.wa>#subt{grid-column:2;grid-row:1;margin:0 0 8px!important}
#s3.wa>[data-pin]{grid-column:1;grid-row:1/span 2;align-self:start;overflow:hidden}
#s3.wa>.card[data-sub]{grid-row:2}
#s3.wa>[data-pin] canvas#lvc{width:min(100%,calc((100vh - 480px)*1.5))!important;min-width:300px}
@media(max-width:900px){#rows .row,#rows .row:nth-child(n){grid-template-columns:22px 44px 1fr 1fr!important}#s3.wa>#subt,#s3.wa>[data-pin]{grid-column:auto;grid-row:auto}}

/* ===== v11 projektant ===== */
#s6:not(.hide){display:grid;grid-template-columns:minmax(0,1.3fr) minmax(300px,1fr);gap:14px;overflow:hidden}
.cul{display:flex;flex-direction:column;gap:8px;min-height:0;min-width:0}
#cuc{width:min(100%,calc((100vh - 290px)*1.5));aspect-ratio:3/2;border-radius:12px;border:1.5px solid var(--l);cursor:crosshair;touch-action:none;background:#000;display:block}
#s6 .cur{display:flex;flex-direction:column;gap:8px;min-height:0;min-width:0}
#culist{flex:0 1 150px;overflow:auto;min-height:60px}#cuprop{flex:1;overflow:auto;margin:0;min-height:0}
.cuit{display:flex;gap:6px;align-items:center;padding:4px 8px;border-radius:10px;border:1px solid var(--l);margin:3px 0;cursor:pointer;font-size:13px}.cuit.on{border-color:var(--o);background:rgba(255,159,26,.12)}
.cuit button{padding:1px 8px;font-size:12px}
.pf{display:inline-flex;flex-direction:column;font-size:11px;color:var(--m);margin:3px 8px 3px 0;gap:2px}.pf input,.pf select{font-size:13px;padding:4px 6px}
@media(max-width:900px){#s6:not(.hide){display:block;overflow:visible}#cuc{width:100%}}

/* ===== v12 motywy strony ===== */
html[data-th=ember]{--a:#ff4d4d;--o:#ffb000;--p:rgba(26,6,6,.88);--l:rgba(255,77,77,.35);--cb:#1a0606}
html[data-th=ember] body{background:radial-gradient(ellipse at 50% -10%,rgba(255,77,77,.2),transparent 60%),linear-gradient(180deg,#1a0606 0%,#2a0c0c 100%) fixed #1a0606}
html[data-th=matrix]{--a:#00ff6a;--o:#b6ff00;--p:rgba(3,18,8,.88);--l:rgba(0,255,106,.35);--cb:#031208}
html[data-th=matrix] body{background:radial-gradient(ellipse at 50% -10%,rgba(0,255,106,.2),transparent 60%),linear-gradient(180deg,#031208 0%,#06240f 100%) fixed #031208}
html[data-th=violet]{--a:#b36bff;--o:#ff4fd8;--p:rgba(18,6,42,.88);--l:rgba(179,107,255,.35);--cb:#12062a}
html[data-th=violet] body{background:radial-gradient(ellipse at 50% -10%,rgba(179,107,255,.2),transparent 60%),linear-gradient(180deg,#12062a 0%,#1d0a42 100%) fixed #12062a}
html[data-th=ice]{--a:#7fe8ff;--o:#ffffff;--p:rgba(6,20,28,.88);--l:rgba(127,232,255,.35);--cb:#06141c}
html[data-th=ice] body{background:radial-gradient(ellipse at 50% -10%,rgba(127,232,255,.2),transparent 60%),linear-gradient(180deg,#06141c 0%,#0b2a38 100%) fixed #06141c}
html[data-th=gold]{--a:#ffc400;--o:#ff7a00;--p:rgba(21,16,4,.88);--l:rgba(255,196,0,.35);--cb:#151004}
html[data-th=gold] body{background:radial-gradient(ellipse at 50% -10%,rgba(255,196,0,.2),transparent 60%),linear-gradient(180deg,#151004 0%,#2a2008 100%) fixed #151004}
html[data-th=mono]{--a:#e6edf7;--o:#93a1bd;--p:rgba(11,13,18,.88);--l:rgba(230,237,247,.35);--cb:#0b0d12}
html[data-th=mono] body{background:radial-gradient(ellipse at 50% -10%,rgba(230,237,247,.2),transparent 60%),linear-gradient(180deg,#0b0d12 0%,#171b24 100%) fixed #0b0d12}
html[data-th=ocean]{--a:#00c2ff;--o:#00ffb3;--p:rgba(3,18,30,.88);--l:rgba(0,194,255,.35);--cb:#03121e}
html[data-th=ocean] body{background:radial-gradient(ellipse at 50% -10%,rgba(0,194,255,.2),transparent 60%),linear-gradient(180deg,#03121e 0%,#06263a 100%) fixed #03121e}
html[data-th=rose]{--a:#ff6fa5;--o:#ffd1e3;--p:rgba(26,7,19,.88);--l:rgba(255,111,165,.35);--cb:#1a0713}
html[data-th=rose] body{background:radial-gradient(ellipse at 50% -10%,rgba(255,111,165,.2),transparent 60%),linear-gradient(180deg,#1a0713 0%,#2e0d22 100%) fixed #1a0713}
#s5>.card:first-child{overflow:hidden}#lob{width:min(100%,calc((100vh - 345px)*1.5))!important;max-width:720px!important}
#s3.wa>div[data-g=all]{display:none!important}
.rtc{display:inline-flex;gap:2px}.rtc button.sm{padding:4px 8px}#rtl{margin-top:12px;gap:8px}

/* ===== v13 ===== */
.thm{display:grid;grid-template-columns:repeat(2,minmax(138px,1fr));gap:4px;min-width:300px;max-width:94vw;max-height:calc(100vh - 80px);overflow:auto}
.thm.hide{display:none}.thm button{margin:0;padding:6px 8px;font-size:12px;gap:8px}.thm button span:first-child{font-size:17px!important}.thm button small{font-size:10px}.thm button b{font-size:12px;letter-spacing:.5px;white-space:nowrap}
.pr .lv{margin-left:auto;flex:none;gap:6px}.pr.cur .lv::after{display:none}.pr.cur .lv::before{background:#ff2b2b;box-shadow:0 0 8px #ff2b2b;animation:bl .9s infinite}

/* ===== v15 ===== */
#s3.wa:not(.hide){grid-template-rows:auto minmax(0,1fr)!important}
#s3.wa>[data-pin]{grid-column:1;grid-row:2;align-self:start}
#s3.wa>#subt{grid-column:1;grid-row:1;margin:0!important;align-self:start;display:flex;flex-wrap:wrap;gap:8px}
#s3.wa>#subt button.tile{flex:1 1 140px}
#s3.wa>.card[data-sub]{grid-column:2;grid-row:1/span 2}
#s3.wa>[data-pin] canvas#lvc{width:min(100%,calc((100vh - 540px)*1.5))!important}
@media(max-width:900px){#s3.wa>[data-pin],#s3.wa>#subt,#s3.wa>.card[data-sub]{grid-column:auto;grid-row:auto}}
#s3.wa .cg .f span{font-size:13.5px}
#s3.wa .cg input,#s3.wa .cg select{padding:5px 8px;font-size:13px}
#s3.wa .cg button{padding:4px 7px;font-size:13px}
#s3.wa .cg input[type=color]{height:30px}

/* ===== v18: telefon (tylko waskie ekrany) ===== */
@media(max-width:700px){
 body{font-size:14px}
 header{padding:8px 10px!important}
 .tt b{font-size:17px!important}.tt small{font-size:11px!important}
 #npn{font-size:14px!important}#npk{font-size:11px!important;padding:2px 8px!important}#npt{font-size:12px!important}
 .hc{margin:4px 0!important}#hclk{font-size:30px!important;line-height:1.1}#hdt{font-size:13px!important}.hl3{font-size:12px!important}
 .hr2{display:flex!important;align-items:center;gap:8px;flex-wrap:wrap;margin-top:4px!important}
 #wxt{font-size:12px!important}#thb{padding:6px 10px;font-size:13px}
 .thm{position:fixed!important;left:8px!important;right:8px!important;top:56px!important;min-width:0!important;max-width:none!important;grid-template-columns:1fr 1fr!important}
 #tiles{padding:6px 8px!important;gap:6px!important;scrollbar-width:none}#tiles::-webkit-scrollbar{display:none}
 #tiles .tile{flex:0 0 auto!important;min-width:0!important;padding:6px 10px!important;gap:6px!important}
 #tiles .tile i{font-size:18px!important}#tiles .tile b{font-size:11px!important}#tiles .tile small{display:none!important}
 .card{padding:10px!important;border-radius:14px!important}
 .card b.neo,.card h3{font-size:14px}
 button,input,select,textarea{font-size:14px}
 button{padding:7px 11px}
 #s3.wa>#subt{display:flex!important;gap:6px}#s3.wa>#subt button.tile{flex:1 1 0!important;padding:6px 8px!important}#s3.wa>#subt button.tile b{font-size:11px!important}
 #s3.wa .cg{grid-template-columns:1fr!important}
 #s3.wa .cg .f span{font-size:13px}
 #lvc,#lob{width:100%!important;max-width:100%!important;height:auto!important}
 .res{grid-template-columns:34px 1fr auto auto!important;gap:6px!important;padding:6px!important}.res img{width:34px;height:34px}
 .pdisc{width:120px!important}
 footer{font-size:11px;padding:8px}
 table{font-size:13px}
 #plbox{height:300px!important}
 #rows .row,#rows .row:nth-child(n){grid-template-columns:22px 44px 1fr 46px 46px!important;gap:6px!important;padding:8px!important}
 #rows .row>input:nth-of-type(1){grid-column:3/6}#rows .row>input:nth-of-type(2){grid-column:1/6}#rows .row>button:nth-of-type(1){grid-column:1/4}
 #rows .row input{min-width:0}
 #rows .row,#rows .row:nth-child(n){grid-template-columns:28px 52px 1fr 56px 56px!important;gap:10px 8px!important;padding:12px!important;margin-bottom:10px!important}
 #rows .row>input:nth-of-type(2){display:none!important}
 #rows .row>input:nth-of-type(1){grid-column:3/6;min-height:46px}
 #rows .row>button{min-height:46px}
 #rows .row>button:nth-of-type(1){grid-column:1/4}
 .thm{z-index:200!important;top:70px!important;max-height:calc(100vh - 90px)!important}
 #tiles{z-index:50}
 header{position:relative!important;z-index:120!important}
 button{min-height:40px}
 input[type=range]{margin:10px 0}
 .hg>.col{margin:14px 0!important}.card{margin-bottom:12px!important}
 #pcard button,.pbtns button{min-height:48px}
 #plbox .pr{padding:10px 8px!important;margin-bottom:6px!important}
 #s0 .card,#sh .card{padding:14px!important}
}
</style>
<header><div class=hl2><div class=tt><b class=neon>DARKNEON RADIO</b><small class=neon>by HACZEK</small></div><div class=np><div class=r1><span id=npn>—</span><span id=npk></span></div><small id=npt></small></div></div>
<div class=hc><b id=hclk class=neon></b><span id=hdt class=neon></span><div class=hl3><span id=hip class=neon></span><span id=hwx class="neon hide"></span></div></div>
<div class=hr2><div id=wxc><span id=wxt>—</span><button class=ic onclick=wxRef() title="Odśwież pogodę">↻</button></div><button id=thb onclick=thMenu()>🎨 Motyw ▾</button><div id=thm class="thm hide"></div></div></header>
<div id=tiles></div>
<nav id=nav class=hide></nav>
<div id=warn class="card hide" style="margin:0 16px;border-color:#ff9f1a;color:#ffb866">⚠ Pamięć plików radia nie działa – ustawienia i stacje zapisują się w pamięci zapasowej, ale logo stacji są wyłączone. Sprawdź schemat partycji (patrz instrukcja).</div>
<main>
<section id=sh><div class=hg>
<aside class="card col" id=pcard>
<div class=pdisc><div class=vinyl id=vinyl></div><canvas id=pdl width=84 height=84></canvas></div>
<div id=pn class="pn neon">—</div><div id=pt class=pt></div>
<div id=eqv class=eqv></div>
<div class="f pb"><button onclick="ctl({step:-1})">⏮</button><button class=pri id=pp onclick=ppToggle()>⏸ Pauza</button><button onclick="ctl({step:1})">⏭</button><button id=mb onclick="ctl({mute:!NOW.muted})">🔊 Wycisz</button></div>
<div class=tone><span>🔊 Głośność</span><input type=range id=vol min=0 max=100 oninput="ctl({vol:+this.value});$('#vv').textContent=this.value+'%'"><b id=vv></b></div>
<div class=tone><span>Basy</span><input type=range id=e0 min=-12 max=6 oninput=eq()><b id=e0v></b></div>
<div class=tone><span>Średnie</span><input type=range id=e1 min=-12 max=6 oninput=eq()><b id=e1v></b></div>
<div class=tone><span>Soprany</span><input type=range id=e2 min=-12 max=6 oninput=eq()><b id=e2v></b></div>
<div class="f" style="gap:6px"><button onclick="setEq(0,0,0)">Płaski</button><button onclick="setEq(5,0,3)">Bas+</button><button onclick="setEq(-2,3,5)">Głos</button><button onclick="setEq(4,-1,4)">Rock</button></div>
</aside>
<div class="card col" id=lcard><div class=f style="justify-content:space-between"><b class=neo>LISTA STACJI</b></div>
<div id=plbox><div id=pl></div></div></div>
<div class=col id=scard>
<div class=card><div class=f><input id=q placeholder="Nazwa stacji (puste = wszystkie stacje z wybranego kraju)" style="flex:1" onkeydown="if(event.key=='Enter')search()">
<select id=cc onchange=search()><option value=PL>Polska</option><option value="">Cały świat</option><option value=GB>Wielka Brytania</option><option value=DE>Niemcy</option><option value=FR>Francja</option><option value=IT>Włochy</option><option value=ES>Hiszpania</option><option value=NL>Holandia</option><option value=CZ>Czechy</option><option value=SK>Słowacja</option><option value=UA>Ukraina</option><option value=IE>Irlandia</option><option value=CA>Kanada</option><option value=US>USA</option></select>
<button class=pri onclick=search()>Szukaj</button></div>
</div>
<div id=res class="card hide"></div><audio id=pv></audio>
</div>
</div></section>
<section id=s0 class=hide></section>
<section id=s1 class=hide>
<div class=f style="justify-content:space-between;gap:12px"><div class=f><button class=pri onclick=saveSt()>Zapisz kolejność i zmiany</button><span id=msg></span></div>
<div class=f id=stbk style="gap:8px"><span style="color:var(--m);font-size:12px;max-width:260px;line-height:1.3">Kopia listy stacji na komputerze: zapisz do pliku, a później wczytaj z powrotem (np. po wymianie radia).</span><button onclick=stExp() title="Pobiera plik .json z całą listą stacji">⬇ Zapisz listę stacji</button><button onclick="$('#stf').click()" title="Wczytuje listę stacji z pliku .json">⬆ Wczytaj listę stacji</button><input type=file id=stf class=hide accept=".json,application/json" onchange=stImp(this)></div></div>
<div id=rows></div><datalist id=cols></datalist>
<div class=card><b>Dodaj ręcznie</b><div class=row style="grid-template-columns:1fr 2fr auto"><input id=nn placeholder="Nazwa"><input id=nu placeholder="Adres strumienia (http://…)"><button class=pri onclick=add()>Dodaj</button></div></div>
</section>
<section id=s2 class=hide></section>
<section id=s3 class=hide>
<div class="card pw" data-g=w><div class=pwl><b>Miasto i pogoda</b>
<label>Miasto do pogody</label><input id=city>
<label>Nazwa wyświetlana na ekranie (puste = jak wyżej)</label><input id=wxl placeholder="np. Londyn">
<label><input type=checkbox id=autoloc onchange="if(this.checked){$('#uc').checked=false;ucT()}"> Wykryj miasto i strefę czasową automatycznie (z adresu IP)</label>
<label><input type=checkbox id=uc onchange="if(this.checked)$('#autoloc').checked=false;ucT()"> Użyj współrzędnych geograficznych (zamiast szukania po nazwie miasta)</label>
<div id=ucb class=hide><div class=f><span>Szerokość</span><input id=lat type=number step=0.0001 style="width:130px" placeholder="np. 52.2297"><span>Długość</span><input id=lon type=number step=0.0001 style="width:130px" placeholder="np. 21.0122"></div>
<small style="color:var(--m)">Współrzędne weź z map (np. Google Maps: prawy przycisk na miejscu). Nazwa miasta powyżej służy wtedy tylko jako opis. Strefa czasowa i czas letni ustawiają się same po wybraniu miejsca na mapie lub z listy wyników.</small></div>
<label style="display:none"><input type=checkbox id=wxm onchange=wxmt()> Wpisz pogodę ręcznie (zamiast pobierać z internetu)</label>
<div id=wxman class=hide style="display:none!important">
<div class=f><span>Temperatura</span><input id=mT type=number step=0.5 style="width:90px"><span>min</span><input id=mMin type=number step=0.5 style="width:90px"><span>maks</span><input id=mMax type=number step=0.5 style="width:90px"></div>
<div class=f style="margin-top:8px"><span>Wilgotność %</span><input id=mHum type=number style="width:90px"><span>Wiatr km/h</span><input id=mWind type=number style="width:90px"><span>Zachmurzenie %</span><input id=mCloud type=number style="width:90px"></div>
<div class=f style="margin-top:8px"><select id=mCode><option value=0>Bezchmurnie</option><option value=1>Pogodnie</option><option value=2>Zmienne zachm.</option><option value=3>Pochmurno</option><option value=45>Mgła</option><option value=51>Mżawka</option><option value=61>Deszcz</option><option value=71>Śnieg</option><option value=80>Ulewy</option><option value=95>Burza</option></select>
<select id=mDay><option value=1>Dzień</option><option value=0>Noc</option></select></div></div>
<label style="display:none"><input type=checkbox id=dst> Automatyczna zmiana czasu (letni / zimowy)</label>
<label style="display:none">Strefa czasowa</label><div class=f style="display:none"><select id=tzs onchange="$('#tz').value=this.value"><option value="CET-1CEST,M3.5.0,M10.5.0/3">Polska / Europa Środkowa</option><option value="GMT0BST,M3.5.0/1,M10.5.0">Wielka Brytania</option><option value="IST-1GMT0,M10.5.0,M3.5.0/1">Irlandia</option><option value="EET-2EEST,M3.5.0/3,M10.5.0/4">Europa Wschodnia</option><option value="EST5EDT,M3.2.0,M11.1.0">USA wschód</option></select><input id=tz style="flex:1"></div></div><div class=pwr><div class=f style="margin:0 0 6px"><input id=gq placeholder="Szukaj miejscowości, np. Spytkowice" style="flex:1" onkeydown="if(event.key=='Enter')geo()"><button onclick=geo()>Szukaj</button></div>
<div class=f style="margin:8px 0"><button onclick=tmNow()>🕒 Aktualizuj czas teraz</button><small id=tmsg style="color:var(--m)">Pobiera godzinę z internetu i od razu ustawia wybraną strefę.</small></div><small id=tzl style="color:var(--m);display:block;margin-bottom:6px"></small>
<div id=wmap></div><small id=wcap style="color:var(--m);display:block;margin-top:4px">Kliknij na mapie, żeby wybrać dokładne miejsce. Nazwa miejscowości wpisze się sama.</small><div id=gres></div></div></div>
<div class=card data-g=a data-pin=lv><div class=f style="justify-content:space-between"><b class=neo>PODGLĄD RADIA NA ŻYWO</b><div class=f><label style="margin:0"><input type=checkbox id=lvauto onchange=lvTick()> Odświeżaj</label><button onclick=lvGet()>↻ Teraz</button><button onclick=lvPng()>⤓ Zapisz PNG</button></div></div>
<canvas id=lvc width=480 height=320 style="width:100%;max-width:100%;aspect-ratio:3/2;border-radius:14px;border:1.5px solid var(--l);margin-top:10px;background:#000;display:block"></canvas>
<small id=lvs style="color:var(--m);display:block;margin-top:6px">Podgląd odświeża się co kilka sekund. Ruchome elementy (korektor, napisy, czas) pokazują się tu tylko jako stop-klatka.</small>
<label style="margin-top:8px">Jasność wyświetlacza (zmienia się od razu)</label><input id=bright type=range min=10 max=255 style="width:100%" oninput=brLive(this.value) onchange=brSave(this.value)><label><input type=checkbox id=stlist> Pokazuj listę stacji z zaznaczeniem, gdy kręcisz gałką stacji</label><label><input type=checkbox id=flip onchange=flipSet(this.checked)> Obróć ekran radia o 180° (gdy wyświetlacz jest zamontowany do góry nogami; działa od razu)</label></div>
<div class=card data-g=a data-sub=col><div class=f style="justify-content:space-between"><b>Kolory elementów</b><div class=f><button class=pri onclick=saveSet()>Zapisz ustawienia</button><button onclick=colReset()>Przywróć domyślne</button></div></div>
<small style="color:var(--m)">Zmiana działa od razu na ekranie radia.</small>
<div class=f style="margin:10px 0"><b>Profile:</b><select id=pfsel></select><button onclick=pfLoad()>Wczytaj</button><button onclick=pfDel()>Usuń</button><input id=pfn placeholder="Nazwa nowego profilu" style="flex:1;min-width:140px"><button class=pri onclick=pfSave()>Zapisz bieżące kolory</button></div><div id=cols2></div></div>
<div class=card data-g=a data-sub=rt><div class=f style="justify-content:space-between"><b class=neo>GOTOWE MOTYWY RADIA</b><button class=pri onclick=saveSet()>Zapisz ustawienia</button></div><small style="color:var(--m);display:block;margin:4px 0 8px">Dark Neon (główny) jest stały. Pozostałe możesz usunąć z listy przyciskiem ✕ (wracają przyciskiem „Przywróć usunięte”). Twoje profile zostają bez zmian.</small><div class=f><button onclick=bkSave()>⬇ Zapisz wygląd do pliku</button><button onclick="$('#bkf').click()">⬆ Wczytaj wygląd z pliku</button><button onclick="lcReset();toast('Wyczyszczono kolory listy na stronie')">↺ Domyślne kolory listy (strona)</button><button class=pri onclick="dnMain()">🌃 Dark Neon (główny)</button></div>
<div class=f id=rtl></div>
</div>
<div class=card data-g=n><b>Wi-Fi</b> <button onclick="scan(1)">↻ Szukaj sieci</button> <button onclick="if(confirm('Zrestartować radio?'))act('/api/restart','Restart…')">⏻ Restart radia</button><div id=nets style="margin:8px 0"></div>
<div class=f><input id=ssid placeholder="Nazwa sieci"><input id=pass type=password placeholder="Hasło"></div><small style="color:var(--m)">Zostaw puste, aby nie zmieniać. Zmiana restartuje radio.</small></div>
<div data-g=all style="margin:14px 0"><button class=pri onclick=saveSet()>Zapisz ustawienia</button> <span id=msg2></span></div></section>
<section id=s4 class=hide><div class=card data-sub=up><b>⬆ Aktualizacja programu radia</b><div style="color:var(--m);font-size:13px;margin:4px 0 8px">Twoja wersja: <b id=otcur>-</b>. Radio samo pobierze nową wersję z GitHuba (plik firmware.bin z najnowszego wydania) albo wgrasz plik .bin sam. Podczas aktualizacji muzyka się zatrzymuje, a radio restartuje się po kilkudziesięciu sekundach. Stacje i ustawienia zostają.</div>
<div class=f><span>Repozytorium GitHub</span><input id=otrepo style="width:260px" placeholder="konto/repozytorium"><button onclick=otChk()>🔎 Sprawdź aktualizację</button></div>
<div id=otmsg style="margin:8px 0;color:var(--m)"></div><pre id=otnote class=hide style="white-space:pre-wrap;color:var(--m);font-size:13px;margin:0 0 8px"></pre>
<div class=f><button class="pri hide" id=otgo onclick=otGo()>⬆ Aktualizuj teraz</button></div>
<div id=otbar class=hide style="height:14px;border-radius:8px;background:rgba(255,255,255,.1);overflow:hidden;margin:8px 0"><div id=otfill style="height:100%;width:0;background:linear-gradient(90deg,var(--a,#27c4ff),var(--b,#ff9f1a))"></div></div>
<hr style="border:0;border-top:1px solid rgba(255,255,255,.12);margin:12px 0"><div class=f><button onclick="$('#otf').click()">📁 Wgraj plik .bin z komputera</button><input type=file id=otf accept=".bin" class=hide onchange=otUp(this)></div></div>
<div class=card data-sub=bk><b>💾 Wygląd i kopia ustawień</b><div style="color:var(--m);font-size:13px;margin:4px 0 8px">Kolory radia, układ ekranu, profile i wygląd strony w jednym pliku. Bez stacji i bez hasła Wi-Fi, więc plik możesz wysłać znajomemu, a on wczyta go u siebie w panelu. Po wgraniu nowego programu lub czyszczeniu pamięci też wczytaj go z powrotem.</div>
<div class=f><button class=pri onclick=bkSave()>⬇ Zapisz kopię do pliku</button><button onclick="$('#bkf').click()">⬆ Wczytaj z pliku</button><input type=file id=bkf accept=".json,application/json" class=hide onchange=bkLoad(this)></div></div>
<div class=card data-sub=st><div id=st class=st2></div></div>
<div class=card data-sub=lg><b>Ostatnie komunikaty audio</b><pre id=alog style="white-space:pre-wrap;color:var(--m);font-size:13px;margin:8px 0 0"></pre></div></section>
<section id=s6 class=hide><div class=cul>
<div class=f style="justify-content:space-between;gap:8px"><label style="margin:0"><input type=checkbox id=cuon onchange=cuMeta()> Używaj własnego ekranu na radiu</label><div class=f><button onclick=cuUndo() title="Cofnij">↶</button><button onclick=cuRedo() title="Ponów">↷</button><button class=pri onclick=cuSave()>💾 Zapisz i pokaż na radiu</button></div></div>
<canvas id=cuc width=480 height=320></canvas>
<div class=f><label style="margin:0">Tło <input type=color id=cubg value="#050c1e" oninput=cuMeta()></label><label style="margin:0"><input type=checkbox id=cuph onchange=cuMeta()> zdjęcie jako tło</label><button onclick=cuExp()>⤓ Eksport</button><button onclick="$('#cuf').click()">⤒ Import</button><input type=file id=cuf class=hide accept=".json,application/json" onchange="cuImp(this.files[0]);this.value=''"></div>
<small style="color:var(--m)">Podgląd w przeglądarce jest przybliżony (czcionki na radiu są inne). Pola z danymi są na radiu zawsze na wierzchu.</small></div>
<div class=cur><div class=f><button onclick="cuNew('rect')">▭ Prostokąt</button><button onclick="cuNew('circle')">● Koło</button><button onclick="cuNew('line')">╱ Linia</button><button onclick="cuNew('text')">T Napis</button><button onclick="cuNew('data')">◈ Dane</button><button onclick=cuDemo()>📄 Przykład</button></div>
<div id=culist></div><div id=cuprop class=card></div></div></section>
<section id=s5 class=hide>
<div class=card><b style="font-size:17px">🧩 Edytor układu ekranu głównego – na żywo</b>
<div style="color:var(--m);font-size:12.5px;margin:4px 0 8px">Wybierz element z listy albo kliknij go na schemacie. Przeciągaj myszką (palcem) lub używaj strzałek – zmiany widać od razu na ekranie radia (odświeżenie trwa ok. pół sekundy). <b>Zapisz układ</b> zapamiętuje go na stałe. Niebieskie ramki to całe panele, pomarańczowa – wybrany element.</div>
<div id=lob style="position:relative;width:100%;max-width:720px;aspect-ratio:3/2;margin:auto;background:linear-gradient(rgba(5,8,18,.35),rgba(5,8,18,.6)),url(/bg.jpg) center/cover;border:1px solid var(--l);border-radius:10px;touch-action:none;overflow:hidden"></div></div>
<div class=lr><div class=card><div class=f style="margin-bottom:10px"><select id=lsel2 style="flex:1;min-width:220px" onchange="lpick(this.value)"></select>
<b id=lpos style="color:var(--o);min-width:120px"></b></div>
<div class=f style="gap:6px"><span style="color:var(--m)">Przesuń:</span><button onclick="lmv(-1,0)">◀</button><button onclick="lmv(0,-1)">▲</button><button onclick="lmv(0,1)">▼</button><button onclick="lmv(1,0)">▶</button>
<span style="color:var(--m);margin-left:6px">krok</span><select id=lstep><option>1<option selected>2<option>5<option>10</select></div>
<div class=f id=ltxt style="gap:6px;margin-top:10px"><span style="color:var(--m)">Wielkość:</span><button onclick="lsz(-1)">A−</button><button onclick="lsz(1)">A+</button><span id=lszv style="color:var(--m);min-width:70px"></span>
<span style="color:var(--m);margin-left:6px">Grubość:</span><button id=lwt onclick="lwt()">pogrubiona</button></div>
<div class=f style="gap:10px;margin-top:10px"><label style="margin:0;display:flex;gap:6px;align-items:center;color:var(--t)"><input type=checkbox id=lvis onchange="lvis(this.checked)">widoczny</label><button onclick="lrst1()">↺ Reset tego elementu</button></div></div>
<div class=card><div class=f><b>Profile układu:</b><select id=lpsel></select><button onclick=lpLoad()>Wczytaj</button><button onclick=lpDel()>Usuń</button><input id=lpn placeholder="Nazwa nowego profilu" style="flex:1;min-width:140px"><button class=pri onclick=lpSave()>Zapisz profil</button></div></div>
<div class=card><div class=f><button class=pri onclick="lsave()">💾 Zapisz układ</button><button onclick="lreset()">Przywróć domyślny</button></div></div>
</div></section>
</main><footer style="text-align:center;color:var(--m);font-size:12px;padding:18px 10px 26px">DarkNeon V2 · by Haczek · © 2026 Haczek – wszelkie prawa zastrzeżone</footer><div id=lm class=hide><div class=card>
<div class=f style="justify-content:space-between"><b class=neo>LOGO STACJI</b><button onclick=lmClose()>✕</button></div>
<div id=lmt style="color:var(--m);margin:2px 0 8px"></div>
<div class=f style="justify-content:center;gap:22px"><div style="text-align:center"><canvas id=lmc width=168 height=168 style="border-radius:50%;background:#000;border:1.5px solid var(--a)"></canvas><small style="display:block;color:var(--m)">podgląd (jak na ekranie)</small></div>
<div style="text-align:center"><canvas id=lmcur width=84 height=84 style="border-radius:50%;background:#000;border:1.5px solid var(--l)"></canvas><small style="display:block;color:var(--m)">obecne logo</small></div></div>
<label>Rozmiar w kółku: <b id=lmsv>80%</b></label><input type=range id=lms min=40 max=130 value=80 style="width:100%" oninput="LM.sc=this.value/100;$('#lmsv').textContent=this.value+'%';lmDraw()">
<div class=f style="margin:10px 0 0"><span>Tło:</span><input type=color id=lmbg value="#000000" oninput="LM.bg=this.value;lmDraw()"><button onclick="LM.ox=LM.oy=0;lmDraw()">⌖ Wyśrodkuj</button><small style="color:var(--m)">Przeciągnij obraz w podglądzie, żeby go przesunąć.</small></div>
<div class=lmt><button id=lmb0 onclick=lmTab(0)>📁 Plik / zdjęcie</button><button id=lmb1 onclick=lmTab(1)>🌐 Z adresu URL</button><button id=lmb2 onclick=lmTab(2)>🔍 Szukaj w bazie</button></div>
<div id=lmp0><input type=file id=lmf accept="image/*" style="width:100%" onchange=lmFile(this.files[0])><small style="color:var(--m)">Na telefonie możesz wybrać zdjęcie z galerii albo zrobić nowe aparatem.</small></div>
<div id=lmp1 class=hide><div class=f><input id=lmurl placeholder="https://…/logo.png" style="flex:1"><button class=pri onclick=lmUrl()>Pobierz</button></div><small style="color:var(--m)">Adres obrazka (png, jpg, ico, svg). Gdy strona blokuje pobranie, spróbuję przez serwer pośredniczący.</small></div>
<div id=lmp2 class=hide><div class=f><input id=lmq style="flex:1" onkeydown="if(event.key=='Enter')lmSearch()"><button class=pri onclick=lmSearch()>Szukaj</button></div><div id=lmres class=lmg></div></div>
<div class=f style="margin-top:14px;justify-content:flex-end"><button onclick=lmClose()>Anuluj</button><button class=pri id=lmok onclick=lmApply()>Zastosuj logo</button></div>
</div></div>
<div id=toast></div>
<script>
const $=s=>document.querySelector(s);let ST=[],SET={},T=0,NOW={},R=[];
const esc=s=>String(s??'').replace(/&/g,'&amp;').replace(/"/g,'&quot;').replace(/</g,'&lt;');
const TABS=['🔍 Szukaj stacji','⭐ Moje stacje','🎚 Korektor','⚙ Ustawienia','📊 System','🧩 Układ'];
$('#nav').innerHTML=TABS.map((t,i)=>`<button id=t${i} onclick=tab(${i})>${t}</button>`).join('');

let LOD=null,LSEL='e0',LTM=null,LP={};
const GBOX=[[139,6,202,64],[10,22,112,26],[360,22,118,26],[6,79,156,177],[318,79,156,177],[6,265,189,47],[207,244,66,58],[285,265,189,47]];
const GNAME=['Zegar (cały panel)','Wi-Fi i dBm','Głośność','Panel pogody (cały)','Panel „Teraz gra” (cały)','Dolne lewe pole (całe)','Środek – NA ŻYWO','Dolne prawe pole (całe)'];
const EBOX=[[144,8,192,40],[141,48,198,18],[40,88,116,18],[20,88,14,18],[14,108,62,48],[76,114,68,42],[145,119,12,18],[16,159,140,18],[14,178,70,18],[88,178,70,18],[16,200,138,3],[18,210,12,16],[38,210,118,18],[16,232,18,14],[38,230,118,18],[340,88,90,15],[444,83,16,20],[340,108,120,28],[340,137,120,22],[340,176,120,40],[340,224,120,5],[340,232,56,15],[396,232,64,15],[16,280,18,18],[42,279,60,20],[104,279,46,20],[142,279,42,20],[297,279,165,20]];
const EPAR=[0,0,3,3,3,3,3,3,3,3,3,3,3,3,3,4,4,4,4,4,4,4,4,5,5,5,5,7];
const ENAME=['Godzina','Data','Miejscowość','Ikona pinezki','Ikona pogody','Temperatura','Litera C przy temperaturze','Opis pogody','Min','Maks','Linia pozioma','Ikona kropli','Wilgotność','Ikona wiatru','Wiatr','Napis „Teraz gra”','Ikona nuty','Nazwa stacji (góra)','Wykonawca i tytuł (dół)','Widmo (słupki)','Pasek bufora','Czas odtwarzania','Bufor %','Gwiazdka','Licznik ulubionych','Rodzaj strumienia (MP3…)','Bitrate','Nazwa stacji'];
const EGRP=['Zegar','Zegar','Pogoda','Pogoda','Pogoda','Pogoda','Pogoda','Pogoda','Pogoda','Pogoda','Pogoda','Pogoda','Pogoda','Pogoda','Pogoda','Teraz gra','Teraz gra','Teraz gra','Teraz gra','Teraz gra','Teraz gra','Teraz gra','Teraz gra','Dolne lewe pole','Dolne lewe pole','Dolne lewe pole','Dolne lewe pole','Dolne prawe pole'];
const EBOLD=[1,1,1,-1,-1,1,1,1,1,1,-1,-1,1,-1,1,0,-1,1,1,-1,-1,0,0,-1,1,1,1,1]; // 1 pogrubiony, 0 zwykły, -1 bez tekstu
let LDV=null;const LDEF=()=>LDV?JSON.parse(JSON.stringify(LDV)):({o:Array.from({length:8},()=>[0,0,0]),e:Array.from({length:28},()=>[0,0,0,0]),bgy:244,bgh:36});
const cl=(v,a,b)=>Math.max(a,Math.min(b,v));
function clampAll(){const o=LOD.o;o.forEach((v,i)=>{const b=GBOX[i];v[0]=cl(v[0],-b[0],480-b[0]-b[2]);v[1]=cl(v[1],-b[1],320-b[1]-b[3])});
 LOD.e.forEach((v,i)=>{const b=EBOX[i],g=o[EPAR[i]];v[0]=cl(v[0],-(b[0]+g[0]),480-(b[0]+g[0])-b[2]);v[1]=cl(v[1],-(b[1]+g[1]),320-(b[1]+g[1])-b[3]);v[2]=cl(v[2],-4,4)})}
function lget(){return LSEL[0]=='g'?LOD.o[+LSEL.slice(1)]:LOD.e[+LSEL.slice(1)]}
async function loadLo(){try{LDV=await(await fetch('/api/layoutdef')).json();LOD=await(await fetch('/api/layout')).json();LP=await(await fetch('/api/layprofiles')).json()}catch(e){toast('Nie można pobrać układu');return}
 if(!LOD.e)LOD.e=LDEF().e;lfillsel();lpfill();lrender()}
function lfillsel(){let h='<optgroup label="Całe panele">'+GNAME.map((n,i)=>`<option value=g${i}>${n}</option>`).join('')+'</optgroup>';
 const gs=[...new Set(EGRP)];gs.forEach(g=>{h+=`<optgroup label="${g}">`+ENAME.map((n,i)=>EGRP[i]==g?`<option value=e${i}>${n}</option>`:'').join('')+'</optgroup>'});$('#lsel2').innerHTML=h;$('#lsel2').value=LSEL}
function lpick(v){LSEL=v;lrender()}
function lrender(){const b=$('#lob');b.innerHTML='';const w=b.clientWidth/480;
 const mk=(id,bx,off,lbl,kind)=>{const sel=id==LSEL,d=document.createElement('div'),x=(bx[0]+off[0])*w,y=(bx[1]+off[1])*w;
  const hidden=kind=='e'&&(LOD.e[+id.slice(1)][3]&1);
  d.style.cssText=`position:absolute;box-sizing:border-box;border:${sel?2:1}px ${kind=='g'?'dashed':'solid'} ${sel?'#ff9f1a':(kind=='g'?'#3d7bff':'#19d3c5')};background:${sel?'rgba(255,159,26,.22)':(kind=='g'?'rgba(61,123,255,.08)':'rgba(25,211,197,.10)')};border-radius:4px;color:#dff;font-size:10px;overflow:hidden;cursor:move;opacity:${hidden?.35:1};left:${x}px;top:${y}px;width:${Math.max(bx[2]*w,8)}px;height:${Math.max(bx[3]*w,8)}px;z-index:${kind=='g'?1:2}`;
  if(bx[3]*w>13&&bx[2]*w>40)d.textContent=lbl;
  d.onpointerdown=e=>{e.stopPropagation();LSEL=id;$('#lsel2').value=id;const v=lget(),sx=e.clientX,sy=e.clientY,ox=v[0],oy=v[1];d.setPointerCapture(e.pointerId);
   d.onpointermove=m=>{v[0]=ox+Math.round((m.clientX-sx)/w);v[1]=oy+Math.round((m.clientY-sy)/w);clampAll();d.style.left=(bx[0]+off[0])*w+'px';d.style.top=(bx[1]+off[1])*w+'px';linfo()};
   d.onpointerup=()=>{d.onpointermove=null;lsend();lrender()};linfo()};
  b.appendChild(d)};
 LOD.o.forEach((v,i)=>mk('g'+i,GBOX[i],v,GNAME[i],'g'));
 LOD.e.forEach((v,i)=>{const g=LOD.o[EPAR[i]];mk('e'+i,EBOX[i],[v[0]+g[0],v[1]+g[1]],ENAME[i],'e')});
 linfo()}
function linfo(){const v=lget(),isE=LSEL[0]=='e',i=+LSEL.slice(1);$('#lpos').textContent='przesunięcie: '+v[0]+', '+v[1];
 const txt=isE&&EBOLD[i]>=0;$('#ltxt').style.display=txt?'flex':'none';
 if(txt){$('#lszv').textContent=v[2]?(v[2]>0?'+':'')+v[2]+' stopni':'domyślny';const bold=(EBOLD[i]==1)!=!!(v[3]&2);$('#lwt').textContent=bold?'pogrubiona':'zwykła'}
 $('#lvis').disabled=!isE;$('#lvis').checked=isE?!(v[3]&1):true}
function lmv(dx,dy){const s=+$('#lstep').value,v=lget();v[0]+=dx*s;v[1]+=dy*s;clampAll();lrender();lsend()}
function lsz(d){if(LSEL[0]!='e')return;const v=lget();v[2]=cl(v[2]+d,-4,4);linfo();lsend()}
function lwt(){if(LSEL[0]!='e')return;const v=lget();v[3]^=2;linfo();lsend()}
function lvis(on){if(LSEL[0]!='e')return;const v=lget();v[3]=on?(v[3]&~1):(v[3]|1);lrender();lsend()}
function lrst1(){const v=lget();v.fill(0);lrender();lsend()}
function lsend(save){clearTimeout(LTM);LTM=setTimeout(async()=>{try{const r=await fetch('/api/layout'+(save?'?save=1':''),{method:'POST',body:JSON.stringify(LOD)});if(!r.ok)throw 0;if(save)toast('Układ zapisany')}catch(e){toast('Błąd zapisu układu')}},save?0:250)}
function lsave(){lsend(true)}
function lreset(){if(!confirm('Przywrócić domyślny układ?'))return;const b={bgy:LOD.bgy,bgh:LOD.bgh};LOD=Object.assign(LDEF(),b);lrender();lsend()}
function lpfill(){$('#lpsel').innerHTML=Object.keys(LP).map(n=>`<option>${esc(n)}</option>`).join('')}
async function lpPost(){const r=await fetch('/api/layprofiles',{method:'POST',body:JSON.stringify(LP)});if(!r.ok)toast('Błąd zapisu profilu');return r.ok}
async function lpSave(){const n=$('#lpn').value.trim();if(!n){toast('Wpisz nazwę profilu');return}if(!LP[n]&&Object.keys(LP).length>=4){toast('Maksymalnie 4 profile układu');return}
 LP[n]={o:LOD.o.map(v=>v.slice()),e:LOD.e.map(v=>v.slice())};if(await lpPost()){lpfill();$('#lpsel').value=n;toast('Zapisano profil: '+n)}}
function lpLoad(){const n=$('#lpsel').value;if(!LP[n])return;LOD.o=LP[n].o.map(v=>v.slice());LOD.e=LP[n].e.map(v=>v.slice());clampAll();lrender();lsend();toast('Wczytano profil: '+n)}
async function lpDel(){const n=$('#lpsel').value;if(!LP[n]||!confirm('Usunąć profil '+n+'?'))return;delete LP[n];if(await lpPost())lpfill()}
function toast(m){const t=$('#toast');t.textContent=m;t.style.opacity=1;setTimeout(()=>t.style.opacity=0,2200)}
function tab(i){T=i;for(let k=0;k<6;k++){$('#s'+k).classList.toggle('hide',k!=i);$('#t'+k).classList.toggle('on',k==i)}if(i==4)status();if(i==3)scan(0);if(i==5)loadLo()}
async function load(){ST=await(await fetch('/api/stations')).json();SET=await(await fetch('/api/settings')).json();render();fill();now();tab(-1)}
async function now(){try{NOW=await(await fetch('/api/now')).json();$('#warn').classList.toggle('hide',NOW.fs!==false);$('#npn').textContent=NOW.station||'—';$('#npk').textContent=NOW.kbps?((NOW.codec||'')+' · '+NOW.kbps+' kb/s'):'';$('#npt').textContent=(NOW.artist&&NOW.title&&NOW.artist!=NOW.station)?NOW.artist+' – '+NOW.title:(NOW.title||'');
if(document.activeElement!=$('#vol'))$('#vol').value=NOW.vol;$('#mb').textContent=NOW.muted?'🔇 Wyciszone':'🔊 Wycisz';if(window.plMark)plMark();if(window.ppUp)ppUp();
if(!window.eqSet&&NOW.eq){NOW.eq.forEach((v,i)=>{$('#e'+i).value=v;$('#e'+i+'v').textContent=v+' dB'});window.eqSet=1}}catch(e){}setTimeout(now,2000)}
let ct;function ctl(b){clearTimeout(ct);ct=setTimeout(async()=>{await fetch('/api/ctl',{method:'POST',body:JSON.stringify(b)});if(!('vol'in b))setTimeout(now,700)},b.vol!==undefined?120:0)}
function eq(){const v=[0,1,2].map(i=>+$('#e'+i).value);v.forEach((x,i)=>$('#e'+i+'v').textContent=x+' dB');ctl({eq:v})}
function setEq(a,b,c){[a,b,c].forEach((x,i)=>$('#e'+i).value=x);eq()}
// ---- wyszukiwarka ----
const RB=['https://de1.api.radio-browser.info','https://nl1.api.radio-browser.info','https://at1.api.radio-browser.info'];
async function rb(p){for(const h of RB){try{const r=await fetch(h+p);if(r.ok)return await r.json()}catch(e){}}throw 0}
let SQ=0,RSHOWN=0,RSEEN=new Set(),RO=null;
function rowH(s,i){return `<div class=res><img loading=lazy src="${esc(s.favicon)}" referrerpolicy=no-referrer onerror="this.style.visibility='hidden'"><div><b>${esc(s.name.trim())}</b><small>${esc(s.countrycode)} · ${esc(s.codec)} ${s.bitrate||'?'} kbps · ${esc((s.tags||'').split(',').slice(0,3).join(', '))}</small></div><button class=pvb data-i=${i} onclick=prev(${i})>${i==PVI&&PVP?'⏸':'▶'}</button><button class=pri onclick=addRes(${i})>Dodaj</button></div>`}
function renderMore(){const l=$('#resl'),m=$('#resm');if(!l)return;const end=Math.min(R.length,RSHOWN+80);let h='';for(let i=RSHOWN;i<end;i++)h+=rowH(R[i],i);l.insertAdjacentHTML('beforeend',h);RSHOWN=end;pvUp();m.classList.toggle('hide',RSHOWN>=R.length);if(RO&&RSHOWN<R.length){RO.unobserve(m);RO.observe(m)}}
async function search(){const q=$('#q').value.trim(),cc=$('#cc').value,my=++SQ,box=$('#res');box.classList.remove('hide');
box.innerHTML='<div id=resc style="color:var(--m);font-size:12px;padding:2px 4px">Szukam…</div><div id=resl></div><div id=resm class=hide style="text-align:center;padding:8px"><button onclick=renderMore()>Pokaż więcej</button></div>';
if(RO)RO.disconnect();RO=window.IntersectionObserver?new IntersectionObserver(e=>{if(e[0]&&e[0].isIntersecting)renderMore()}):null;if(RO)RO.observe($('#resm'));
R=[];RSHOWN=0;RSEEN=new Set();let off=0,fail=false;const PG=500;
const cnt=(fin)=>{const c=$('#resc');if(c&&my==SQ)c.textContent='Znaleziono: '+R.length+(fin?'':' · ładuję dalej…')};
while(my==SQ&&off<200000){let p='/json/stations/search?hidebroken=true&order=clickcount&reverse=true&limit='+PG+'&offset='+off;if(q)p+='&name='+encodeURIComponent(q);if(cc)p+='&countrycode='+cc;
let r;try{r=await rb(p)}catch(e){fail=true;break}
if(my!=SQ)return;
r.forEach(x=>{if(x.is_hls||!x.url_resolved)return;const k=x.name.trim().toLowerCase()+x.url_resolved;if(RSEEN.has(k))return;RSEEN.add(k);R.push(x)});
if(RSHOWN==0)renderMore();else $('#resm').classList.toggle('hide',RSHOWN>=R.length);
cnt(false);if(r.length<PG)break;off+=PG}
if(my!=SQ)return;cnt(true);
if(fail&&!R.length)$('#resc').textContent='Nie udało się połączyć z bazą stacji (radio-browser.info). Sprawdź internet w telefonie/komputerze.';
else if(!R.length)$('#resc').textContent='Nic nie znaleziono. Spróbuj innej nazwy lub „Cały świat”.'}
let PVI=-1,PVP=false;
function pvUp(){document.querySelectorAll('.pvb').forEach(b=>b.textContent=(+b.dataset.i==PVI&&PVP)?'⏸':'▶')}
function prev(i){const a=$('#pv');if(PVI==i&&PVP){a.pause();a.removeAttribute('src');a.load();PVP=false;PVI=-1;pvUp();toast('Podgląd zatrzymany');return}
PVI=i;PVP=true;a.src=R[i].url_resolved;pvUp();a.play().catch(()=>{PVP=false;PVI=-1;pvUp();toast('Nie można odtworzyć w przeglądarce')});toast('Podgląd: '+R[i].name)}
async function addRes(i){const s=R[i];$('#pv').pause();PVP=false;PVI=-1;pvUp();const id=Math.max(0,...ST.map(x=>x.id))+1;ST.push({id,name:s.name.trim(),url:s.url_resolved,col:'Stacje'});
let ok=false;const host=(()=>{try{return new URL(s.homepage||s.url_resolved).hostname}catch(e){return''}})();
for(const u of [s.favicon,host&&'https://icons.duckduckgo.com/ip3/'+host+'.ico',host&&'https://www.google.com/s2/favicons?sz=128&domain='+host]){if(!u)continue;const bm=await fetchImg(u);if(bm){try{await upLogo(id,mkLogo(bm,.8));ST[ST.length-1].logo=true;ok=true;break}catch(e){}}}
const sv=await saveSt();render();toast(sv?'Dodano: '+s.name+(ok?' (z logo)':' – logo możesz dodać w „Moje stacje”'):'NIE zapisano stacji!')}
// ---- moje stacje ----
function cs(){return[...new Set(ST.map(s=>s.col))]}
function render(){const c=cs();$('#cols').innerHTML=c.map(x=>`<option value="${esc(x)}">`).join('');const f={value:''};
const b=$('#rows');b.innerHTML='';ST.forEach((s,i)=>{if(f.value&&s.col!=f.value)return;const r=document.createElement('div');r.className='row';r.dataset.i=i;
r.innerHTML=`<span class=dh title="Przeciągnij">⋮⋮</span>${s.logo?`<canvas class=rl width=84 height=84 data-id=${s.id}></canvas>`:'<span class=rl></span>'}<input value="${esc(s.name)}" oninput="ST[${i}].name=this.value"><input value="${esc(s.url)}" oninput="ST[${i}].url=this.value"><button onclick="logoModal(${i})">🖼 Logo${s.logo?' ✓':''}</button><button onclick="play(${s.id})">▶</button><button onclick="del(${i})">✕</button>`;b.appendChild(r)});b.querySelectorAll('canvas.rl').forEach(c=>thumb(c.dataset.id,c))}
function mv(i,d){const j=i+d;if(j<0||j>=ST.length)return;[ST[i],ST[j]]=[ST[j],ST[i]];render()}
function stExp(){const B={app:'DarkNeon V2 by Haczek',type:'stations',v:1,date:new Date().toISOString(),count:ST.length,stations:ST};const a=document.createElement('a');a.href=URL.createObjectURL(new Blob([JSON.stringify(B,null,1)],{type:'application/json'}));a.download='DarkNeon_stacje_'+new Date().toISOString().slice(0,10)+'.json';document.body.appendChild(a);a.click();a.remove();toast('Zapisano listę: '+ST.length+' stacji')}
async function stImp(inp){const f=inp.files[0];inp.value='';if(!f)return;let B;try{B=JSON.parse(await f.text())}catch(e){toast('To nie jest plik z listą stacji');return}
const L=Array.isArray(B)?B:(B&&B.stations);if(!Array.isArray(L)||!L.length||!L.every(x=>x&&x.name&&x.url)){toast('Plik nie zawiera listy stacji');return}
const rp=confirm('W pliku jest stacji: '+L.length+'.\n\nOK = ZASTĄP obecną listę (masz teraz '+ST.length+' stacji)\nAnuluj = DOPISZ je na końcu obecnej listy');
if(rp){ST=L.map(x=>Object.assign({},x))}else{let id=Math.max(0,...ST.map(x=>x.id))+1;L.forEach(x=>{const c=Object.assign({},x);c.id=id++;delete c.logo;ST.push(c)})}
render();if(typeof fill=='function')fill();const ok=await saveSt();toast(ok?'Wczytano listę stacji ('+ST.length+')':'Wczytano, ale zapis w radiu się nie udał')}
function add(){const n=$('#nn').value.trim(),u=$('#nu').value.trim();if(!n||!u)return;const id=Math.max(0,...ST.map(s=>s.id))+1;ST.push({id,name:n,url:u,col:'Stacje'});$('#nn').value=$('#nu').value='';render()}
function del(i){if(confirm('Usunąć stację?')){ST.splice(i,1);render()}}
async function logoBlob(file){const img=await createImageBitmap(file),S=84,c=document.createElement('canvas');c.width=c.height=S;const x=c.getContext('2d');x.fillStyle='#000';x.fillRect(0,0,S,S);const sc=Math.min(S/img.width,S/img.height)*0.8,w=img.width*sc,h=img.height*sc;x.save();x.beginPath();x.arc(S/2,S/2,S/2,0,7);x.clip();x.drawImage(img,(S-w)/2,(S-h)/2,w,h);x.restore();const d=x.getImageData(0,0,S,S).data,o=new Uint16Array(S*S);for(let i=0;i<S*S;i++){o[i]=((d[i*4]&0xF8)<<8)|((d[i*4+1]&0xFC)<<3)|(d[i*4+2]>>3)}return new Blob([o.buffer])}
async function upLogo(id,blob){const fd=new FormData();fd.append('f',blob,'logo.bin');const r=await fetch('/api/logo?id='+id,{method:'POST',body:fd});if(!r.ok)throw 0}
async function logo(i,f){if(!f)return;try{await upLogo(ST[i].id,await logoBlob(f));ST[i].logo=true;render();toast('Logo wgrane')}catch(e){toast('Błąd wysyłania logo')}}
async function saveSt(){let r;try{r=await fetch('/api/stations',{method:'POST',body:JSON.stringify(ST)})}catch(e){$('#msg').textContent='Brak połączenia z radiem';toast('Brak połączenia z radiem');return false}const t=r.ok?'':await r.text();$('#msg').textContent=r.ok?'Zapisano ✓':'Błąd zapisu: '+t;if(!r.ok)toast('Błąd zapisu: '+t);return r.ok}
function play(id){fetch('/api/play?id='+id,{method:'POST'});toast('Przełączam stację…');setTimeout(now,1500)}
// ---- ustawienia ----
function fill(){$('#city').value=SET.city;$('#wxl').value=SET.wxLabel||'';$('#autoloc').checked=!!SET.autoLoc;$('#wxm').checked=!!SET.wxManual;wxmt();$('#uc').checked=!!SET.useCoords;$('#lat').value=SET.lat!==undefined?SET.lat:'';$('#lon').value=SET.lon!==undefined?SET.lon:'';ucT();
['mT','mMin','mMax','mHum','mWind','mCloud','mCode'].forEach(k=>$('#'+k).value=SET[k]);$('#mDay').value=SET.mDay?1:0;$('#tz').value=SET.tz;$('#dst').checked=SET.dst!==false;$('#stlist').checked=SET.stList!==false;$('#flip').checked=!!SET.flip;$('#bright').value=SET.bright;loadCols();loadPf()}
let G=[];
async function geo(){const q=$('#gq').value.trim();if(!q)return;const b=$('#gres');b.textContent='Szukam…';
try{const r=await(await fetch('https://geocoding-api.open-meteo.com/v1/search?count=10&language=pl&format=json&name='+encodeURIComponent(q))).json();G=r.results||[];
b.innerHTML=G.length?G.map((p,i)=>`<div class=res><div><b>${esc(p.name)}</b><small>${esc([p.admin2,p.admin1,p.country].filter(Boolean).join(', '))} · ${p.latitude.toFixed(4)}, ${p.longitude.toFixed(4)}${p.population?' · '+p.population+' mieszk.':''}</small></div><button class=pri onclick=geoPick(${i})>Wybierz</button></div>`).join(''):'Nic nie znaleziono'}
catch(e){b.textContent='Błąd wyszukiwania (potrzebny internet w przeglądarce)'}}
function geoPick(i){const p=G[i];$('#city').value=p.name;$('#lat').value=p.latitude.toFixed(4);$('#lon').value=p.longitude.toFixed(4);$('#uc').checked=true;$('#autoloc').checked=false;ucT();$('#gres').innerHTML='<small>Wybrano: '+esc(p.name)+' ('+esc([p.admin2,p.admin1,p.country].filter(Boolean).join(', '))+') – kliknij „Zapisz ustawienia” na dole</small>'}
function ucT(){$('#ucb').classList.toggle('hide',!$('#uc').checked)}
function wxmt(){$('#wxman').classList.toggle('hide',!$('#wxm').checked)}
let CL=[],pend={},ctm;
const CGR=[['🖼 Ramki i panele',['frame','panel','fclock','fwx','fnow','fbl','fpill','fbr','sep']],['🕒 Zegar i data',['clock','date','daynum','month','year']],['📶 Wi-Fi i głośność',['wifi','dbm','vol','voltxt']],['⛅ Pogoda',['city','temp','desc','min','max','info','icon','drop','windi','rain']],['🎵 Teraz gra',['nowlbl','note','artist','title','buf','ptime','spec1','spec2','prog']],['⬇ Dolne pola',['live','kbps','bitrate','star','counter','station']],['📋 Lista stacji (ekran radia)',['lfr','ltxt','lnum','lsel','lselbg','lselfr','llive']],['💿 Winyl i inne',['ringa1','ringa2','ringb1','ringb2','disc','eq']]];
async function loadCols(){CL=await(await fetch('/api/colors')).json();const by={};CL.forEach(c=>by[c.k]=c);const used=new Set();
 const row=c=>`<div class=f style="padding:5px 0;border-bottom:1px solid var(--l);gap:10px"><span>${esc(c.n)}</span><span class=f style="gap:4px;flex-wrap:nowrap"><input type=color id="c_${c.k}" value="#${c.v}" oninput="colCh('${c.k}',this.value)"><input id="h_${c.k}" value="#${c.v}" maxlength=7 style="width:84px;padding:6px;font-family:monospace" oninput="hexIn('${c.k}',this.value)"><button class=sm title="Kopiuj kolor" onclick="cpy('c_${c.k}')">⧉</button><button class=sm title="Wklej skopiowany kolor" onclick="pst('${c.k}')">⤓</button></span></div>`;
 let h='';CGR.forEach(([t,ks],i)=>{const items=ks.filter(k=>by[k]).map(k=>{used.add(k);return by[k]});if(!items.length)return;
  h+=`<details class=card ${i==0?'open':''} style="margin:8px 0;padding:12px 16px"><summary>${t}</summary>${i==0?'<div class=f style="justify-content:space-between;padding:8px 0;border-bottom:2px solid var(--a)"><b>Wszystkie obramówki naraz</b><input type=color id=c_all value="#19b8ff" oninput="allFr(this.value)"></div>':''}<div class=cg>${items.map(row).join('')}</div></details>`});
 const rest=CL.filter(c=>!used.has(c.k));if(rest.length)h+=`<details class=card style="margin:8px 0;padding:12px 16px"><summary>Inne</summary><div class=cg>${rest.map(row).join('')}</div></details>`;
 $('#cols2').innerHTML=h}
function colCh(k,v){pend[k]=v.slice(1);clearTimeout(ctm);ctm=setTimeout(async()=>{const b=pend;pend={};const r=await fetch('/api/colors',{method:'POST',body:JSON.stringify(b)});toast(r.ok?'Kolory zapisane':'Błąd zapisu kolorów')},700)}
const FR=['fclock','fwx','fnow','fbl','fpill','fbr'];function allFr(v){FR.forEach(k=>{const e=$('#c_'+k);if(e)e.value=v;colCh(k,v)})}
let PF={};
function pfFill(){$('#pfsel').innerHTML=Object.keys(PF).map(n=>`<option>${esc(n)}</option>`).join('')||'<option value="">(brak profili)</option>'}
async function loadPf(){try{PF=await(await fetch('/api/profiles')).json()}catch(e){PF={}}pfFill()}
async function pfSave(){const n=$('#pfn').value.trim();if(!n){toast('Wpisz nazwę profilu');return}if(!PF[n]&&Object.keys(PF).length>=6){toast('Maksymalnie 6 profili');return}
const o={};CL.forEach(c=>{const e=$('#c_'+c.k);if(e)o[c.k]=e.value.slice(1)});PF[n]=o;const r=await fetch('/api/profiles',{method:'POST',body:JSON.stringify(PF)});toast(r.ok?'Zapisano profil: '+n:'Błąd zapisu profilu');pfFill();$('#pfsel').value=n;$('#pfn').value=''}
async function pfLoad(){const n=$('#pfsel').value;if(!PF[n])return;await fetch('/api/colors',{method:'POST',body:JSON.stringify(PF[n])});await loadCols();toast('Wczytano profil: '+n)}
async function pfDel(){const n=$('#pfsel').value;if(!PF[n]||!confirm('Usunąć profil '+n+'?'))return;delete PF[n];await fetch('/api/profiles',{method:'POST',body:JSON.stringify(PF)});pfFill();toast('Usunięto profil')}
async function bkSave(){try{const g=async u=>await(await fetch(u)).json();const ca=await g('/api/colors');const colors={};ca.forEach(c=>colors[c.k]=c.v);
const B={app:'DarkNeon V2 by Haczek',v:2,colors,layout:await g('/api/layout'),profiles:await g('/api/profiles'),layprofiles:await g('/api/layprofiles'),webui:await g('/api/webui'),scr:await g('/api/scr'),settings:{bright:SET.bright,stList:SET.stList!==false}};
const a=document.createElement('a');a.href=URL.createObjectURL(new Blob([JSON.stringify(B)],{type:'application/json'}));a.download='DarkNeon_wyglad_'+new Date().toISOString().slice(0,10)+'.json';document.body.appendChild(a);a.click();a.remove();toast('Wygląd zapisany do pliku')}catch(e){toast('Nie udało się zrobić kopii')}}
async function bkLoad(inp){const f=inp.files[0];inp.value='';if(!f)return;let B;try{B=JSON.parse(await f.text())}catch(e){toast('To nie jest plik kopii');return}
if(!B||B.app!=='DarkNeon V2 by Haczek'){toast('To nie jest plik kopii DarkNeon');return}
if(!confirm('Wczytać wygląd z pliku? Zastąpi obecne kolory, układ i profile (stacje i Wi-Fi zostają).'))return;
const P=(u,o)=>fetch(u,{method:'POST',body:JSON.stringify(o)});let ok=true;
try{if(B.colors)ok=(await P('/api/colors',B.colors)).ok&&ok;if(B.layout)ok=(await P('/api/layout?save=1',B.layout)).ok&&ok;if(B.profiles)ok=(await P('/api/profiles',B.profiles)).ok&&ok;if(B.layprofiles)ok=(await P('/api/layprofiles',B.layprofiles)).ok&&ok;if(B.webui)ok=(await P('/api/webui',B.webui)).ok&&ok;if(B.scr&&B.scr.el)ok=(await P('/api/scr',B.scr)).ok&&ok;
if(B.settings)ok=(await P('/api/settings',B.settings)).ok&&ok}catch(e){ok=false}
toast(ok?'Wygląd wczytany':'Część danych nie została zapisana');loadCols();loadLo();loadPf();if(B.webui)setTimeout(()=>location.reload(),900)}
async function colReset(){if(!confirm('Przywrócić wszystkie kolory do domyślnych?'))return;await fetch('/api/colors',{method:'POST',body:JSON.stringify({reset:true})});loadCols();toast('Przywrócono kolory')}
async function saveSet(){const n=id=>+$('#'+id).value;const b={city:$('#city').value.trim(),wxLabel:$('#wxl').value.trim(),autoLoc:$('#autoloc').checked,dst:$('#dst').checked,stList:$('#stlist').checked,useCoords:$('#uc').checked,lat:parseFloat($('#lat').value),lon:parseFloat($('#lon').value),wxManual:false,
mT:n('mT'),mMin:n('mMin'),mMax:n('mMax'),mHum:n('mHum'),mWind:n('mWind'),mCloud:n('mCloud'),mCode:n('mCode'),mDay:$('#mDay').value=='1',tz:$('#tz').value,bright:n('bright')};
if($('#ssid').value){b.ssid=$('#ssid').value;b.pass=$('#pass').value}
const r=await fetch('/api/settings',{method:'POST',body:JSON.stringify(b)});$('#msg2').textContent=r.ok?'Zapisano ✓':'Błąd: '+await r.text();if(r.ok){SET=await(await fetch('/api/settings')).json();fill()}}
async function scan(f){$('#nets').textContent='Szukam sieci…';try{const r=await(await fetch('/api/wifi/scan'+(f?'?fresh=1':''))).json();if(r.scanning){setTimeout(()=>scan(0),1500);return}
$('#nets').innerHTML='';r.nets.sort((a,b)=>b.rssi-a.rssi).forEach(n=>{const b=document.createElement('button');b.style.margin='3px';b.textContent=(n.open?'🔓 ':'🔒 ')+n.ssid+' ('+n.rssi+' dBm)';b.onclick=()=>{$('#ssid').value=n.ssid;$('#pass').focus()};$('#nets').appendChild(b)})}catch(e){$('#nets').textContent='Błąd skanowania'}}
async function act(u,m){toast(m);try{await fetch(u,{method:'POST'})}catch(e){}}
async function status(){if(T!=4)return;const s=await(await fetch('/api/status')).json();$('#st').innerHTML=Object.entries(s).map(([k,v])=>`<tr><td>${k}</td><td>${esc(v)}</td></tr>`).join('');try{$('#alog').textContent=await(await fetch('/api/log')).text()}catch(e){}setTimeout(status,3000)}
load();
// ======== v2 panel: kafelki, lista stacji bez odswiezania, okno logo ========
const TILES=[['📻','Radio',()=>'Odtwarzacz · lista · szukaj',-1,''],['⭐','Moje stacje',()=>ST.length+' stacji',1,''],['🌤️','Pogoda',()=>(SET.city||'—')+(NOW.temp!==undefined?' · '+NOW.temp+'°C':''),3,'w'],['🎨','Wygląd',()=>'Kolory · motywy',3,'a'],['📶','Wi-Fi',()=>'Sieć radia',3,'n'],['🧩','Układ',()=>'Ekran radia',5,''],['⚙️','System',()=>'Kopia · restart',4,'']];
function tiles(){$('#tiles').innerHTML=TILES.map((t,k)=>`<button class=tile onclick="tab(${t[3]},'${t[4]}')"><i>${t[0]}</i><b>${t[1].toUpperCase()}</b><small>${esc(t[2]())}</small></button>`).join('')}
function tab(i,g){T=i;['sh','s0','s1','s2','s3','s4','s5','s6'].forEach(id=>$('#'+id).classList.add('hide'));
 $('#'+(i<0?'sh':'s'+i)).classList.remove('hide');
 if(i==3){document.querySelectorAll('#s3>[data-g]').forEach(e=>e.classList.toggle('hide',e.dataset.g!=g&&e.dataset.g!='all'))}
 const nv=$('#nav');nv.classList.toggle('hide',i<0);
 if(i>=0){const tl=(i==3?TILES.find(t=>t[3]==3&&t[4]==g):TILES.find(t=>t[3]==i));nv.innerHTML='<button onclick="tab(-1)">← Menu</button><b>'+(tl?tl[1].toUpperCase():'')+'</b>'}
 if(i<0)tiles();if(i==4)status();if(i==3&&g=='n')scan(0);if(i==3&&g=='w')mapInit();if(i==5)loadLo();subBar(i,g);window.scrollTo(0,0)}
// --- lista stacji: budowana raz; potem tylko zmiana zaznaczenia i przewiniecie ---
const LC={};let plCur=null,plObs=null;
function thumb(id,cv){const draw=b=>{const u=new Uint16Array(b);if(u.length!=7056)return;const x=cv.getContext('2d'),im=x.createImageData(84,84);for(let k=0;k<7056;k++){const v=u[k];im.data[k*4]=(v>>11)<<3;im.data[k*4+1]=((v>>5)&63)<<2;im.data[k*4+2]=(v&31)<<3;im.data[k*4+3]=255}x.putImageData(im,0,0)};
 if(LC[id]){draw(LC[id]);return}fetch('/api/logo?id='+id).then(r=>r.ok?r.arrayBuffer():null).then(b=>{if(b){LC[id]=b;draw(b)}}).catch(()=>{})}
function plBuild(){const f={value:''};
 if(plObs)plObs.disconnect();plObs=new IntersectionObserver(es=>es.forEach(e=>{if(e.isIntersecting){plObs.unobserve(e.target);thumb(e.target.dataset.id,e.target)}}),{root:$('#plbox')});
 let n=0;$('#pl').innerHTML=ST.map(s=>{if(f.value&&s.col!=f.value)return'';n++;return `<div class=pr data-id=${s.id} onclick="plPlay(${s.id})"><span class=n>${n}.</span>${s.logo?`<canvas width=84 height=84 data-id=${s.id}></canvas>`:`<span class=ph>${esc((s.name||'?')[0])}</span>`}<span class=nm>${esc(s.name)}</span><span class=lv>LIVE</span></div>`}).join('');
 document.querySelectorAll('#pl canvas').forEach(e=>plObs.observe(e));plCur=null;plMark(true)}
function plMark(force){const id=NOW&&NOW.id;if(id===undefined||id===null)return;if(id===plCur&&force!==true)return;const first=plCur===null;plCur=id;
 document.querySelectorAll('#pl .pr.cur').forEach(e=>e.classList.remove('cur'));
 const r=document.querySelector('#pl .pr[data-id="'+id+'"]');if(!r)return;r.classList.add('cur');
 const b=$('#plbox'),t0=r.offsetTop,h0=r.offsetHeight;if(first||t0<b.scrollTop||t0+h0>b.scrollTop+b.clientHeight)b.scrollTo({top:t0-b.clientHeight/2+h0/2,behavior:first?'auto':'smooth'})}
function plPlay(id){document.querySelectorAll('#pl .pr.cur').forEach(e=>e.classList.remove('cur'));const r=document.querySelector('#pl .pr[data-id="'+id+'"]');if(r)r.classList.add('cur');plCur=id;NOW.id=id;play(id)}
{const _r=render;render=function(){_r();plBuild()}}
// --- okno logo ---
let LM=null;
function mkLogo(img,sc){const S=84,c=document.createElement('canvas');c.width=c.height=S;const x=c.getContext('2d');x.fillStyle='#000';x.fillRect(0,0,S,S);const k=Math.min(S/img.width,S/img.height)*sc,w=img.width*k,h=img.height*k;x.save();x.beginPath();x.arc(S/2,S/2,S/2,0,7);x.clip();x.drawImage(img,(S-w)/2,(S-h)/2,w,h);x.restore();const d=x.getImageData(0,0,S,S).data,o=new Uint16Array(S*S);for(let i=0;i<S*S;i++){o[i]=((d[i*4]&0xF8)<<8)|((d[i*4+1]&0xFC)<<3)|(d[i*4+2]>>3)}return new Blob([o.buffer])}
async function logoBlob(file){return mkLogo(await createImageBitmap(file),0.8)}
function logoModal(i){const s=ST[i];LM={i,img:null,sc:.8};$('#lmt').textContent=s.name;$('#lmq').value=s.name;$('#lmurl').value='';$('#lmres').innerHTML='';$('#lms').value=80;$('#lmsv').textContent='80%';$('#lmf').value='';
 const cc=$('#lmcur'),x=cc.getContext('2d');x.fillStyle='#000';x.fillRect(0,0,84,84);delete LC[s.id];if(s.logo)thumb(s.id,cc);
 lmTab(0);$('#lm').classList.remove('hide');lmDraw()}
function lmClose(){$('#lm').classList.add('hide');LM=null}
function lmTab(k){for(let j=0;j<3;j++){$('#lmp'+j).classList.toggle('hide',j!=k);$('#lmb'+j).classList.toggle('on',j==k)}}
function lmDraw(){const c=$('#lmc'),x=c.getContext('2d'),S=168;x.clearRect(0,0,S,S);x.fillStyle='#000';x.fillRect(0,0,S,S);
 if(!LM||!LM.img){x.fillStyle='#93a1bd';x.font='13px system-ui';x.textAlign='center';x.fillText('wybierz obraz',S/2,S/2+4);return}
 const m=LM.img,k=Math.min(S/m.width,S/m.height)*LM.sc,w=m.width*k,h=m.height*k;x.save();x.beginPath();x.arc(S/2,S/2,S/2,0,7);x.clip();x.drawImage(m,(S-w)/2,(S-h)/2,w,h);x.restore()}
async function lmFile(f){if(!f)return;try{LM.img=await createImageBitmap(f);lmDraw()}catch(e){toast('Nie można odczytać obrazu')}}
async function lmLoad(u){const tries=[u,'https://images.weserv.nl/?output=png&url='+encodeURIComponent(u.replace(/^https?:\/\//,''))];
 for(const t of tries){try{const r=await fetch(t,{signal:AbortSignal.timeout(7000)});if(!r.ok)continue;LM.img=await createImageBitmap(await r.blob());lmDraw();return true}catch(e){}}
 toast('Nie udało się pobrać obrazu');return false}
async function lmUrl(){const u=$('#lmurl').value.trim();if(!/^https?:\/\//i.test(u)){toast('Podaj adres zaczynający się od http');return}toast('Pobieram…');if(await lmLoad(u))toast('Pobrano')}
async function lmSearch(){const q=$('#lmq').value.trim();if(!q)return;const b=$('#lmres');b.textContent='Szukam…';
 try{const r=await rb('/json/stations/search?hidebroken=true&order=clickcount&reverse=true&limit=60&name='+encodeURIComponent(q));const seen=new Set(),L=r.filter(s=>s.favicon&&!seen.has(s.favicon)&&seen.add(s.favicon)).slice(0,24);
  b.innerHTML=L.length?L.map(s=>`<img src="${esc(s.favicon)}" title="${esc(s.name)}" referrerpolicy=no-referrer onerror="this.remove()" onclick="lmLoad(this.src)">`).join(''):'Brak logo w bazie – spróbuj innej nazwy lub wgraj plik'}
 catch(e){b.textContent='Brak połączenia z bazą (potrzebny internet w przeglądarce)'}}
async function lmApply(){if(!LM||!LM.img){toast('Najpierw wybierz obraz');return}const s=ST[LM.i];try{await upLogo(s.id,mkLogo(LM.img,LM.sc));s.logo=true;delete LC[s.id];lmClose();render();toast('Logo wgrane')}catch(e){toast('Błąd wysyłania logo')}}
// ---- podmenu w kafelkach ----
const SUBN={br:['💡','Jasność i lista'],col:['🎚','Kolory radia'],th:['🌃','Motyw strony'],lc:['📋','Wygląd listy'],rt:['🎛','Gotowe motywy'],ac:['🔁','Pogoda i restart'],bk:['💾','Wygląd i kopia'],up:['⬆','Aktualizacja'],st:['📊','Status'],lg:['📜','Komunikaty'],lv:['📺','Podgląd na żywo']};
let CURG='';
function subBar(i,g){CURG=g;let b=$('#subt');if(!b){b=document.createElement('div');b.id='subt';b.className='tiles';b.style.margin='6px 0 12px'}
 const sec=i<0?null:$('#s'+i);if(!sec){b.remove();return}
 const cs=[...sec.querySelectorAll(':scope>[data-sub]')].filter(e=>i!=3||e.dataset.g==g);
 if(cs.length<2){b.remove();cs.forEach(e=>e.classList.remove('hide'));return}
 sec.insertBefore(b,sec.firstChild);
 b.innerHTML=cs.map(e=>{const n=SUBN[e.dataset.sub]||['•',e.dataset.sub];return `<button class=tile style="min-height:0;padding:10px" data-s=${e.dataset.sub} onclick="subPick('${e.dataset.sub}')"><i>${n[0]}</i><b>${n[1].toUpperCase()}</b></button>`}).join('');
 subPick(cs[0].dataset.sub)}
function subPick(k){const b=$('#subt');if(!b)return;b.parentNode.querySelectorAll(':scope>[data-sub]').forEach(e=>{if(T==3&&e.dataset.g!=CURG)return;e.classList.toggle('hide',e.dataset.sub!=k)});b.querySelectorAll('button').forEach(x=>x.classList.toggle('on',x.dataset.s==k))}
// ---- motywy strony ----
const THM=[['neon','🌃','Dark Neon','domyślny'],['syn','🌆','Synthwave','róż i fiolet'],['ember','🔥','Ogień','czerwień i bursztyn'],['matrix','🟢','Matrix','zieleń'],['violet','🔮','Fiolet','fiolet i róż'],['ice','🧊','Lód','błękit i biel'],['gold','🏆','Złoto','złoto i pomarańcz'],['mono','⬜','Mono','szarości'],['ocean','🌊','Ocean','turkus'],['rose','🌸','Róż','róż']];
function themeSet(k){document.documentElement.dataset.th=k;try{localStorage.setItem('dnt',k)}catch(e){}thDraw()}
function thDraw(){const c=document.documentElement.dataset.th||'neon';if($('#thtiles'))$('#thtiles').innerHTML=THM.map(t=>`<button class="tile${t[0]==c?' on':''}" onclick="themeSet('${t[0]}')"><i>${t[1]}</i><b>${t[2].toUpperCase()}</b><small>${t[3]}</small></button>`).join('')}
// ---- kolory: kopiuj / wklej / kod ----
let CB='';
function cpy(id){CB=$('#'+id).value;try{navigator.clipboard.writeText(CB)}catch(e){}toast('Skopiowano '+CB)}
function hexOk(v){return /^#?[0-9a-f]{6}$/i.test(v)}
function hx(v){return(v[0]=='#'?v:'#'+v).toLowerCase()}
function hexIn(k,v){if(!hexOk(v))return;v=hx(v);$('#c_'+k).value=v;colCh(k,v)}
function pst(k){if(!CB){toast('Najpierw skopiuj kolor (⧉)');return}$('#c_'+k).value=CB;colCh(k,CB)}
function colCh(k,v){pend[k]=v.slice(1);const h=$('#h_'+k);if(h)h.value=v;
 if(localStorage.getItem('dnu')=='1'&&(k=='kbps'||k=='bitrate')){const o=k=='kbps'?'bitrate':'kbps';pend[o]=v.slice(1);const e=$('#c_'+o);if(e)e.value=v;const hh=$('#h_'+o);if(hh)hh.value=v}
 clearTimeout(ctm);ctm=setTimeout(async()=>{const b=pend;pend={};const r=await fetch('/api/colors',{method:'POST',body:JSON.stringify(b)});toast(r.ok?'Kolory zapisane':'Błąd zapisu kolorów')},700)}
// ---- gotowe motywy radia ----
const PCN={frame:'19b8ff',fclock:'19b8ff',fwx:'19b8ff',fnow:'19b8ff',fbl:'ff9f1a',fpill:'ff9f1a',fbr:'ff9f1a',sep:'19b8ff',panel:'0a1330',clock:'eaf6ff',date:'ff9f1a',city:'19b8ff',temp:'ffffff',nowlbl:'ff9f1a',artist:'ffffff',title:'19b8ff',station:'ff9f1a',kbps:'19b8ff',bitrate:'ff9f1a',wifi:'19b8ff',dbm:'ff9f1a',vol:'ff9f1a',voltxt:'ffffff',spec1:'19b8ff',spec2:'ff9f1a',buf:'19b8ff',prog:'ff9f1a',live:'ff9f1a'};
async function rpreset(n){if(!confirm(n?'Ustawić motyw Dark Neon PC / telefon? (Twoje kolory zastąpi motyw – zapisz je wcześniej w profilu)':'Wrócić do Twojego domyślnego motywu radia?'))return;
 await fetch('/api/colors',{method:'POST',body:JSON.stringify({reset:true})});
 if(n){const o={};CL.forEach(c=>{if(PCN[c.k])o[c.k]=PCN[c.k]});await fetch('/api/colors',{method:'POST',body:JSON.stringify(o)})}
 await loadCols();toast(n?'Motyw: Dark Neon PC':'Motyw: aktualny')}

const DNM={"frame":"1a7dff","panel":"000000","fclock":"244ef5","fwx":"244ef5","fnow":"244ef5","fbl":"ff8800","fpill":"244ef5","fbr":"ff8800","sep":"19b8ff","wifi":"19b8ff","dbm":"ff8800","vol":"19b8ff","voltxt":"ff8800","clock":"eaf6ff","date":"ff8800","daynum":"eaf6ff","month":"ff8800","year":"ffffff","city":"ff8800","temp":"fff700","desc":"fff700","min":"2495ff","max":"ff3333","info":"f2f2f2","icon":"ff1a1a","drop":"0055ff","windi":"00ff2a","nowlbl":"ff8800","note":"ffea00","artist":"ffffff","title":"19b8ff","buf":"ff8800","ptime":"ff8800","spec1":"981aff","spec2":"ff8800","prog":"ff8800","live":"5fa58a","kbps":"ff8800","star":"fbff00","counter":"ff8800","station":"ff8800","ringa1":"0008ff","ringa2":"36fa00","ringb1":"ff8800","ringb2":"c800ff","disc":"202931","eq":"ff8800","rain":"4da6ff","bitrate":"ff8800","lfr":"9968f3","ltxt":"ffffff","lnum":"ffffff","lsel":"ff8800","lselbg":"073749","lselfr":"ff8800","llive":"fbff00"};
async function dnMain(){if(!confirm('Ustawić główny motyw Dark Neon? (Twoje kolory zastąpi motyw – zapisz je wcześniej w profilu)'))return;await fetch('/api/colors',{method:'POST',body:JSON.stringify({reset:true})});await fetch('/api/colors',{method:'POST',body:JSON.stringify(DNM)});await loadCols();toast('Motyw: Dark Neon (główny)')}
const RTH=[['ember', '🔥 Ogień', 'ff4d4d', 'ffb000', '1a0808'], ['matrix', '🟢 Matrix', '00ff6a', 'b6ff00', '04140a'], ['violet', '🔮 Fiolet', 'b36bff', 'ff4fd8', '140a2a'], ['ice', '🧊 Lód', '7fe8ff', 'ffffff', '08202a'], ['gold', '🏆 Złoto', 'ffc400', 'ff7a00', '1a1406'], ['mono', '⬜ Mono', 'e6edf7', '93a1bd', '10131a'], ['ocean', '🌊 Ocean', '00c2ff', '00ffb3', '05202e'], ['rose', '🌸 Róż', 'ff6fa5', 'ffd1e3', '240d1b']];
function rthMk(a,o,pn){return {frame:a,fclock:a,fwx:a,fnow:a,fbl:o,fpill:o,fbr:o,sep:a,panel:pn,clock:'eaf6ff',date:o,city:a,temp:'ffffff',nowlbl:o,artist:'ffffff',title:a,station:o,kbps:a,bitrate:o,wifi:a,dbm:o,vol:o,voltxt:'ffffff',spec1:a,spec2:o,buf:a,prog:o,live:o}}
function rthHid(){try{return JSON.parse(localStorage.getItem('dnrh')||'[]')}catch(e){return[]}}
function rthDraw(){const e=$('#rtl');if(!e)return;const h=rthHid();e.innerHTML=RTH.filter(t=>!h.includes(t[0])).map(t=>`<span class=rtc><button class=pri onclick="rthApply('${t[0]}')">${t[1]}</button><button class=sm onclick="rthHide('${t[0]}')" title="Usuń z listy">✕</button></span>`).join('')+(h.length?'<button onclick=rthRestore()>↺ Przywróć usunięte ('+h.length+')</button>':'')}
function rthHide(k){const h=rthHid();h.push(k);localStorage.setItem('dnrh',JSON.stringify(h));rthDraw()}
function rthRestore(){localStorage.removeItem('dnrh');rthDraw()}
async function rthApply(k){const t=RTH.find(x=>x[0]==k);if(!t||!confirm('Ustawić motyw „'+t[1]+'”? (Twoje kolory zastąpi motyw – zapisz je wcześniej w profilu)'))return;const m=rthMk(t[2],t[3],t[4]),o={};
await fetch('/api/colors',{method:'POST',body:JSON.stringify({reset:true})});CL.forEach(c=>{if(m[c.k])o[c.k]=m[c.k]});await fetch('/api/colors',{method:'POST',body:JSON.stringify(o)});await loadCols();toast('Motyw: '+t[1])}
// ---- wyglad listy stacji (tylko ta przegladarka) ----
const LCV=[['lb1','Ramka stacji – lewa połowa','#19b8ff'],['lb2','Ramka stacji – prawa połowa','#ff9f1a'],['lrb','Tło stacji','#050c1e'],['lt','Napisy stacji','#93a1bd'],['ln','Numery','#93a1bd'],['lc','Napis grającej stacji','#ffffff'],['lcb','Tło grającej stacji','#0f3550'],['lcbd','Poświata grającej','#19b8ff'],['llv','LIVE i strzałka','#ff9f1a'],['lbg','Tło listy','#030816'],['lfr','Ramka listy','#a8690f']];
let LCS={};
function lcApply(){LCV.forEach(([k,n,d])=>document.documentElement.style.setProperty('--'+k,LCS[k]||d))}
function lcDraw(){$('#lcs').innerHTML=LCV.map(([k,n,d])=>{const v=LCS[k]||d;return `<div class=f style="padding:5px 0;border-bottom:1px solid var(--l);gap:10px"><span style="width:150px">${n}</span><span class=f style="gap:4px;flex-wrap:nowrap"><input type=color id=l_${k} value="${v}" oninput="lcSet('${k}',this.value)"><input id=lh_${k} value="${v}" maxlength=7 style="width:84px;padding:6px;font-family:monospace" oninput="if(hexOk(this.value))lcSet('${k}',hx(this.value),1)"><button class=sm onclick="cpy('l_${k}')">⧉</button><button class=sm onclick="lcPst('${k}')">⤓</button></span></div>`}).join('')}
function lcSet(k,v,fromHex){LCS[k]=v;try{localStorage.setItem('dnl',JSON.stringify(LCS))}catch(e){}lcApply();if(fromHex)$('#l_'+k).value=v;else $('#lh_'+k).value=v}
function lcPst(k){if(!CB){toast('Najpierw skopiuj kolor (⧉)');return}$('#l_'+k).value=CB;lcSet(k,CB)}
function lcReset(){LCS={};try{localStorage.removeItem('dnl')}catch(e){}lcApply();lcDraw()}
try{LCS=JSON.parse(localStorage.getItem('dnl')||'{}');{let t=localStorage.getItem('dnt')||'neon';if(t=='pc'||t=='inv')t='neon';document.documentElement.dataset.th=t}}catch(e){}
lcApply();lcDraw();thDraw();rthDraw();try{localStorage.removeItem('dnu')}catch(e){}
// ---- ustawienia strony zapisywane w radiu (te same na telefonie i komputerze) ----
async function fetchImg(u){for(const t of [u,'https://images.weserv.nl/?output=png&url='+encodeURIComponent(u.replace(/^https?:\/\//,''))]){try{const r=await fetch(t,{signal:AbortSignal.timeout(4000)});if(!r.ok)continue;return await createImageBitmap(await r.blob())}catch(e){}}return null}
function ppUp(){const m=!!NOW.muted;$('#pp').textContent=NOW.paused?'▶ Graj':'⏸ Pauza';$('#mb').textContent=m?'🔇 Wyciszone':'🔊 Wycisz';$('#pn').textContent=NOW.station||'—';$('#pt').textContent=(NOW.artist&&NOW.title&&NOW.artist!=NOW.station)?NOW.artist+' – '+NOW.title:(NOW.title||'');$('#vv').textContent=NOW.vol+'%'}
function ppToggle(){ctl({pause:!NOW.paused})}
async function wLoad(){try{const r=await fetch('/api/webui');if(!r.ok)return;const d=await r.json();if(!d||!Object.keys(d).length)return;LCS=d.lcs||{};let th=d.th||'neon';if(th=='inv'||th=='pc')th='neon';document.documentElement.dataset.th=th;try{localStorage.removeItem('dnu')}catch(e){}lcApply();lcDraw();thDraw()}catch(e){}}
let wtm;function wSave(){clearTimeout(wtm);wtm=setTimeout(()=>fetch('/api/webui',{method:'POST',body:JSON.stringify({th:document.documentElement.dataset.th||'neon',lcs:LCS,unify:localStorage.getItem('dnu')=='1'})}).catch(()=>{}),500)}
function themeSet(k){document.documentElement.dataset.th=k;thDraw();wSave()}
function lcSet(k,v,fromHex){LCS[k]=v;lcApply();if(fromHex)$('#l_'+k).value=v;else $('#lh_'+k).value=v;wSave()}
function lcReset(){LCS={};lcApply();lcDraw();wSave()}
wLoad();
// ======== v5: stale kafelki, 3 kolumny, naglowek, Wi-Fi, logo z przesuwaniem ========
let ACT='-1';
function tiles(){const el=$('#tiles');el.innerHTML=TILES.map((t,k)=>`<button class="tile${ACT==t[3]+'|'+t[4]?' on':''}" onclick="tab(${t[3]},'${t[4]}')"><i>${t[0]}</i><div><b>${t[1].toUpperCase()}</b><small>${esc(t[2]())}</small></div></button>`).join('')}
function tab(i,g){g=g||'';T=i;ACT=i+'|'+g;['sh','s0','s1','s2','s3','s4','s5','s6'].forEach(id=>$('#'+id).classList.add('hide'));
 $('#'+(i<0?'sh':'s'+i)).classList.remove('hide');
 if(i==3){document.querySelectorAll('#s3>[data-g]').forEach(e=>e.classList.toggle('hide',e.dataset.g!=g&&e.dataset.g!='all'))}
 if(i==4)status();if(i==3&&g=='n')scan(0);if(i==3&&g=='w')mapInit();if(i==5)loadLo();if(i==6)cuOpen();subBar(i,g);tiles();const m=$('main');if(m)m.scrollTop=0}
// naglowek
function hclk(){const d=new Date();$('#hclk').textContent=d.toLocaleTimeString('pl-PL',{hour:'2-digit',minute:'2-digit'});$('#hdt').textContent=d.toLocaleDateString('pl-PL',{weekday:'long',day:'numeric',month:'long'});$('#hip').textContent='IP: '+location.hostname}
setInterval(hclk,1000);hclk();
function ppUp(){const m=!!NOW.muted;$('#pp').textContent=NOW.paused?'▶ Graj':'⏸ Pauza';$('#mb').textContent=m?'🔇 Wyciszone':'🔊 Wycisz';$('#pn').textContent=NOW.station||'—';$('#pt').textContent=(NOW.artist&&NOW.title&&NOW.artist!=NOW.station)?NOW.artist+' – '+NOW.title:(NOW.title||'');$('#vv').textContent=NOW.vol+'%';
 $('#hwx').textContent=NOW.temp!==undefined?((NOW.city||'')+' · '+NOW.temp+'°C'):''}
function lcDraw(){}
// Wi-Fi
function sigSvg(r){const l=r>=-55?4:r>=-65?3:r>=-75?2:r>=-85?1:0;let h='<svg width=22 height=18 viewBox="0 0 22 18">';for(let k=0;k<4;k++)h+=`<rect x=${k*6} y=${14-k*4} width=4 height=${4+k*4} rx=1 fill="${k<l?(l>2?'#19e6a0':l>1?'#ffcc33':'#ff6b3d'):'rgba(150,170,210,.3)'}"/>`;return h+'</svg>'}
async function scan(f){const b=$('#nets');b.className='nets';b.textContent='Szukam sieci…';try{const r=await(await fetch('/api/wifi/scan'+(f?'?fresh=1':''))).json();if(r.scanning){setTimeout(()=>scan(0),1500);return}
 b.innerHTML='';r.nets.sort((a,c)=>c.rssi-a.rssi).forEach(n=>{const d=document.createElement('div');d.className='net';d.innerHTML=`${sigSvg(n.rssi)}<span class=nn2>${esc(n.ssid)}</span><span class=nl>${n.open?'🔓':'🔒'}</span><small>${n.rssi} dBm</small>`;d.onclick=()=>{$('#ssid').value=n.ssid;$('#pass').focus();document.querySelectorAll('.net').forEach(x=>x.classList.remove('sel'));d.classList.add('sel')};b.appendChild(d)})}catch(e){b.textContent='Błąd skanowania'}}
// logo: przesuwanie, tlo
function mkLogo(img,sc,ox,oy,bg){ox=ox||0;oy=oy||0;const S=84,c=document.createElement('canvas');c.width=c.height=S;const x=c.getContext('2d');x.fillStyle=bg||'#000';x.fillRect(0,0,S,S);const k=Math.min(S/img.width,S/img.height)*sc,w=img.width*k,h=img.height*k;x.save();x.beginPath();x.arc(S/2,S/2,S/2,0,7);x.clip();x.drawImage(img,(S-w)/2+ox,(S-h)/2+oy,w,h);x.restore();const d=x.getImageData(0,0,S,S).data,o=new Uint16Array(S*S);for(let i=0;i<S*S;i++){o[i]=((d[i*4]&0xF8)<<8)|((d[i*4+1]&0xFC)<<3)|(d[i*4+2]>>3)}return new Blob([o.buffer])}
function logoModal(i){const s=ST[i];LM={i,img:null,sc:.8,ox:0,oy:0,bg:'#000000'};$('#lmt').textContent=s.name;$('#lmq').value=s.name;$('#lmurl').value='';$('#lmres').innerHTML='';$('#lms').value=80;$('#lmsv').textContent='80%';$('#lmf').value='';$('#lmbg').value='#000000';
 const cc=$('#lmcur'),x=cc.getContext('2d');x.fillStyle='#000';x.fillRect(0,0,84,84);delete LC[s.id];if(s.logo)thumb(s.id,cc);
 lmTab(0);$('#lm').classList.remove('hide');lmDraw()}
function lmDraw(){const c=$('#lmc'),x=c.getContext('2d'),S=168;x.clearRect(0,0,S,S);x.fillStyle=LM?LM.bg:'#000';x.fillRect(0,0,S,S);
 if(!LM||!LM.img){x.fillStyle='#93a1bd';x.font='13px system-ui';x.textAlign='center';x.fillText('wybierz obraz',S/2,S/2+4);return}
 const m=LM.img,k=Math.min(S/m.width,S/m.height)*LM.sc,w=m.width*k,h=m.height*k;x.save();x.beginPath();x.arc(S/2,S/2,S/2,0,7);x.clip();x.drawImage(m,(S-w)/2+LM.ox*2,(S-h)/2+LM.oy*2,w,h);x.restore()}
async function lmApply(){if(!LM||!LM.img){toast('Najpierw wybierz obraz');return}const s=ST[LM.i];try{await upLogo(s.id,mkLogo(LM.img,LM.sc,LM.ox,LM.oy,LM.bg));s.logo=true;delete LC[s.id];lmClose();render();toast('Logo wgrane')}catch(e){toast('Błąd wysyłania logo')}}
(()=>{const c=$('#lmc');let d=null;c.onpointerdown=e=>{if(!LM||!LM.img)return;d={x:e.clientX,y:e.clientY,ox:LM.ox,oy:LM.oy};c.setPointerCapture(e.pointerId)};c.onpointermove=e=>{if(!d)return;const k=84/c.getBoundingClientRect().width;LM.ox=d.ox+(e.clientX-d.x)*k;LM.oy=d.oy+(e.clientY-d.y)*k;lmDraw()};c.onpointerup=()=>{d=null}})();
// ======== v6 ========
const WCI=c=>c==0?'☀️':c<=1?'🌤️':c==2?'⛅':c==3?'☁️':(c==45||c==48)?'🌫️':c<=57?'🌦️':c<=67?'🌧️':c<=77?'❄️':c<=82?'🌧️':'⛈️';
function wxRef(){fetch('/api/wxrefresh',{method:'POST'}).catch(()=>{});toast('Odświeżam pogodę…');setTimeout(now,3500)}
let pdId=null;
function ppUp(){const m=!!NOW.muted;$('#pp').textContent=NOW.paused?'▶ Graj':'⏸ Pauza';$('#mb').textContent=m?'🔇 Wyciszone':'🔊 Wycisz';$('#pn').textContent=NOW.station||'—';$('#pt').textContent=(NOW.artist&&NOW.title&&NOW.artist!=NOW.station)?NOW.artist+' – '+NOW.title:(NOW.title||'');$('#vv').textContent=NOW.vol+'%';
 $('#hwx').textContent=NOW.temp!==undefined?((NOW.city||'')+' · '+NOW.temp+'°C'):'';
 $('#vinyl').classList.toggle('spin',!m);
 if(NOW.id!==pdId){pdId=NOW.id;const c=$('#pdl'),x=c.getContext('2d');x.fillStyle='#000';x.fillRect(0,0,84,84);const s=ST.find(z=>z.id===NOW.id);if(s&&s.logo)thumb(s.id,c)}
 $('#wxt').innerHTML=NOW.temp!==undefined?`<div class=wr1><span class=wi>${WCI(NOW.wcode||0)}</span><b class="wc neon">${esc(NOW.city||'')}</b><span class=wtp>${NOW.temp}°C</span></div><div class=wr2>min ${NOW.tmin}° · maks ${NOW.tmax}° · wilg. ${NOW.hum}% · wiatr ${NOW.wind} km/h</div>`:'brak danych o pogodzie'}
// equalizer ozdobny
{const NB=32;$('#eqv').innerHTML='<i></i>'.repeat(NB);const bs=[...document.querySelectorAll('#eqv i')],eh=Array(NB).fill(.05),et=Array(NB).fill(.05);
 setInterval(()=>{const on=!NOW.muted&&NOW.playing!==false&&!document.hidden;bs.forEach((b,k)=>{if(on){if(Math.random()<.2)et[k]=.1+Math.random()*(.95-Math.abs(k-NB/2)/NB*.6)}else et[k]=.04;eh[k]+=(et[k]-eh[k])*.3;b.style.transform='scaleY('+eh[k].toFixed(3)+')'})},60)}
// menu motywow
function thMenu(){const m=$('#thm');m.classList.toggle('hide');if(!m.classList.contains('hide'))thM()}
function thM(){const c=document.documentElement.dataset.th||'neon';$('#thm').innerHTML=THM.map(t=>`<button class="${t[0]==c?'on':''}" onclick="themeSet('${t[0]}');$('#thm').classList.add('hide')"><span style="font-size:20px">${t[1]}</span><span><b>${t[2]}</b><br><small style="color:var(--m)">${t[3]}</small></span></button>`).join('')}
document.addEventListener('click',e=>{if(!e.target.closest('.hr2'))$('#thm').classList.add('hide')});
// status w 2 kolumnach
async function status(){if(T!=4)return;try{const s=await(await fetch('/api/status')).json(),en=Object.entries(s),h=Math.ceil(en.length/2),t=a=>'<table>'+a.map(([k,v])=>`<tr><td>${k}</td><td>${esc(v)}</td></tr>`).join('')+'</table>';$('#st').innerHTML=t(en.slice(0,h))+t(en.slice(h));$('#alog').textContent=await(await fetch('/api/log')).text()}catch(e){}setTimeout(status,3000)}
// przeciaganie stacji
(()=>{const box=$('#rows');let d=null;
 box.addEventListener('pointerdown',e=>{const h=e.target.closest('.dh,.rl');if(!h)return;e.preventDefault();const row=h.parentNode;const r=row.getBoundingClientRect();d={row,g:e.clientY-r.top,id:e.pointerId};row.classList.add('drag');h.setPointerCapture(e.pointerId)});
 box.addEventListener('pointermove',e=>{if(!d)return;const row=d.row,y=e.clientY;row.style.transform='';
  const br=box.getBoundingClientRect();if(y<br.top+40)box.scrollTop-=14;else if(y>br.bottom-40)box.scrollTop+=14;
  const others=[...box.children].filter(c=>c!==row);let before=null;for(const c of others){const r=c.getBoundingClientRect();if(y<r.top+r.height/2){before=c;break}}
  if(before!==row.nextSibling)box.insertBefore(row,before);
  const t=row.getBoundingClientRect().top;row.style.transform='translateY('+(y-d.g-t)+'px)'});
 const end=()=>{if(!d)return;const row=d.row;row.style.transform='';row.classList.remove('drag');d=null;
  const ds=[...box.children].map(c=>+c.dataset.i);const pos=[...ds].sort((a,b)=>a-b);const old=ST.slice();pos.forEach((p,k)=>{ST[p]=old[ds[k]]});render()};
 box.addEventListener('pointerup',end);box.addEventListener('pointercancel',end)})();
// ======== v7: mapa w Pogodzie ========
let WM=null,WK=null,WPL=null;
function mapLoad(cb){if(window.L){cb();return}if(window._ml)return;window._ml=1;
 const l=document.createElement('link');l.rel='stylesheet';l.href='https://cdn.jsdelivr.net/npm/leaflet@1.9.4/dist/leaflet.css';document.head.appendChild(l);
 const s=document.createElement('script');s.src='https://cdn.jsdelivr.net/npm/leaflet@1.9.4/dist/leaflet.js';s.onload=()=>{window._ml=0;cb()};s.onerror=()=>{window._ml=0;$('#wcap').textContent='Nie udało się załadować mapy (potrzebny internet w przeglądarce).'};document.head.appendChild(s)}
function mapInit(){mapLoad(()=>{if(!WM){const has=SET.lat!==undefined&&SET.lat<900,la=has?SET.lat:52,lo=has?SET.lon:10;
  WM=L.map('wmap').setView([la,lo],has?9:4);L.tileLayer('https://{s}.tile.openstreetmap.org/{z}/{x}/{y}.png',{maxZoom:19,subdomains:'abc',attribution:'© OpenStreetMap'}).addTo(WM);
  WM.on('click',e=>mapPick(e.latlng.lat,e.latlng.lng));WPL=L.layerGroup().addTo(WM);if(has)mapMark(la,lo)}
 setTimeout(()=>WM.invalidateSize(),200)})}
function mapMark(la,lo){if(WK)WK.setLatLng([la,lo]);else WK=L.marker([la,lo]).addTo(WM)}
async function mapPick(la,lo){la=+(+la).toFixed(4);lo=+(+lo).toFixed(4);mapMark(la,lo);$('#lat').value=la;$('#lon').value=lo;$('#uc').checked=true;$('#autoloc').checked=false;ucT();$('#wcap').textContent='Szukam nazwy miejscowości…';
 try{const r=await(await fetch('https://nominatim.openstreetmap.org/reverse?format=jsonv2&accept-language=pl&zoom=12&lat='+la+'&lon='+lo)).json(),a=r.address||{},nm=a.city||a.town||a.village||a.hamlet||a.suburb||a.municipality||a.county||'',reg=[a.county,a.state,a.country].filter(Boolean).join(', ');
  if(nm){$('#city').value=nm;$('#wxl').value=nm}
  $('#wcap').innerHTML=(nm?'Wybrano: <b>'+esc(nm)+'</b>'+(reg?' ('+esc(reg)+')':'')+' · ':'Wybrano punkt · ')+la+', '+lo+'<br>Możesz zmienić „Nazwę wyświetlaną na ekranie” powyżej, a potem kliknąć „Zapisz ustawienia”.'}
 catch(e){$('#wcap').textContent='Wybrano '+la+', '+lo+' – nie udało się pobrać nazwy, wpisz ją ręcznie w polu „Nazwa wyświetlana”.'}}
function geoPick(i){const p=G[i];$('#city').value=p.name;$('#wxl').value=p.name;$('#lat').value=p.latitude.toFixed(4);$('#lon').value=p.longitude.toFixed(4);$('#uc').checked=true;$('#autoloc').checked=false;ucT();
 $('#gres').innerHTML='<small>Wybrano: '+esc(p.name)+' ('+esc([p.admin2,p.admin1,p.country].filter(Boolean).join(', '))+') – kliknij „Zapisz ustawienia” na dole</small>';
 if(WM){mapMark(p.latitude,p.longitude);WM.setView([p.latitude,p.longitude],11)}}
function mapPins(){if(!WM||!WPL)return;WPL.clearLayers();const pts=[];G.forEach((p,i)=>{const m=L.circleMarker([p.latitude,p.longitude],{radius:8,color:'#ff9f1a',weight:3,fillOpacity:.5}).addTo(WPL);m.bindTooltip((i+1)+'. '+p.name);m.on('click',()=>geoPick(i));pts.push([p.latitude,p.longitude])});if(pts.length)WM.fitBounds(pts,{maxZoom:11,padding:[30,30]})}
{const _g=geo;geo=async function(){await _g();mapPins()}}
let lvT=0,lvB=0;
async function lvGet(full){full=true;if(lvB)return;lvB=1;try{const ac=new AbortController(),to=setTimeout(()=>ac.abort(),7000);let r;try{r=await fetch('/api/screen?full=1',{cache:'no-store',signal:ac.signal})}finally{clearTimeout(to)}if(!r.ok)throw 0;const b=new Uint16Array(await r.arrayBuffer()),W=full===true?480:240,H=full===true?320:160;if(b.length<W*H)throw 0;const t=document.createElement('canvas');t.width=W;t.height=H;const tx=t.getContext('2d'),im=tx.createImageData(W,H),d=im.data;for(let i=0;i<W*H;i++){const v=b[i];d[i*4]=((v>>11)&31)*255/31;d[i*4+1]=((v>>5)&63)*255/63;d[i*4+2]=(v&31)*255/31;d[i*4+3]=255}tx.putImageData(im,0,0);const c=$('#lvc'),x=c.getContext('2d');x.imageSmoothingEnabled=true;x.imageSmoothingQuality='high';x.drawImage(t,0,0,480,320);if($('#lvs'))$('#lvs').textContent=''}catch(e){$('#lvs').textContent='Brak obrazu z radia (bufor ekranu niedostępny albo radio nie odpowiada).'}lvB=0}
function lvTick(){clearInterval(lvT);lvT=0;if($('#lvauto')&&$('#lvauto').checked&&T==3&&CURG=='a'){lvGet();lvT=setInterval(()=>{if(document.hidden)return;if(T!=3||CURG!='a'){clearInterval(lvT);lvT=0;return}lvGet()},2000)}}
async function lvPng(){while(lvB)await new Promise(r=>setTimeout(r,100));await lvGet(true);const a=document.createElement('a');a.download='darkneon_ekran.png';a.href=$('#lvc').toDataURL('image/png');a.click()}
let brT=0;function brLive(v){clearTimeout(brT);brT=setTimeout(()=>fetch('/api/bright',{method:'POST',body:JSON.stringify({v:+v})}).catch(()=>{}),120)}
function brSave(v){clearTimeout(brT);fetch('/api/bright',{method:'POST',body:JSON.stringify({v:+v,save:true})}).then(()=>{SET.bright=+v;toast('Jasność zapisana')}).catch(()=>{})}
// strefa czasowa z wspolrzednych (Open-Meteo zwraca nazwe strefy)
const TZM={'Europe/London':'GMT0BST,M3.5.0/1,M10.5.0','Europe/Dublin':'IST-1GMT0,M10.5.0,M3.5.0/1','Europe/Lisbon':'WET0WEST,M3.5.0/1,M10.5.0','Atlantic/Reykjavik':'GMT0','Europe/Moscow':'MSK-3','Europe/Istanbul':'<+03>-3','America/New_York':'EST5EDT,M3.2.0,M11.1.0','America/Toronto':'EST5EDT,M3.2.0,M11.1.0','America/Detroit':'EST5EDT,M3.2.0,M11.1.0','America/Chicago':'CST6CDT,M3.2.0,M11.1.0','America/Winnipeg':'CST6CDT,M3.2.0,M11.1.0','America/Denver':'MST7MDT,M3.2.0,M11.1.0','America/Phoenix':'MST7','America/Los_Angeles':'PST8PDT,M3.2.0,M11.1.0','America/Vancouver':'PST8PDT,M3.2.0,M11.1.0'};
['Warsaw','Berlin','Paris','Rome','Madrid','Prague','Vienna','Amsterdam','Brussels','Stockholm','Oslo','Copenhagen','Zurich','Budapest','Bratislava','Ljubljana','Zagreb','Belgrade','Sarajevo','Skopje','Tirane','Luxembourg','Monaco','Malta','Vaduz','Andorra','San_Marino','Vatican','Gibraltar','Podgorica','Busingen'].forEach(c=>TZM['Europe/'+c]='CET-1CEST,M3.5.0,M10.5.0/3');
['Athens','Helsinki','Kyiv','Kiev','Bucharest','Sofia','Riga','Tallinn','Vilnius','Chisinau','Mariehamn'].forEach(c=>TZM['Europe/'+c]='EET-2EEST,M3.5.0/3,M10.5.0/4');
async function tzAuto(la,lo){try{const r=await(await fetch('https://api.open-meteo.com/v1/forecast?latitude='+la+'&longitude='+lo+'&current=temperature_2m&timezone=auto')).json();let z=TZM[r.timezone];if(!z&&typeof r.utc_offset_seconds=='number'){const o=r.utc_offset_seconds,sg=o<0?'-':'+',a=Math.abs(o),h=Math.floor(a/3600),mi=Math.round(a%3600/60),hh=String(h).padStart(2,'0'),nm=mi?hh+String(mi).padStart(2,'0'):hh;z='<'+sg+nm+'>'+(o<0?'':'-')+h+(mi?':'+String(mi).padStart(2,'0'):'');if(o<0)z='<-'+nm+'>'+h+(mi?':'+String(mi).padStart(2,'0'):'')}
 if(z){$('#tz').value=z;$('#dst').checked=true;const c=$('#wcap');if(c)c.insertAdjacentHTML('beforeend','<br><small>Strefa czasowa: '+esc(r.timezone||'')+' (ustawiona automatycznie)</small>')}}catch(e){}}
const _mp2=mapPick;mapPick=async function(la,lo){await _mp2(la,lo);tzAuto(la,lo)};
const _gp2=geoPick;geoPick=function(i){_gp2(i);tzAuto(G[i].latitude,G[i].longitude)};
const _sb=subBar;subBar=function(i,g){_sb(i,g);const e=$('#s3');if(e){e.classList.toggle('wa',i==3&&g=='a');e.classList.toggle('ww',i==3&&g=='w')}lvTick();if(i==3&&g=='w'&&window.L&&window._mp)setTimeout(()=>{try{_mp.invalidateSize()}catch(e){}},50)};
function lcApply(){LCV.forEach(([k])=>document.documentElement.style.removeProperty('--'+k))}
LCS={};try{localStorage.removeItem('dnl')}catch(e){}lcApply();
// ======== v11: Projektant ekranu ========
const CFS={};[10,11,12,14,16,18,22,34].forEach(s=>{const lh={10:13,11:14,12:15,14:18,16:20,18:22,22:28,34:42}[s];['R','B'].forEach(w=>CFS[s+w]={s,b:w=='B',lh,asc:s==34?33:s})});
const CD={time:['Godzina','21:37'],times:['Godzina z sekundami','21:37:05'],date:['Data pełna','Środa, 23 grudnia 2026'],dates:['Data krótka','23.12.2026'],day:['Dzień tygodnia','Środa'],station:['Nazwa stacji','RMF FM'],artist:['Wykonawca','Artysta'],title:['Tytuł utworu','Piosenka'],nowplaying:['Wykonawca – tytuł','Artysta - Piosenka'],temp:['Temperatura','8°C'],city:['Miasto','Reddich'],minmax:['Min / maks','5° / 10°'],hum:['Wilgotność','80%'],wind:['Wiatr','12 km/h'],vol:['Głośność','60%'],dbm:['Siła Wi-Fi','-58 dBm'],codec:['Format i bitrate','MP3 128 kb/s']};
let CU={on:false,bg:'#050c1e',ph:false,el:[]},CS=-1,CHI=[],CRE=[],CDR=null,cuHT=0,cuLoaded=false;
function cuPush(){CHI.push(JSON.stringify(CU));if(CHI.length>60)CHI.shift();CRE=[]}
function cuPushDeb(){if(!cuHT)cuPush();clearTimeout(cuHT);cuHT=setTimeout(()=>{cuHT=0},700)}
function cuUndo(){if(!CHI.length)return;CRE.push(JSON.stringify(CU));CU=JSON.parse(CHI.pop());if(CS>=CU.el.length)CS=CU.el.length-1;cuAll()}
function cuRedo(){if(!CRE.length)return;CHI.push(JSON.stringify(CU));CU=JSON.parse(CRE.pop());if(CS>=CU.el.length)CS=CU.el.length-1;cuAll()}
function cuAll(){$('#cuon').checked=!!CU.on;$('#cubg').value=CU.bg||'#000000';$('#cuph').checked=!!CU.ph;cuList();cuProp();cuDraw()}
function cuMeta(){CU.on=$('#cuon').checked;CU.bg=$('#cubg').value;CU.ph=$('#cuph').checked;cuDraw()}
function cuNew(t){const E={rect:{t:'rect',x:40,y:40,w:120,h:60,r:10,f:'#102a43',b:'#19b8ff',bw:2},circle:{t:'rect',x:60,y:60,w:70,h:70,r:35,f:'#102a43',b:'#ff9f1a',bw:2},line:{t:'line',x:40,y:200,x2:240,y2:200,bw:2,c:'#19b8ff'},text:{t:'text',x:40,y:40,w:200,s:'Napis',fn:'18B',c:'#ffffff',al:0},data:{t:'data',x:40,y:40,w:200,d:'time',fn:'22B',c:'#ffffff',al:0}};cuPush();CU.el.push(JSON.parse(JSON.stringify(E[t])));CS=CU.el.length-1;cuAll()}
function cuDemo(){cuPush();CU.bg='#050c1e';CU.ph=false;CU.el=[{t:'rect',x:8,y:8,w:464,h:304,r:14,f:'#0a1428',b:'#19b8ff',bw:2},{t:'data',x:140,y:22,w:200,d:'time',fn:'34B',c:'#ffffff',al:1},{t:'data',x:60,y:68,w:360,d:'date',fn:'14R',c:'#9fb0cc',al:1},{t:'line',x:40,y:100,x2:440,y2:100,bw:1,c:'#ff9f1a'},{t:'data',x:24,y:116,w:432,d:'station',fn:'22B',c:'#ff9f1a',al:0},{t:'data',x:24,y:152,w:432,d:'nowplaying',fn:'16R',c:'#e6edf7',al:0},{t:'rect',x:24,y:210,w:200,h:84,r:12,f:'#0f1d38',b:'#19b8ff',bw:1},{t:'data',x:34,y:222,w:180,d:'temp',fn:'22B',c:'#19b8ff',al:0},{t:'data',x:34,y:256,w:180,d:'city',fn:'14R',c:'#9fb0cc',al:0},{t:'data',x:250,y:222,w:206,d:'codec',fn:'12R',c:'#9fb0cc',al:2},{t:'data',x:250,y:250,w:206,d:'vol',fn:'18B',c:'#ffffff',al:2}];CS=-1;cuAll()}
function cuBox(e){if(e.t=='line')return[Math.min(e.x,e.x2),Math.min(e.y,e.y2),Math.abs(e.x2-e.x),Math.abs(e.y2-e.y)];if(e.t=='rect')return[e.x,e.y,e.w,e.h];const f=CFS[e.fn]||CFS['14R'];return[e.x,e.y,e.w,f.lh]}
function cuRR(x,X,Y,W,H,R){R=Math.max(0,Math.min(R,W/2,H/2));x.beginPath();x.moveTo(X+R,Y);x.arcTo(X+W,Y,X+W,Y+H,R);x.arcTo(X+W,Y+H,X,Y+H,R);x.arcTo(X,Y+H,X,Y,R);x.arcTo(X,Y,X+W,Y,R);x.closePath()}
function cuTxt(x,e,txt){const f=CFS[e.fn]||CFS['14R'];x.font=`${f.b?700:400} ${f.s}px Inter,system-ui,sans-serif`;let t=String(txt);if(x.measureText(t).width>e.w){while(t.length>1&&x.measureText(t+'…').width>e.w)t=t.slice(0,-1);t+='…'}const w=x.measureText(t).width,px=e.al==1?e.x+(e.w-w)/2:e.al==2?e.x+e.w-w:e.x;x.fillStyle=e.c||'#fff';x.fillText(t,px,e.y+f.asc)}
function cuDraw(){const c=$('#cuc'),x=c.getContext('2d');x.clearRect(0,0,480,320);x.fillStyle=CU.bg||'#000';x.fillRect(0,0,480,320);
 if(CU.ph){const g=x.createLinearGradient(0,0,480,320);g.addColorStop(0,'#14203a');g.addColorStop(1,'#2a1a10');x.fillStyle=g;x.fillRect(0,0,480,320);x.fillStyle='rgba(255,255,255,.35)';x.font='11px system-ui';x.fillText('(tu będzie zdjęcie w tle)',8,314)}
 x.textBaseline='alphabetic';
 CU.el.forEach(e=>{if(e.t=='rect'){const bw=e.b&&e.bw>0?e.bw:0;if(e.f){cuRR(x,e.x,e.y,e.w,e.h,e.r);x.fillStyle=e.f;x.fill()}if(bw){cuRR(x,e.x+bw/2,e.y+bw/2,e.w-bw,e.h-bw,e.r-bw/2);x.lineWidth=bw;x.strokeStyle=e.b;x.stroke()}}
  else if(e.t=='line'){x.beginPath();x.moveTo(e.x,e.y);x.lineTo(e.x2,e.y2);x.lineWidth=Math.max(1,e.bw);x.lineCap='round';x.strokeStyle=e.c||'#fff';x.stroke()}
  else if(e.t=='text')cuTxt(x,e,e.s||'')});
 CU.el.forEach(e=>{if(e.t=='data')cuTxt(x,e,(CD[e.d]||['',''])[1])});
 const e=CU.el[CS];if(e){const b=cuBox(e);x.save();x.setLineDash([4,3]);x.lineWidth=1;x.strokeStyle='#ff9f1a';if(e.t!='line')x.strokeRect(b[0]-.5,b[1]-.5,b[2]+1,b[3]+1);x.restore();x.fillStyle='#ff9f1a';const H=(px,py)=>x.fillRect(px-4,py-4,8,8);if(e.t=='line'){H(e.x,e.y);H(e.x2,e.y2)}else H(b[0]+b[2],b[1]+b[3])}}
function cuLbl(e){return e.t=='rect'?(e.w==e.h&&e.r>=e.w/2?'● Koło':'▭ Prostokąt'):e.t=='line'?'╱ Linia':e.t=='text'?'T '+(e.s||'(pusty)'):'◈ '+((CD[e.d]||['?'])[0])}
function cuList(){$('#culist').innerHTML=CU.el.length?CU.el.map((e,i)=>`<div class="cuit${i==CS?' on':''}" onclick="cuSel(${i})"><b>${esc(cuLbl(e))}</b><span style="flex:1"></span><button onclick="event.stopPropagation();cuZ(${i},-1)">↓</button><button onclick="event.stopPropagation();cuZ(${i},1)">↑</button></div>`).join(''):'<small style="color:var(--m)">Pusto. Dodaj element przyciskami powyżej albo wstaw przykładowy układ.</small>'}
function cuSel(i){CS=i;cuList();cuProp();cuDraw()}
function cuZ(i,d){const j=i+d;if(j<0||j>=CU.el.length)return;cuPush();[CU.el[i],CU.el[j]]=[CU.el[j],CU.el[i]];CS=j;cuAll()}
function cuDel(){if(CS<0)return;cuPush();CU.el.splice(CS,1);CS=-1;cuAll()}
function cuDup(){if(CS<0)return;cuPush();const e=JSON.parse(JSON.stringify(CU.el[CS]));e.x+=12;e.y+=12;if(e.t=='line'){e.x2+=12;e.y2+=12}CU.el.push(e);CS=CU.el.length-1;cuAll()}
function cuSet(k,v,num){const e=CU.el[CS];if(!e)return;cuPushDeb();e[k]=num?(+v||0):v;cuDraw();if(k=='s'||k=='d')cuList()}
function cuTog(k,def){const e=CU.el[CS];cuPush();e[k]=e[k]?'':def;cuProp();cuDraw()}
function cuCircle(){const e=CU.el[CS];if(!e)return;cuPush();e.h=e.w;e.r=Math.round(e.w/2);cuAll()}
function cuProp(){const b=$('#cuprop');const e=CU.el[CS];if(!e){b.innerHTML='<small style="color:var(--m)">Kliknij element na podglądzie albo na liście. Przeciągnij, żeby przesunąć; pomarańczowy kwadracik w rogu zmienia rozmiar (linia: oba końce). Strzałki na klawiaturze przesuwają o 1 px, Delete usuwa.</small>';return}
 const n=(k,l,w)=>`<label class=pf>${l}<input type=number value="${e[k]??0}" style="width:${w||62}px" oninput="cuSet('${k}',this.value,1)"></label>`,
 col=(k,l)=>`<label class=pf>${l}<input type=color value="${e[k]||'#ffffff'}" oninput="cuSet('${k}',this.value)"></label>`,
 fnt=`<label class=pf>Czcionka<select onchange="cuSet('fn',this.value)">${Object.keys(CFS).map(k=>`<option value=${k}${e.fn==k?' selected':''}>${k.slice(0,-1)} px ${k.endsWith('B')?'pogrubiona':'zwykła'}${k.startsWith('34')?' (cyfry)':''}</option>`).join('')}</select></label>`,
 al=`<label class=pf>Wyrównanie<select onchange="cuSet('al',this.value,1)"><option value=0${e.al==0?' selected':''}>do lewej</option><option value=1${e.al==1?' selected':''}>środek</option><option value=2${e.al==2?' selected':''}>do prawej</option></select></label>`;
 let h='<div class=f style="gap:0">';
 if(e.t=='rect')h+=n('x','X')+n('y','Y')+n('w','Szer.')+n('h','Wys.')+n('r','Zaokrąglenie')+n('bw','Ramka')+`<label class=pf>Wypełnienie<span><input type=checkbox ${e.f?'checked':''} onchange="cuTog('f','#102a43')"> ${e.f?`<input type=color value="${e.f}" oninput="cuSet('f',this.value)">`:'brak'}</span></label><label class=pf>Obrys<span><input type=checkbox ${e.b?'checked':''} onchange="cuTog('b','#19b8ff')"> ${e.b?`<input type=color value="${e.b}" oninput="cuSet('b',this.value)">`:'brak'}</span></label><button onclick=cuCircle()>● Zrób kołem</button>`;
 else if(e.t=='line')h+=n('x','X1')+n('y','Y1')+n('x2','X2')+n('y2','Y2')+n('bw','Grubość')+col('c','Kolor');
 else if(e.t=='text')h+=`<label class=pf style="width:100%">Tekst<input value="${esc(e.s||'')}" style="width:100%" oninput="cuSet('s',this.value)"></label>`+n('x','X')+n('y','Y')+n('w','Szer.')+fnt+al+col('c','Kolor');
 else h+=`<label class=pf style="width:100%">Pole z danymi<select onchange="cuSet('d',this.value)">${Object.keys(CD).map(k=>`<option value=${k}${e.d==k?' selected':''}>${CD[k][0]}</option>`).join('')}</select></label>`+n('x','X')+n('y','Y')+n('w','Szer.')+fnt+al+col('c','Kolor');
 h+='</div><div class=f style="margin-top:8px"><button onclick=cuDup()>⧉ Duplikuj</button><button onclick=cuDel()>🗑 Usuń</button></div>';b.innerHTML=h}
(()=>{const c=$('#cuc');
 const P=ev=>{const r=c.getBoundingClientRect();return[(ev.clientX-r.left)*480/r.width,(ev.clientY-r.top)*320/r.height]};
 const hitH=(e,p)=>{if(e.t=='line'){if(Math.hypot(p[0]-e.x,p[1]-e.y)<10)return'p1';if(Math.hypot(p[0]-e.x2,p[1]-e.y2)<10)return'p2';return''}const b=cuBox(e);return Math.hypot(p[0]-(b[0]+b[2]),p[1]-(b[1]+b[3]))<10?'se':''};
 const hit=(e,p)=>{const b=cuBox(e);if(e.t=='line'){const dx=e.x2-e.x,dy=e.y2-e.y,l=dx*dx+dy*dy||1;let t=((p[0]-e.x)*dx+(p[1]-e.y)*dy)/l;t=Math.max(0,Math.min(1,t));return Math.hypot(p[0]-(e.x+t*dx),p[1]-(e.y+t*dy))<=Math.max(6,e.bw/2+3)}return p[0]>=b[0]&&p[0]<=b[0]+b[2]&&p[1]>=b[1]&&p[1]<=b[1]+b[3]};
 c.onpointerdown=ev=>{const p=P(ev);let m='';if(CS>=0&&CU.el[CS])m=hitH(CU.el[CS],p);
  if(!m){let k=-1;for(let i=CU.el.length-1;i>=0;i--)if(hit(CU.el[i],p)){k=i;break}CS=k;if(k>=0)m='mv';cuList();cuProp();cuDraw()}
  if(m){CDR={m,p,o:JSON.stringify(CU.el[CS]),pushed:false};c.setPointerCapture(ev.pointerId)}};
 c.onpointermove=ev=>{if(!CDR)return;const p=P(ev),dx=Math.round(p[0]-CDR.p[0]),dy=Math.round(p[1]-CDR.p[1]);if(!CDR.pushed){if(!dx&&!dy)return;CDR.pushed=true;const cur=JSON.parse(JSON.stringify(CU));cur.el[CS]=JSON.parse(CDR.o);CHI.push(JSON.stringify(cur));CRE=[]}
  const e=CU.el[CS],o=JSON.parse(CDR.o);
  if(CDR.m=='mv'){e.x=o.x+dx;e.y=o.y+dy;if(e.t=='line'){e.x2=o.x2+dx;e.y2=o.y2+dy}}
  else if(CDR.m=='se'){e.w=Math.max(4,o.w+dx);if(e.t=='rect')e.h=Math.max(4,o.h+dy)}
  else if(CDR.m=='p1'){e.x=o.x+dx;e.y=o.y+dy}else if(CDR.m=='p2'){e.x2=o.x2+dx;e.y2=o.y2+dy}
  cuProp();cuDraw()};
 c.onpointerup=c.onpointercancel=()=>{CDR=null}})();
document.addEventListener('keydown',ev=>{if(T!=6||/INPUT|SELECT|TEXTAREA/.test((document.activeElement||{}).tagName||''))return;const e=CU.el[CS];if(!e)return;
 if(ev.key=='Delete'||ev.key=='Backspace'){cuDel();ev.preventDefault();return}
 const d={ArrowLeft:[-1,0],ArrowRight:[1,0],ArrowUp:[0,-1],ArrowDown:[0,1]}[ev.key];if(!d)return;ev.preventDefault();cuPushDeb();e.x+=d[0];e.y+=d[1];if(e.t=='line'){e.x2+=d[0];e.y2+=d[1]}cuProp();cuDraw()});
async function cuOpen(){if(!cuLoaded){cuLoaded=true;try{const r=await fetch('/api/scr');const d=r.ok?await r.json():{};if(d&&Array.isArray(d.el)){CU=Object.assign({on:false,bg:'#050c1e',ph:false,el:[]},d)}else{const l=localStorage.getItem('dncu');if(l)CU=JSON.parse(l)}}catch(e){}}cuAll()}
async function cuSave(){cuMeta();try{localStorage.setItem('dncu',JSON.stringify(CU))}catch(e){}try{const r=await fetch('/api/scr',{method:'POST',body:JSON.stringify(CU)});toast(r.ok?(CU.on?'Zapisano – radio rysuje własny ekran':'Zapisano (własny ekran jest wyłączony – zaznacz „Używaj własnego ekranu”)'):'Radio nie przyjęło zapisu (za duży układ?)')}catch(e){toast('Brak połączenia z radiem')}}
function cuExp(){cuMeta();const a=document.createElement('a');a.download='darkneon_ekran.json';a.href=URL.createObjectURL(new Blob([JSON.stringify(CU,null,1)],{type:'application/json'}));a.click()}
async function cuImp(f){if(!f)return;try{const d=JSON.parse(await f.text());if(!Array.isArray(d.el))throw 0;cuPush();CU=Object.assign({on:false,bg:'#050c1e',ph:false,el:[]},d);CS=-1;cuAll()}catch(e){toast('To nie jest plik układu ekranu')}}
tiles();tab(-1);

/* ===== strefa czasowa z wybranego miejsca + reczna aktualizacja czasu ===== */
const TZP=(()=>{const m={},cet='CET-1CEST,M3.5.0,M10.5.0/3',eet='EET-2EEST,M3.5.0/3,M10.5.0/4',est='EST5EDT,M3.2.0,M11.1.0',cst='CST6CDT,M3.2.0,M11.1.0',mst='MST7MDT,M3.2.0,M11.1.0',pst='PST8PDT,M3.2.0,M11.1.0',au='AEST-10AEDT,M10.1.0,M4.1.0/3';
const A=(p,l)=>l.split(',').forEach(c=>m[c]=p);
A(cet,'Europe/Warsaw,Europe/Berlin,Europe/Paris,Europe/Madrid,Europe/Rome,Europe/Amsterdam,Europe/Brussels,Europe/Vienna,Europe/Prague,Europe/Budapest,Europe/Stockholm,Europe/Oslo,Europe/Copenhagen,Europe/Zurich,Europe/Belgrade,Europe/Zagreb,Europe/Ljubljana,Europe/Bratislava,Europe/Sarajevo,Europe/Skopje,Europe/Tirane,Europe/Podgorica,Europe/Luxembourg,Europe/Monaco,Europe/Malta,Europe/Andorra,Europe/Vaduz,Europe/San_Marino,Europe/Vatican,Europe/Gibraltar,Africa/Ceuta');
A(eet,'Europe/Helsinki,Europe/Kiev,Europe/Kyiv,Europe/Athens,Europe/Bucharest,Europe/Sofia,Europe/Riga,Europe/Tallinn,Europe/Vilnius,Europe/Chisinau,Asia/Nicosia');
A(est,'America/New_York,America/Detroit,America/Toronto,America/Montreal,America/Nassau');A(cst,'America/Chicago,America/Winnipeg');A(mst,'America/Denver,America/Edmonton,America/Boise');A(pst,'America/Los_Angeles,America/Vancouver,America/Tijuana');
A(au,'Australia/Sydney,Australia/Melbourne,Australia/Canberra,Australia/Hobart');
Object.assign(m,{'Europe/London':'GMT0BST,M3.5.0/1,M10.5.0','Europe/Dublin':'IST-1GMT0,M10.5.0,M3.5.0/1','Europe/Lisbon':'WET0WEST,M3.5.0/1,M10.5.0','Atlantic/Reykjavik':'GMT0','Atlantic/Azores':'<-01>1<+00>,M3.5.0/0,M10.5.0/1','Europe/Moscow':'MSK-3','Europe/Minsk':'<+03>-3','Europe/Istanbul':'<+03>-3','Europe/Kaliningrad':'EET-2',
'America/Halifax':'AST4ADT,M3.2.0,M11.1.0','America/St_Johns':'NST3:30NDT,M3.2.0,M11.1.0','America/Anchorage':'AKST9AKDT,M3.2.0,M11.1.0','Pacific/Honolulu':'HST10','America/Phoenix':'MST7','America/Mexico_City':'CST6','America/Sao_Paulo':'<-03>3','America/Argentina/Buenos_Aires':'<-03>3','America/Bogota':'<-05>5','America/Lima':'<-05>5','America/Santiago':'<-04>4<-03>,M9.1.6/24,M4.1.6/24',
'Asia/Tokyo':'JST-9','Asia/Seoul':'KST-9','Asia/Shanghai':'CST-8','Asia/Hong_Kong':'HKT-8','Asia/Singapore':'<+08>-8','Asia/Kolkata':'IST-5:30','Asia/Calcutta':'IST-5:30','Asia/Dubai':'<+04>-4','Asia/Bangkok':'<+07>-7','Asia/Jakarta':'WIB-7','Asia/Manila':'PST-8','Asia/Karachi':'PKT-5','Asia/Tehran':'<+0330>-3:30','Asia/Jerusalem':'IST-2IDT,M3.4.4/26,M10.5.0','Asia/Riyadh':'<+03>-3',
'Australia/Brisbane':'AEST-10','Australia/Perth':'AWST-8','Australia/Adelaide':'ACST-9:30ACDT,M10.1.0,M4.1.0/3','Australia/Darwin':'ACST-9:30','Pacific/Auckland':'NZST-12NZDT,M9.5.0,M4.1.0/3',
'Africa/Johannesburg':'SAST-2','Africa/Lagos':'WAT-1','Africa/Nairobi':'EAT-3','Africa/Cairo':'EET-2EEST,M4.5.5/0,M10.5.4/24','Africa/Casablanca':'<+01>-1','Etc/UTC':'UTC0','UTC':'UTC0'});return m})();
function tzFix(min){const nm=(v)=>{const a=Math.abs(v);return (v<0?'-':'+')+String(Math.floor(a/60)).padStart(2,'0')+(a%60?String(a%60).padStart(2,'0'):'')},po=v=>{const a=Math.abs(v);return (v>0?'-':'')+Math.floor(a/60)+(a%60?':'+String(a%60).padStart(2,'0'):'')};return {nm,po}}
function tzPosix(z){if(TZP[z])return{p:TZP[z]};try{const off=d=>{const s=new Intl.DateTimeFormat('en-US',{timeZone:z,timeZoneName:'longOffset'}).formatToParts(d).find(x=>x.type=='timeZoneName').value,m=s.match(/GMT([+-])(\d\d):?(\d\d)?/);return m?(m[1]=='-'?-1:1)*(+m[2]*60+(+m[3]||0)):0};
const y=new Date().getFullYear(),a=off(new Date(Date.UTC(y,0,15))),b=off(new Date(Date.UTC(y,6,15))),std=Math.min(a,b),F=tzFix(),h=std/60;
if(a!=b){if(z.startsWith('Europe/'))return{p:'<'+F.nm(std)+'>'+F.po(std)+'<'+F.nm(std+60)+'>,M3.5.0/'+(1+h)+',M10.5.0/'+(2+h)};
 if(z.startsWith('America/'))return{p:'<'+F.nm(std)+'>'+F.po(std)+'<'+F.nm(std+60)+'>,M3.2.0,M11.1.0'};
 return{p:'<'+F.nm(std)+'>'+F.po(std),warn:'Ta strefa ma zmianę czasu, której nie znam – ustawiono samą strefę bez zmiany czasu letniego/zimowego.'}}
return{p:'<'+F.nm(std)+'>'+F.po(std)}}catch(e){return null}}
function setTz(z){const r=tzPosix(z);if(!r){$('#tzl').textContent='Nie udało się ustalić strefy czasowej dla: '+z;return}$('#tz').value=r.p;$('#dst').checked=true;$('#tzl').innerHTML='Strefa czasowa: <b>'+esc(z)+'</b> ('+esc(r.p)+')'+(r.warn?' – '+esc(r.warn):'')+' · kliknij „Zapisz ustawienia” albo „Aktualizuj czas teraz”.'}
function tzLbl(){if(SET&&SET.tz)$('#tzl').innerHTML='Strefa czasowa w radiu: <b>'+esc(SET.tz)+'</b>'}
async function tzPoint(la,lo){try{const r=await(await fetch('https://api.open-meteo.com/v1/forecast?latitude='+la+'&longitude='+lo+'&current=temperature_2m&timezone=auto')).json();if(r.timezone)setTz(r.timezone)}catch(e){}}
async function tmNow(){const m=$('#tmsg');m.textContent='Łączę z serwerem czasu…';try{const r=await fetch('/api/time',{method:'POST',body:JSON.stringify({tz:$('#tz').value,dst:$('#dst').checked})});if(!r.ok)throw 0;const j=await r.json();m.innerHTML='Godzina w radiu: <b>'+esc(j.time)+'</b> · '+(j.synced?'zsynchronizowano z internetem':'serwer czasu jeszcze nie potwierdził – spróbuj za chwilę');SET.tz=j.tz;tzLbl()}catch(e){m.textContent='Nie udało się zaktualizować czasu.'}}
{const _f=fill;fill=function(){_f();tzLbl();otInfo()}}
{const _s=subPick;subPick=function(k){_s(k);if(k=='up')otInfo()}}
{const _m=mapPick;mapPick=async function(la,lo){tzPoint(+(+la).toFixed(4),+(+lo).toFixed(4));return _m(la,lo)}}
{const _g=geoPick;geoPick=function(i){_g(i);const p=G[i];if(p&&p.timezone)setTz(p.timezone)}}
/* ===== aktualizacja programu ===== */
let OTU='';
async function otInfo(){try{const r=await(await fetch('/api/ota/info')).json();$('#otcur').textContent=r.cur;if(!$('#otrepo').value)$('#otrepo').value=r.repo}catch(e){}}
async function otChk(){const m=$('#otmsg');m.textContent='Sprawdzam…';$('#otgo').classList.add('hide');$('#otnote').classList.add('hide');
 try{const r=await fetch('/api/ota/check?repo='+encodeURIComponent($('#otrepo').value.trim()));if(!r.ok){m.textContent=await r.text();return}const j=await r.json();$('#otcur').textContent=j.cur;
  if(j.err){m.textContent=j.err;return}
  if(j.newer){OTU=j.url;m.innerHTML='Jest nowa wersja: <b>'+esc(j.latest)+'</b>'+(j.title?' – '+esc(j.title):'')+' (masz '+esc(j.cur)+')';if(j.notes){$('#otnote').textContent=j.notes;$('#otnote').classList.remove('hide')}$('#otgo').classList.remove('hide')}
  else m.innerHTML='Masz najnowszą wersję (<b>'+esc(j.cur)+'</b>'+(j.latest?', na GitHubie: '+esc(j.latest):'')+').'}
 catch(e){m.textContent='Nie udało się sprawdzić (radio musi mieć dostęp do internetu).'}}
async function otGo(){if(!OTU||!confirm('Zaktualizować radio? Muzyka się zatrzyma, a radio zrestartuje po kilkudziesięciu sekundach. Nie odłączaj zasilania.'))return;
 const r=await fetch('/api/ota/github',{method:'POST',body:JSON.stringify({url:OTU})});if(!r.ok){$('#otmsg').textContent=await r.text();return}
 $('#otgo').classList.add('hide');$('#otbar').classList.remove('hide');otPoll()}
async function otPoll(){const m=$('#otmsg');let lost=0;
 const t=setInterval(async()=>{try{const j=await(await fetch('/api/ota/status')).json();lost=0;const pc=j.total?Math.round(j.done*100/j.total):0;$('#otfill').style.width=(j.state==2?100:pc)+'%';
  m.textContent=j.msg+(j.state==1&&j.total?' '+pc+'% ('+Math.round(j.done/1024)+' / '+Math.round(j.total/1024)+' KB)':'');
  if(j.state==3){clearInterval(t)}if(j.state==2){clearInterval(t);otWait()}}
 catch(e){if(++lost>4){clearInterval(t);otWait()}}},800)}
function otWait(){$('#otmsg').textContent='Radio się restartuje… strona odświeży się sama.';$('#otfill').style.width='100%';let n=0;const t=setInterval(async()=>{n++;try{const r=await fetch('/api/ota/info',{cache:'no-store'});if(r.ok&&n>4){clearInterval(t);location.reload()}}catch(e){}if(n>90){clearInterval(t);$('#otmsg').textContent='Radio nie odpowiada – odśwież stronę ręcznie za chwilę.'}},2000)}
function otUp(inp){const f=inp.files[0];inp.value='';if(!f)return;if(!/\.bin$/i.test(f.name)){toast('To nie jest plik .bin');return}
 if(!confirm('Wgrać plik '+f.name+' ('+Math.round(f.size/1024)+' KB) do radia? Muzyka się zatrzyma, a radio zrestartuje się. Nie odłączaj zasilania.'))return;
 const m=$('#otmsg');$('#otbar').classList.remove('hide');$('#otfill').style.width='0';m.textContent='Wgrywanie…';const x=new XMLHttpRequest();x.open('POST','/api/ota/upload');
 x.upload.onprogress=e=>{if(e.lengthComputable){const p=Math.round(e.loaded*100/e.total);$('#otfill').style.width=p+'%';m.textContent='Wgrywanie… '+p+'%'}};
 x.onload=()=>{if(x.status==200)otWait();else m.textContent='Błąd: '+x.responseText};x.onerror=()=>{m.textContent='Połączenie przerwane – jeśli radio się restartuje, odśwież stronę za chwilę.';otWait()};
 const fd=new FormData();fd.append('fw',f,f.name);x.send(fd)}
async function flipSet(v){try{const r=await fetch('/api/settings',{method:'POST',body:JSON.stringify({flip:v})});if(!r.ok)throw 0;SET.flip=v;toast(v?'Ekran obrócony o 180°':'Ekran w normalnej pozycji')}catch(e){toast('Nie udało się obrócić ekranu');$('#flip').checked=!v}}
</script></html>)rawliteral";

File upFile;
void cleanLogos() {
  if (!fsOk) return;
  File root = LittleFS.open("/"); File f = root.openNextFile();
  std::vector<String> del;
  while (f) {
    String n = f.name(); f.close();
    if (n.startsWith("logo_") || n.startsWith("/logo_")) {
      int id = n.substring(n.indexOf('_') + 1, n.indexOf('.')).toInt(); bool keep = false;
      for (auto &s : stations) if (s.id == id) keep = true;
      if (!keep) del.push_back(n.startsWith("/") ? n : "/" + n);
    }
    f = root.openNextFile();
  }
  for (auto &n : del) LittleFS.remove(n);
}
void handleScan() {
  if (web.hasArg("fresh")) WiFi.scanDelete();
  int n = WiFi.scanComplete();
  if (n == WIFI_SCAN_FAILED) { WiFi.scanNetworks(true); web.send(200, "application/json", "{\"scanning\":true}"); return; }
  if (n == WIFI_SCAN_RUNNING) { web.send(200, "application/json", "{\"scanning\":true}"); return; }
  JsonDocument d; JsonArray a = d["nets"].to<JsonArray>();
  for (int i = 0; i < n; i++) {
    String s = WiFi.SSID(i); if (!s.length()) continue;
    bool dup = false;
    for (JsonObject o : a) if (s == o["ssid"].as<String>()) { dup = true; if (WiFi.RSSI(i) > (int)o["rssi"]) o["rssi"] = WiFi.RSSI(i); }
    if (dup) continue;
    JsonObject o = a.add<JsonObject>(); o["ssid"] = s; o["rssi"] = WiFi.RSSI(i); o["open"] = WiFi.encryptionType(i) == WIFI_AUTH_OPEN;
  }
  WiFi.scanDelete();
  String o; serializeJson(d, o); web.send(200, "application/json", o);
}

// ================= aktualizacja programu (OTA) i reczne ustawienie czasu =================
static String otaRepo() {
  String t = storeLoad("ota"); JsonDocument d;
  if (t.length() && deserializeJson(d, t) == DeserializationError::Ok) { String r = d["repo"] | ""; if (r.length()) return r; }
  return String(GH_REPO_DEFAULT);
}
static bool otaRepoOk(const String &r) {
  int sl = r.indexOf('/');
  if (sl < 1 || sl >= (int)r.length() - 1 || r.indexOf('/', sl + 1) >= 0 || r.length() > 100) return false;
  for (size_t i = 0; i < r.length(); i++) { char c = r[i]; if (!(isalnum((uint8_t)c) || c == '/' || c == '-' || c == '_' || c == '.')) return false; }
  return true;
}
static int verCmp(const String &a, const String &b) {   // porownanie numerow wersji, np. "v2.21" i "2.20"
  auto nx = [](const String &s, int &i) { while (i < (int)s.length() && !isdigit((uint8_t)s[i])) i++; int n = 0; while (i < (int)s.length() && isdigit((uint8_t)s[i])) { n = n * 10 + (s[i] - '0'); i++; } return n; };
  int i = 0, j = 0;
  for (int k = 0; k < 4; k++) { int x = nx(a, i), y = nx(b, j); if (x != y) return x < y ? -1 : 1; }
  return 0;
}
static volatile int otaState = 0;        // 0 nic, 1 pobieranie, 2 gotowe (restart), 3 blad
static volatile uint32_t otaDone = 0, otaTotal = 0;
static String otaMsg, otaUrlJob;
static bool upErr = false, upFirst = true; static String upMsg;

static void otaRun() {
  otaState = 1; otaDone = 0; otaTotal = 0; otaMsg = "Łączenie z GitHubem…";
  WiFiClientSecure cl; cl.setInsecure();
  HTTPClient h; h.setUserAgent("DarkNeon-Radio"); h.setFollowRedirects(HTTPC_FORCE_FOLLOW_REDIRECTS); h.setTimeout(20000);
  bool ok = false;
  if (!h.begin(cl, otaUrlJob)) otaMsg = "Nie udało się rozpocząć połączenia";
  else {
    int code = h.GET();
    if (code != 200) otaMsg = code > 0 ? String("GitHub odpowiedział kodem ") + code : String("Brak połączenia z GitHubem");
    else {
      int len = h.getSize(); otaTotal = len > 0 ? len : 0;
      if (!Update.begin(len > 0 ? (size_t)len : UPDATE_SIZE_UNKNOWN)) otaMsg = String("Nie można rozpocząć aktualizacji (") + Update.errorString() + "). Czy wgrano nową tablicę partycji kablem?";
      else {
        WiFiClient *st = h.getStreamPtr(); uint8_t *buf = (uint8_t *)malloc(2048);
        if (!buf) { otaMsg = "Brak pamięci"; Update.abort(); }
        else {
          size_t done = 0; uint32_t last = millis(); bool first = true, bad = false;
          otaMsg = "Pobieranie…";
          while ((h.connected() || st->available()) && (len < 0 || (int)done < len)) {
            size_t av = st->available();
            if (av) {
              int n = st->readBytes(buf, av > 2048 ? 2048 : av); if (n <= 0) continue;
              if (first) { first = false; if (buf[0] != 0xE9) { otaMsg = "To nie jest plik programu ESP32 (zły plik w wydaniu?)"; bad = true; break; } }
              if (Update.write(buf, n) != (size_t)n) { otaMsg = String("Błąd zapisu: ") + Update.errorString(); bad = true; break; }
              done += n; otaDone = done; last = millis();
            } else { if (millis() - last > 20000) { otaMsg = "Przerwano: brak danych z GitHuba"; bad = true; break; } delay(5); }
          }
          free(buf);
          if (bad) Update.abort();
          else if (len > 0 && (int)done != len) { otaMsg = "Pobrano niepełny plik"; Update.abort(); }
          else if (!Update.end(true)) otaMsg = String("Błąd zakończenia: ") + Update.errorString();
          else ok = true;
        }
      }
    }
  }
  h.end();
  if (ok) { otaMsg = "Gotowe – radio się restartuje…"; otaState = 2; delay(2500); ESP.restart(); }
  else { otaState = 3; paused = false; }
}
static void otaTask(void *) { otaRun(); vTaskDelete(NULL); }

static void otaCheck() {
  String repo = otaRepo();
  if (web.hasArg("repo")) {
    String r = web.arg("repo"); r.trim();
    if (!otaRepoOk(r)) { web.send(400, "text/plain", "Niepoprawna nazwa repozytorium (wzór: konto/repozytorium)"); return; }
    if (r != repo) { JsonDocument s; s["repo"] = r; String o; serializeJson(s, o); storeSave("ota", o); repo = r; }
  }
  JsonDocument out; out["cur"] = FW_VERSION; out["repo"] = repo;
  JsonDocument filter; filter["tag_name"] = true; filter["name"] = true; filter["body"] = true;
  filter["assets"][0]["name"] = true; filter["assets"][0]["browser_download_url"] = true; filter["assets"][0]["size"] = true;
  WiFiClientSecure cl; cl.setInsecure();
  HTTPClient h; h.setUserAgent("DarkNeon-Radio"); h.useHTTP10(true); h.setTimeout(12000);
  String o;
  if (!h.begin(cl, "https://api.github.com/repos/" + repo + "/releases/latest")) out["err"] = "Nie udało się rozpocząć połączenia";
  else {
    h.addHeader("Accept", "application/vnd.github+json");
    int code = h.GET();
    if (code != 200) out["err"] = code == 404 ? String("Nie znaleziono wydania (Release) w repozytorium ") + repo + " – sprawdź nazwę i czy repozytorium jest publiczne"
                                  : code > 0 ? String("GitHub odpowiedział kodem ") + code : String("Brak połączenia z GitHubem");
    else {
      JsonDocument d;
      if (deserializeJson(d, h.getStream(), DeserializationOption::Filter(filter)) != DeserializationError::Ok) out["err"] = "Nie udało się odczytać odpowiedzi GitHuba";
      else {
        String tag = d["tag_name"] | ""; String body = d["body"] | ""; if (body.length() > 600) body = body.substring(0, 600) + "…";
        String url, an;
        for (JsonObject a : d["assets"].as<JsonArray>()) {
          String n = a["name"] | ""; String nl = n; nl.toLowerCase();
          if (!nl.endsWith(".bin") || nl.indexOf("bootloader") >= 0 || nl.indexOf("partitions") >= 0 || nl.indexOf("boot_app0") >= 0) continue;
          if (nl == "firmware.bin" || !url.length()) { url = a["browser_download_url"] | ""; an = n; }
        }
        out["latest"] = tag; out["title"] = String(d["name"] | ""); out["notes"] = body; out["file"] = an; out["url"] = url;
        out["newer"] = tag.length() && url.length() && verCmp(String(FW_VERSION), tag) < 0;
        if (!url.length()) out["err"] = "To wydanie nie ma pliku firmware.bin";
      }
    }
  }
  h.end(); serializeJson(out, o); web.send(200, "application/json", o);
}

void setupOta() {
  web.on("/api/ota/info", HTTP_GET, [] { JsonDocument d; d["cur"] = FW_VERSION; d["repo"] = otaRepo(); String o; serializeJson(d, o); web.send(200, "application/json", o); });
  web.on("/api/ota/check", HTTP_GET, otaCheck);
  web.on("/api/ota/status", HTTP_GET, [] { JsonDocument d; d["state"] = (int)otaState; d["done"] = (uint32_t)otaDone; d["total"] = (uint32_t)otaTotal; d["msg"] = otaMsg; String o; serializeJson(d, o); web.send(200, "application/json", o); });
  web.on("/api/ota/github", HTTP_POST, [] {
    JsonDocument d; deserializeJson(d, web.arg("plain"));
    String url = d["url"] | "";
    if (!url.startsWith("https://github.com/") || url.length() > 300) { web.send(400, "text/plain", "Niedozwolony adres pliku"); return; }
    if (otaState == 1) { web.send(409, "text/plain", "Aktualizacja już trwa"); return; }
    audio.stopSong(); paused = true; otaUrlJob = url; otaState = 1; otaMsg = "Start…"; otaDone = otaTotal = 0;
    xTaskCreatePinnedToCore(otaTask, "ota", 16384, NULL, 1, NULL, 0);
    web.send(200, "application/json", "{\"ok\":true}");
  });
  web.on("/api/ota/upload", HTTP_POST, [] {
    if (upErr || Update.hasError()) { paused = false; web.send(500, "text/plain", upMsg.length() ? upMsg : String("Błąd wgrywania")); }
    else { web.send(200, "application/json", "{\"ok\":true}"); delay(600); ESP.restart(); }
  }, [] {
    HTTPUpload &u = web.upload();
    if (u.status == UPLOAD_FILE_START) {
      upErr = false; upFirst = true; upMsg = "";
      if (otaState == 1) { upErr = true; upMsg = "Trwa inna aktualizacja"; return; }
      audio.stopSong(); paused = true;
      if (!Update.begin(UPDATE_SIZE_UNKNOWN)) { upErr = true; upMsg = String("Nie można rozpocząć aktualizacji (") + Update.errorString() + "). Czy wgrano nową tablicę partycji kablem?"; }
    } else if (u.status == UPLOAD_FILE_WRITE && !upErr) {
      if (upFirst) { upFirst = false; if (u.currentSize < 1 || u.buf[0] != 0xE9) { upErr = true; upMsg = "To nie jest plik programu ESP32 (.bin)"; Update.abort(); return; } }
      if (Update.write(u.buf, u.currentSize) != u.currentSize) { upErr = true; upMsg = String("Błąd zapisu: ") + Update.errorString(); Update.abort(); }
    } else if (u.status == UPLOAD_FILE_END && !upErr) {
      if (!Update.end(true)) { upErr = true; upMsg = String("Błąd zakończenia: ") + Update.errorString(); }
    } else if (u.status == UPLOAD_FILE_ABORTED) { Update.abort(); upErr = true; upMsg = "Przerwano wgrywanie"; }
  });
  web.on("/api/time", HTTP_POST, [] {
    JsonDocument d; deserializeJson(d, web.arg("plain"));
    String tz = d["tz"] | "";
    if (tz.length() && tz.length() < 80 && tz != S.tz) { S.tz = tz; S.autoLoc = false; }
    if (d["dst"].is<bool>()) S.dst = d["dst"].as<bool>();
    markSettings(); applyTz();
    bool synced = false; uint32_t t0 = millis(); delay(400);
    while (millis() - t0 < 6000) { if (sntp_get_sync_status() == SNTP_SYNC_STATUS_COMPLETED) { synced = true; break; } delay(100); }
    char tb[40] = "-"; struct tm ti; if (getLocalTime(&ti, 200)) strftime(tb, sizeof(tb), "%H:%M:%S  %d.%m.%Y", &ti);
    JsonDocument o; o["ok"] = true; o["synced"] = synced; o["time"] = tb; o["tz"] = S.tz;
    String s; serializeJson(o, s); web.send(200, "application/json", s);
  });
}

void setupWeb() {
  setupOta();
  web.on("/", HTTP_GET, [] { web.send_P(200, "text/html; charset=utf-8", INDEX_HTML); });
  web.on("/api/wifi/scan", HTTP_GET, handleScan);
  web.on("/api/stations", HTTP_GET, [] {
    String t = storeLoad("stations"); if (!t.length()) t = "[]";
    web.send(200, "application/json", t);
  });
  web.on("/api/stations", HTTP_POST, [] {
    JsonDocument d;
    if (deserializeJson(d, web.arg("plain")) != DeserializationError::Ok || !d.is<JsonArray>()) { web.send(400, "text/plain", "niepoprawne dane"); return; }
    if (!storeSave("stations", web.arg("plain"))) { web.send(500, "text/plain", "pamięć urządzenia nie przyjęła zapisu"); return; }
    int curId = playingSt >= 0 ? stations[playingSt].id : -1;
    loadStations(); cleanLogos();
    playingSt = -1;
    for (size_t i = 0; i < stations.size(); i++) if (stations[i].id == curId) playingSt = i;
    curCol = constrain(curCol, 0, (int)cols.size() - 1);
    if (playingSt < 0 && !stations.empty()) startFirstStation();   // nic nie gralo (np. pierwsza stacja) - wlacz pierwsza z listy
    dirtyBottom = true; web.send(200, "application/json", "{\"ok\":true}");
  });
  web.on("/api/screen", HTTP_GET, [] {   // obraz ekranu radia: domyslnie 240x160 (polowa), ?full=1 -> 480x320; RGB565 little-endian
    if (!mirCv) { web.send(404, "text/plain", "brak bufora"); return; }
    mirSnapUntil = millis() + 1600;   // na chwile wlacz odbijanie ruchomych elementow (zegar, korektor, napisy)
    const uint16_t *fb = (const uint16_t *)mirCv->getFramebuffer();
    static uint16_t *half = nullptr;
    const uint8_t *out; size_t n;
    if (web.hasArg("full")) { out = (const uint8_t *)fb; n = 480 * 320 * 2; }
    else {
      if (!half) half = (uint16_t *)allocBuf(240 * 160 * 2);
      if (!half) { web.send(500, "text/plain", "brak pamieci"); return; }
      for (int y = 0; y < 160; y++) for (int x = 0; x < 240; x++) {
        const uint16_t *p = fb + (y * 2) * 480 + x * 2; uint16_t a = p[0], b = p[1], c = p[480], e = p[481];
        uint16_t r = (((a >> 11) & 31) + ((b >> 11) & 31) + ((c >> 11) & 31) + ((e >> 11) & 31)) >> 2;
        uint16_t g = (((a >> 5) & 63) + ((b >> 5) & 63) + ((c >> 5) & 63) + ((e >> 5) & 63)) >> 2;
        uint16_t bl = ((a & 31) + (b & 31) + (c & 31) + (e & 31)) >> 2;
        half[y * 240 + x] = (r << 11) | (g << 5) | bl;
      }
      out = (const uint8_t *)half; n = 240 * 160 * 2;
    }
    web.sendHeader("Cache-Control", "no-store");
    web.setContentLength(n);
    web.send(200, "application/octet-stream", "");
    for (size_t o = 0; o < n; o += 2048) web.sendContent((const char *)(out + o), min((size_t)2048, n - o));
  });
  web.on("/api/scr", HTTP_GET, [] { String t = storeLoad("scr"); if (!t.length()) t = "{}"; web.send(200, "application/json", t); });
  web.on("/api/scr", HTTP_POST, [] {   // wlasny ekran z projektanta
    String b = web.arg("plain");
    if (b.length() > 16000) { web.send(413, "text/plain", "za duzy uklad"); return; }
    JsonDocument d; if (deserializeJson(d, b) != DeserializationError::Ok || !d["el"].is<JsonArray>()) { web.send(400, "text/plain", "bad json"); return; }
    if (!storeSave("scr", b)) { web.send(500, "text/plain", "pamiec urzadzenia nie przyjela zapisu"); return; }
    custLoad();
    if (screen == SCR_MAIN && !listOn) drawMainStatic();
    web.send(200, "application/json", "{\"ok\":true}");
  });
  web.on("/api/bright", HTTP_POST, [] {   // jasnosc na zywo (bez pelnego zapisu ustawien); save=true zapisuje na stale
    JsonDocument d;
    if (deserializeJson(d, web.arg("plain")) != DeserializationError::Ok) { web.send(400, "text/plain", "bad json"); return; }
    S.bright = constrain((int)(d["v"] | S.bright), 10, 255); ledcWrite(BRIGHTNESS_PIN, S.bright);
    if (d["save"] | false) saveSettings();
    web.send(200, "application/json", "{\"ok\":true}");
  });
  web.on("/api/logo", HTTP_GET, [] {   // surowe logo 84x84 RGB565 (miniatury na stronie)
    File f = LittleFS.open("/logo_" + web.arg("id") + ".bin", "r");
    if (!f) { web.send(404, "text/plain", "brak"); return; }
    web.sendHeader("Cache-Control", "max-age=600");
    web.streamFile(f, "application/octet-stream"); f.close();
  });
  web.on("/api/logo", HTTP_POST, [] {
    int id = web.arg("id").toInt();
    if (playingSt >= 0 && stations[playingSt].id == id) { loadLogo(id); dirtyLogo = true; }
    web.send(200, "application/json", "{\"ok\":true}");
  }, [] {
    HTTPUpload &u = web.upload();
    if (u.status == UPLOAD_FILE_START) upFile = LittleFS.open("/logo_" + web.arg("id") + ".bin", "w");
    else if (u.status == UPLOAD_FILE_WRITE && upFile) upFile.write(u.buf, u.currentSize);
    else if (u.status == UPLOAD_FILE_END && upFile) upFile.close();
  });
  web.on("/api/webui", HTTP_GET, [] { String t = storeLoad("webui"); if (!t.length()) t = "{}"; web.send(200, "application/json", t); });
  web.on("/api/webui", HTTP_POST, [] {
    if (web.arg("plain").length() > 3000) { web.send(400, "text/plain", "za duze"); return; }
    storeSave("webui", web.arg("plain")); web.send(200, "application/json", "{\"ok\":true}");
  });
  web.on("/api/play", HTTP_POST, [] { selectById(web.arg("id").toInt()); web.send(200, "application/json", "{\"ok\":true}"); });
  web.on("/api/now", HTTP_GET, [] {
    JsonDocument d;
    d["station"] = playingSt >= 0 ? stations[playingSt].name : "";
    d["id"] = playingSt >= 0 ? stations[playingSt].id : -1;
    d["city"] = S.wxLabel.length() ? S.wxLabel : S.city; if (wx.ok) { d["temp"] = (int)lroundf(wx.t); d["tmin"] = (int)lroundf(wx.tmin); d["tmax"] = (int)lroundf(wx.tmax); d["hum"] = wx.hum; d["wind"] = (int)lroundf(wx.wind); d["wcode"] = wx.code; }
    d["artist"] = artist; d["title"] = titleTxt; d["vol"] = S.vol; d["muted"] = muted; d["paused"] = paused; d["playing"] = audio.isRunning(); d["fs"] = fsOk;
    if (audio.isRunning()) { d["codec"] = String(audio.getCodecname()); d["kbps"] = (int)(audio.getBitRate() / 1000); }
    JsonArray e = d["eq"].to<JsonArray>(); e.add(S.eq[0]); e.add(S.eq[1]); e.add(S.eq[2]);
    String o; serializeJson(d, o); web.send(200, "application/json", o);
  });
  web.on("/api/ctl", HTTP_POST, [] {
    JsonDocument d;
    if (deserializeJson(d, web.arg("plain")) != DeserializationError::Ok) { web.send(400, "text/plain", "bad json"); return; }
    if (d["vol"].is<int>()) { S.vol = constrain((int)d["vol"], 0, 100); muted = false; }
    if (d["mute"].is<bool>()) muted = d["mute"];
    if (d["pause"].is<bool>()) {
      bool p = d["pause"];
      if (p && !paused && playingSt >= 0) { paused = true; fadeOn = false; fadePh = 0; audio.stopSong(); dirtyBottom = true; }
      else if (!p && paused) { if (playingSt >= 0) startStation(playingSt); else paused = false; }
    }
    JsonArray e = d["eq"].as<JsonArray>();
    if (!e.isNull() && e.size() == 3) for (int i = 0; i < 3; i++) S.eq[i] = constrain((int)e[i], EQ_MIN, EQ_MAX);
    applyVolume(); applyEq(); dirtyVol = true; markSettings();
    if (d["step"].is<int>() && screen == SCR_MAIN) stepStation(d["step"]);
    if (screen == SCR_EQ) drawEq();
    web.send(200, "application/json", "{\"ok\":true}");
  });
  web.on("/api/settings", HTTP_GET, [] {
    JsonDocument d; d["city"] = S.city; d["wxLabel"] = S.wxLabel; d["autoLoc"] = S.autoLoc; d["wxManual"] = S.wxManual;
    d["tz"] = S.tz; d["bright"] = S.bright; d["useCoords"] = S.useCoords; d["dst"] = S.dst; d["stList"] = S.stList; d["flip"] = S.flip;
    if (S.lat < 900) { d["lat"] = S.lat; d["lon"] = S.lon; }
    d["mT"] = S.mT; d["mMin"] = S.mMin; d["mMax"] = S.mMax; d["mHum"] = S.mHum; d["mWind"] = S.mWind; d["mCloud"] = S.mCloud; d["mCode"] = S.mCode; d["mDay"] = S.mDay;
    String o; serializeJson(d, o); web.send(200, "application/json", o);
  });
  web.on("/api/settings", HTTP_POST, [] {
    JsonDocument d;
    if (deserializeJson(d, web.arg("plain")) != DeserializationError::Ok) { web.send(400, "text/plain", "niepoprawne dane"); return; }
    bool wxChanged = false;
    if (d["autoLoc"].is<bool>()) { bool a = d["autoLoc"]; if (a && !S.autoLoc) wxChanged = true; S.autoLoc = a; }
    bool uc = d["useCoords"].is<bool>() ? (bool)d["useCoords"] : S.useCoords;
    if (S.autoLoc) uc = false;   // automatyczne wykrywanie ma pierwszenstwo
    String city = d["city"] | S.city; city.trim();
    if (city.length() && city != S.city) { S.city = city; if (!uc) { S.lat = S.lon = 999; S.autoLoc = false; } wxChanged = true; }
    if (uc) {
      double la = d["lat"] | 999.0, lo = d["lon"] | 999.0;
      if (fabs(la) <= 90 && fabs(lo) <= 180) { if (!S.useCoords || la != S.lat || lo != S.lon) wxChanged = true; S.lat = la; S.lon = lo; S.useCoords = true; S.autoLoc = false; }
      else if (!S.useCoords) uc = false;
    }
    if (!uc && S.useCoords) { S.useCoords = false; S.lat = S.lon = 999; wxChanged = true; }
    if (d["wxLabel"].is<const char *>()) { String l = d["wxLabel"].as<String>(); if (l != S.wxLabel) { S.wxLabel = l; dirtyWx = true; } }
    if (d["wxManual"].is<bool>()) { bool m = d["wxManual"]; if (m != S.wxManual) wxChanged = true; S.wxManual = m; }
    float ot = S.mT, omn = S.mMin, omx = S.mMax; int oh = S.mHum, oc = S.mCode;
    S.mT = d["mT"] | S.mT; S.mMin = d["mMin"] | S.mMin; S.mMax = d["mMax"] | S.mMax; S.mWind = d["mWind"] | S.mWind;
    S.mHum = d["mHum"] | S.mHum; S.mCloud = d["mCloud"] | S.mCloud; S.mCode = d["mCode"] | S.mCode; S.mDay = d["mDay"] | S.mDay;
    if (S.wxManual && (ot != S.mT || omn != S.mMin || omx != S.mMax || oh != S.mHum || oc != S.mCode)) wxChanged = true;
    String tz = d["tz"] | S.tz;
    bool dstN = d["dst"].is<bool>() ? (bool)d["dst"] : S.dst;
    if (tz.length() && tz != S.tz) { S.tz = tz; S.autoLoc = false; }
    S.dst = dstN; applyTz();
    if (d["stList"].is<bool>()) S.stList = d["stList"];
    if (d["flip"].is<bool>()) { bool f = d["flip"]; if (f != S.flip) { S.flip = f; gfx->setRotation(f ? 3 : 1); gfx->fillScreen(0x0000); dirtyBottom = true; } }
    S.bright = constrain((int)(d["bright"] | S.bright), 10, 255); ledcWrite(BRIGHTNESS_PIN, S.bright);
    if (wxChanged) { if (S.wxManual) applyManualWx(); else wx.ok = false; wxForce = true; dirtyWx = true; }
    bool saved = saveSettings(); buildThemes();
    if (screen == SCR_MAIN) { drawMainStatic(); } else if (screen == SCR_EQ) drawEq(); else if (screen == SCR_INFO) openInfo(); else if (screen == SCR_WEATHER) drawWxScr();
    String ssid = d["ssid"] | "";
    if (!saved) { web.send(500, "text/plain", "pamięć urządzenia nie przyjęła zapisu"); return; }
    web.send(200, "application/json", "{\"ok\":true}");
    if (ssid.length()) {
      Preferences p; p.begin("wifi", false); p.putString("ssid", ssid); p.putString("pass", String(d["pass"] | "")); p.end();
      delay(500); ESP.restart();
    }
  });
  web.on("/api/colors", HTTP_GET, [] {
    JsonDocument d; JsonArray a = d.to<JsonArray>(); char b[8];
    for (int i = 0; i < C_COUNT; i++) { JsonObject o = a.add<JsonObject>(); o["k"] = CKEY[i]; o["n"] = CNAME[i]; snprintf(b, 8, "%06x", (unsigned)CUSR[i]); o["v"] = b; }
    String o; serializeJson(d, o); web.send(200, "application/json", o);
  });
  web.on("/api/colors", HTTP_POST, [] {
    JsonDocument d;
    if (deserializeJson(d, web.arg("plain")) != DeserializationError::Ok) { web.send(400, "text/plain", "niepoprawne dane"); return; }
    if (d["reset"].is<bool>() && (bool)d["reset"]) for (int i = 0; i < C_COUNT; i++) CUSR[i] = CDEF[i];
    else for (int i = 0; i < C_COUNT; i++) { const char *v = d[CKEY[i]]; if (v) CUSR[i] = strtoul(v, nullptr, 16) & 0xFFFFFF; }
    saveSettings(); buildThemes();
    if (screen == SCR_MAIN) drawMainStatic(); else if (screen == SCR_EQ) drawEq(); else if (screen == SCR_INFO) openInfo(); else if (screen == SCR_WEATHER) drawWxScr();
    web.send(200, "application/json", "{\"ok\":true}");
  });
  web.on("/manifest.json", HTTP_GET, [] { web.send(200, "application/manifest+json", "{\"name\":\"DarkNeon V2 by Haczek\",\"short_name\":\"DarkNeon\",\"start_url\":\"/\",\"scope\":\"/\",\"display\":\"standalone\",\"background_color\":\"#070b14\",\"theme_color\":\"#070b14\",\"icons\":[{\"src\":\"/icon-192.png\",\"sizes\":\"192x192\",\"type\":\"image/png\",\"purpose\":\"any\"},{\"src\":\"/icon-512.png\",\"sizes\":\"512x512\",\"type\":\"image/png\",\"purpose\":\"any\"}]}"); });
  web.on("/icon-512.png", HTTP_GET, [] { web.sendHeader("Cache-Control", "public, max-age=604800"); web.send_P(200, "image/png", (const char *)ICON_512, sizeof(ICON_512)); });
  web.on("/icon-192.png", HTTP_GET, [] { web.sendHeader("Cache-Control", "public, max-age=604800"); web.send_P(200, "image/png", (const char *)ICON_192, sizeof(ICON_192)); });
  web.on("/icon-180.png", HTTP_GET, [] { web.sendHeader("Cache-Control", "public, max-age=604800"); web.send_P(200, "image/png", (const char *)ICON_180, sizeof(ICON_180)); });
  web.on("/bg.jpg", HTTP_GET, [] { web.sendHeader("Cache-Control", "public, max-age=604800"); web.send_P(200, "image/jpeg", (const char *)WEB_BG_JPG, sizeof(WEB_BG_JPG)); });
  web.on("/api/layprofiles", HTTP_GET, [] { String t = storeLoad("layprof"); web.send(200, "application/json", t.length() ? t : String("{}")); });
  web.on("/api/layprofiles", HTTP_POST, [] {
    String b = web.arg("plain");
    if (b.length() > 12000) { web.send(413, "text/plain", "za duzo danych"); return; }
    JsonDocument d; if (deserializeJson(d, b) != DeserializationError::Ok) { web.send(400, "text/plain", "niepoprawne dane"); return; }
    web.send(storeSave("layprof", b) ? 200 : 500, "text/plain", "ok");
  });
  web.on("/api/layoutdef", HTTP_GET, [] { web.send(200, "application/json", layoutDefJson()); });
  web.on("/api/layout", HTTP_GET, [] { web.send(200, "application/json", layoutJson()); });
  web.on("/api/layout", HTTP_POST, [] {
    JsonDocument d;
    if (deserializeJson(d, web.arg("plain")) != DeserializationError::Ok || !d["o"].is<JsonArray>()) { web.send(400, "text/plain", "niepoprawne dane"); return; }
    layoutApply(d);
    if (web.hasArg("save") && !storeSave("layout", layoutJson())) { web.send(500, "text/plain", "pamięć urządzenia nie przyjęła zapisu"); return; }
    if (screen == SCR_MAIN) drawMainStatic();
    web.send(200, "application/json", "{\"ok\":true}");
  });
  web.on("/api/profiles", HTTP_GET, [] { String t = storeLoad("profiles"); if (!t.length()) t = "{}"; web.send(200, "application/json", t); });
  web.on("/api/profiles", HTTP_POST, [] {
    JsonDocument d;
    if (deserializeJson(d, web.arg("plain")) != DeserializationError::Ok || !d.is<JsonObject>() || web.arg("plain").length() > 12000) { web.send(400, "text/plain", "niepoprawne dane"); return; }
    if (!storeSave("profiles", web.arg("plain"))) { web.send(500, "text/plain", "pamięć urządzenia nie przyjęła zapisu"); return; }
    web.send(200, "application/json", "{\"ok\":true}");
  });
  web.on("/api/wxrefresh", HTTP_POST, [] { wxForce = true; web.send(200, "application/json", "{\"ok\":true}"); });
  web.on("/api/restart", HTTP_POST, [] { web.send(200, "application/json", "{\"ok\":true}"); delay(400); ESP.restart(); });
  web.on("/api/log", HTTP_GET, [] {
    String o; int n = min(alogN, 10);
    for (int i = 0; i < n; i++) { o += alog[(alogN - 1 - i) % 10]; o += "\n"; }
    web.send(200, "text/plain; charset=utf-8", o.length() ? o : String("(brak komunikatów)"));
  });
  web.on("/api/status", HTTP_GET, [] {
    JsonDocument d;
    uint32_t up = millis() / 1000;
    d["Wersja programu"] = String("DarkNeon V2 by Haczek ") + FW_VERSION + ", kompilacja " + __DATE__ + " " + __TIME__;
    d["Adres IP"] = WiFi.localIP().toString(); d["Wi-Fi"] = WiFi.SSID() + " (" + String(WiFi.RSSI()) + " dBm), kanał " + String(WiFi.channel());
    d["Brama / maska / DNS"] = WiFi.gatewayIP().toString() + " / " + WiFi.subnetMask().toString() + " / " + WiFi.dnsIP().toString();
    d["Adres MAC"] = WiFi.macAddress();
    char tbuf[40] = "-"; struct tm ti; if (getLocalTime(&ti, 0)) strftime(tbuf, sizeof(tbuf), "%Y-%m-%d %H:%M:%S", &ti);
    d["Czas urządzenia"] = String(tbuf) + "  (" + S.tz + ")";
    d["Czas pracy"] = String(up / 86400) + " d " + String((up / 3600) % 24) + " h " + String((up / 60) % 60) + " min";
    const char *rr = "?"; switch (esp_reset_reason()) { case ESP_RST_POWERON: rr = "włączenie zasilania"; break; case ESP_RST_SW: rr = "restart programowy"; break; case ESP_RST_PANIC: rr = "BŁĄD programu (panic)"; break; case ESP_RST_INT_WDT: case ESP_RST_TASK_WDT: case ESP_RST_WDT: rr = "watchdog (zawieszenie)"; break; case ESP_RST_BROWNOUT: rr = "spadek napięcia zasilania"; break; case ESP_RST_DEEPSLEEP: rr = "deep sleep"; break; default: break; }
    d["Powód ostatniego startu"] = rr;
    d["Układ"] = String(ESP.getChipModel()) + " rev " + String(ESP.getChipRevision()) + ", " + String(ESP.getCpuFreqMHz()) + " MHz, " + String(ESP.getChipCores()) + " rdzenie";
    d["Flash (MB) / program (KB) / wolne na program (KB)"] = String(ESP.getFlashChipSize() / 1048576) + " / " + String(ESP.getSketchSize() / 1024) + " / " + String(ESP.getFreeSketchSpace() / 1024);
    d["Biblioteka ESP-IDF"] = ESP.getSdkVersion();
    d["RAM: najmniej wolnego / największy blok (KB)"] = String(ESP.getMinFreeHeap() / 1024) + " / " + String(ESP.getMaxAllocHeap() / 1024);
    d["Pamięć plików"] = fsOk ? "OK" : "BŁĄD (zapis w pamięci NVS)"; d["Liczba stacji / kolekcji"] = String((int)stations.size()) + " / " + String((int)cols.size());
    d["Pogoda"] = wxMsg; d["Pogoda: ostatni kod HTTP"] = lastHttp; d["Prognoza 7 dni"] = fcOk ? String("OK, dni: ") + fcN : String("brak");
    d["Lokalizacja pogody"] = S.lat < 900 ? String(S.lat, 4) + ", " + String(S.lon, 4) + (S.useCoords ? " (wpisane ręcznie)" : "") : String("jeszcze nieustalona");
    d["Audio (ostatni komunikat)"] = audioMsg; d["Ponowne próby połączenia ze stacją"] = retryN;
    d["Adres strumienia"] = playingSt >= 0 ? stations[playingSt].url : String("-");
    d["Komunikaty audio"] = audioHookMode == 1 ? "nowa biblioteka (callback)" : audioHookMode == 2 ? "starsza biblioteka" : "nie podpięte";
    d["RAM wolny (KB)"] = ESP.getFreeHeap() / 1024;
    d["PSRAM wolny / całość (KB)"] = String(ESP.getFreePsram() / 1024) + " / " + String(ESP.getPsramSize() / 1024);
    d["Pamięć LittleFS (KB)"] = String(LittleFS.usedBytes() / 1024) + " / " + String(LittleFS.totalBytes() / 1024);
    d["Temperatura układu (°C)"] = String(temperatureRead(), 1);
    uint32_t fi = audio.inBufferFilled(), fr = audio.inBufferFree();
    d["Bufor audio (%)"] = (fi + fr) ? fi * 100 / (fi + fr) : 0;
    d["Strumień"] = audio.isRunning() ? String(audio.getCodecname()) + " " + String(audio.getBitRate() / 1000) + " kbps" : "brak";
    d["Equalizer"] = eqMode == 2 ? "widmo z muzyki (z biblioteki audio)" : "animacja / brak dźwięku";
    d["Teraz gra"] = artist.length() ? artist + " – " + titleTxt : titleTxt;
    d["Głośność / korektor (dB)"] = String(S.vol) + "%" + (muted ? " (MUTE)" : "") + " / " + String(S.eq[0]) + ", " + String(S.eq[1]) + ", " + String(S.eq[2]);
    String o; serializeJson(d, o); web.send(200, "application/json", o);
  });
  web.begin();
}
void runPortal() {
  WiFi.mode(WIFI_AP_STA); WiFi.softAP("RadioSetup");
  drawStart("Połącz z siecią RadioSetup → 192.168.4.1", 0);
  web.on("/", HTTP_GET, [] { web.send_P(200, "text/html; charset=utf-8", PORTAL_HTML); });
  web.on("/api/wifi/scan", HTTP_GET, handleScan);
  web.on("/save", HTTP_POST, [] {
    Preferences p; p.begin("wifi", false); p.putString("ssid", web.arg("ssid")); p.putString("pass", web.arg("pass")); p.end();
    web.send(200, "text/html; charset=utf-8", "<meta charset=utf-8><body style='font-family:sans-serif;background:#0e1116;color:#eee;padding:20px'>Zapisano. Radio uruchamia się ponownie…"); delay(600); ESP.restart();
  });
  web.begin();
  for (;;) { web.handleClient(); delay(5); }
}
bool connectWifi() {
  Preferences p; p.begin("wifi", true); String ssid = p.getString("ssid", ""), pass = p.getString("pass", ""); p.end();
  if (!ssid.length()) return false;
  WiFi.mode(WIFI_STA); WiFi.setHostname("radio"); WiFi.begin(ssid.c_str(), pass.c_str());
  uint32_t t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < 20000) { delay(250); drawStart("Łączenie z siecią Wi-Fi…", 10 + (millis() - t0) / 400); }
  return WiFi.status() == WL_CONNECTED;
}
