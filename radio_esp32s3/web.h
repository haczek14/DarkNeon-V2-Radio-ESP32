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

static const char ADD_HTML[] PROGMEM = R"rawliteral(<!doctype html><html lang=pl><head><meta charset=utf-8><meta name=viewport content="width=device-width,initial-scale=1"><title>Przypomnienia – DarkNeon V2</title><style>
body{margin:0;background:#050c1e;color:#eaf6ff;font:17px system-ui,sans-serif;padding:16px;max-width:520px;margin:auto}h1{font-size:20px;color:#ffb35c}h2{font-size:17px;color:#8fd8ff;margin:26px 0 6px}label{display:block;margin:14px 0 4px;color:#9fb3d6;font-size:14px}input,select,button{width:100%;box-sizing:border-box;font-size:18px;padding:12px;border-radius:12px;border:2px solid #1c3a66;background:#0d1a33;color:#fff}
.ic{display:grid;grid-template-columns:repeat(4,1fr);gap:8px}.ic button{font-size:26px;padding:8px 2px;line-height:1.1}.ic button span{display:block;font-size:12px;color:#c9d8f5;margin-top:3px}.ic button.on{background:linear-gradient(90deg,#ffc27a,#8fd8ff);border-color:#000}.ic button.on span{color:#000;font-weight:700}#go{margin-top:18px;background:linear-gradient(90deg,#ff9f1a,#19b8ff);color:#000;font-weight:800}small{color:#9fb3d6}.r{display:flex;gap:8px;align-items:center}.r input[type=checkbox]{width:28px;height:28px}
.it{display:flex;gap:8px;align-items:center;border-bottom:1px solid #1c3a66;padding:8px 0}.it .tx{flex:1;min-width:0}.it .tx b{display:block;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}.it .tx small{display:block}.it .dn{font-weight:800;white-space:nowrap}.it button{width:auto;padding:8px 8px;font-size:17px}.calh{display:flex;gap:6px;margin-bottom:6px}.calh select{flex:1}.calh button{width:42px}.calg{display:grid;grid-template-columns:repeat(7,1fr);gap:3px}.calg b{text-align:center;font-size:12px;color:#9fb3d6;font-weight:600}.calc{position:relative;padding:8px 0!important;font-size:15px!important;border-radius:9px!important;min-width:0}.calc.td{outline:2px solid #19b8ff}.calc.sel{background:linear-gradient(135deg,#ff9f1a,#19b8ff)!important;color:#000!important;font-weight:800}.calc.hol{color:#ffb35c;border-color:#ff9f1a!important}.calc u{position:absolute;left:50%;bottom:3px;width:5px;height:5px;margin-left:-2.5px;border-radius:50%;background:#35d07f}.calt{display:flex;flex-wrap:wrap;gap:4px 12px;font-size:12px;color:#ffb35c;margin:6px 0}.calo{display:flex;flex-wrap:wrap;gap:8px 14px;align-items:center;margin:8px 0;font-size:13px;color:#9fb3d6}.calo select,.calo button{width:auto!important;font-size:13px!important;padding:6px 10px!important}.calo label{display:flex;gap:6px;align-items:center;margin:0!important;color:#cfe0ff!important;font-size:13px!important}.calo input[type=checkbox]{width:20px!important;height:20px!important}

.it{padding:4px 0;gap:6px}.it .tx b{font-size:15px}.it .tx small{font-size:12px}.it .dn{font-size:13px}.it button{padding:5px 8px;font-size:15px}.tabs{display:flex;gap:6px;margin:6px 0 10px}.tabs button{flex:1;padding:8px 2px;font-size:14px;border-radius:10px}.tabs button.on{background:linear-gradient(90deg,#ffc27a,#8fd8ff);color:#000;border-color:#000;font-weight:700}#dl{background:#3a1020;border-color:#a33;margin-top:8px}.yh{display:flex;gap:6px;margin-bottom:8px;align-items:center}.yh b{flex:1;text-align:center;font-size:18px}.yh button{width:52px}.yr{display:grid;grid-template-columns:repeat(2,1fr);gap:10px}.ym{background:#0a1630;border:1px solid #1c3a66;border-radius:10px;padding:6px}.ym h3{margin:0 0 4px;font-size:13px;color:#8fd8ff;text-align:center}.yg{display:grid;grid-template-columns:repeat(7,1fr);gap:2px}.yg i{font-style:normal;text-align:center;font-size:11px;padding:3px 0;border-radius:5px;color:#9fb3d6}.yg i.m{background:#35d07f;color:#000;font-weight:800}.yg i.u{background:#2f6fff;color:#fff;font-weight:800}.yg i.p{background:#e0314b;color:#fff;font-weight:800}.yg i.t{outline:1px solid #19b8ff}.yleg{font-size:12px;color:#9fb3d6;margin:8px 0}

.card{background:#0a1630;border:1px solid #1c3a66;border-radius:14px;padding:10px 12px;margin-bottom:10px}#hd{border:0;background:none;padding:0}#hd h1{margin:0 0 6px;font-size:20px;color:#ffb35c}#hd div{display:none}
.tabs{display:grid;grid-template-columns:repeat(4,1fr);gap:6px;margin:0 0 8px}.tabs button{padding:9px 2px;font-size:14px;font-weight:700;color:#cfe0ff}.tabs button.on{background:linear-gradient(90deg,#ffc27a,#8fd8ff);color:#000;border-color:#000}
.ic button{font-size:22px;padding:6px 2px}.ic button span{font-size:11px}label{margin:8px 0 3px}.calc{padding:6px 0!important;font-size:14px!important}
#ls{max-height:60vh;overflow-y:auto;overscroll-behavior:contain}.gh{display:flex;align-items:center;gap:8px;width:100%;text-align:left;margin:4px 0;padding:11px 12px;font-size:16px;font-weight:700;color:#8fd8ff;background:#0d1a33;border:2px solid #1c3a66;border-radius:12px}.gh span:first-child{flex:1}.gh b{color:#ffb35c}.gh em{font-style:normal;font-weight:400;font-size:13px;color:#9fb3d6}.gb{margin:0 0 6px 6px;padding-left:6px;border-left:2px solid #1c3a66}
</style></head><body>
<div class=card id=hd><h1>⏰ Przypomnienia – DarkNeon V2 by Haczek</h1></div>
<div class=card><div class=tabs id=tb style="grid-template-columns:1fr 1fr"></div><div id=ls><small>Wczytuję…</small></div></div>
<small style="display:block;margin:0 4px 10px;color:#9fb3d6">🟢 wpis włączony – dotknij, żeby go wyłączyć (wyłączony nie pokazuje się na ekranie radia, ale zostaje na liście) · ✏️ edycja i usuwanie · dotknij nazwy grupy, żeby ją rozwinąć lub zwinąć</small>
<div class=card id=fw><h2 id=ft>Nowe przypomnienie</h2>
<label>Typ wpisu</label><div class=ic id=kb style="grid-template-columns:repeat(3,1fr)"></div>
<div id=icw><label>Rodzaj</label><div class=ic id=ic></div></div>
<label>Opis</label><input id=t maxlength=24 placeholder="np. Ania, lekarz o 18:00">
<label>Data (kliknij dzień w kalendarzu)</label><div id=cal></div><input id=d type=date onchange="dch()"><div style="display:flex;gap:8px;margin-top:8px"><button type=button onclick="dd(0)">Dziś</button><button type=button onclick="dd(1)">Jutro</button><button type=button onclick="dd(7)">Za tydz.</button></div>
<div class=r style="margin-top:14px" id=yw><input type=checkbox id=y><span>Powtarzaj co roku</span></div><div class=r style="margin-top:14px;display:none" id=aww><input type=checkbox id=aw checked><span>Pokazuj na ekranie radia cały czas</span></div>
<div id=rmw><label>Przypomnij z wyprzedzeniem</label><select id=l><option value=-1>ogólne (z panelu)</option><option value=0>tylko w dniu</option><option value=1>1 dzień wcześniej</option><option value=2>2 dni wcześniej</option><option value=3>3 dni wcześniej</option><option value=7>7 dni wcześniej</option><option value=14>14 dni wcześniej</option></select><label>Godzina czytania na głos (puste = po włączeniu radia)</label><input id=h type=time></div>
<button id=go onclick=add()>Dodaj</button><button type=button id=cn onclick=nw() style="display:none;margin-top:8px">Anuluj edycję</button><button type=button id=dl onclick=delEd() style="display:none">🗑 Usuń to przypomnienie</button></div><p id=m style="margin:4px 6px;color:#ffb35c"></p>
<script>
const CALM=['Styczeń','Luty','Marzec','Kwiecień','Maj','Czerwiec','Lipiec','Sierpień','Wrzesień','Październik','Listopad','Grudzień'];
function easter(y){const a=y%19,b=Math.floor(y/100),c=y%100,d=Math.floor(b/4),e=b%4,f=Math.floor((b+8)/25),g=Math.floor((b-f+1)/3),h=(19*a+b-d-g+15)%30,i=Math.floor(c/4),k=c%4,l=(32+2*e+2*i-h-k)%7,m=Math.floor((a+11*h+22*l)/451),mo=Math.floor((h+l-7*m+114)/31),da=(h+l-7*m+114)%31+1;return new Date(y,mo-1,da)}
function hAdd(t,n){return new Date(t.getFullYear(),t.getMonth(),t.getDate()+n)}
function hNth(y,m,wd,n){if(n>0){const f=new Date(y,m,1);return new Date(y,m,1+((wd-f.getDay()+7)%7)+7*(n-1))}const l=new Date(y,m+1,0);return new Date(y,m+1,0-((l.getDay()-wd+7)%7))}
function holUK(y){const e=easter(y);let ny=new Date(y,0,1);if(ny.getDay()==6)ny=new Date(y,0,3);else if(ny.getDay()==0)ny=new Date(y,0,2);
 let xm=new Date(y,11,25),bx=new Date(y,11,26);if(xm.getDay()==6||xm.getDay()==0)xm=new Date(y,11,27);if(bx.getDay()==6||bx.getDay()==0)bx=new Date(y,11,28);
 return[[ny,"New Year's Day"],[hAdd(e,-2),'Good Friday'],[hAdd(e,1),'Easter Monday'],[hNth(y,4,1,1),'Early May Bank Holiday'],[hNth(y,4,1,-1),'Spring Bank Holiday'],[hNth(y,7,1,-1),'Summer Bank Holiday'],[xm,'Christmas Day'],[bx,'Boxing Day']]}
function holPL(y){const e=easter(y);return[[new Date(y,0,1),'Nowy Rok'],[new Date(y,0,6),'Trzech Króli'],[e,'Wielkanoc'],[hAdd(e,1),'Poniedziałek Wielkanocny'],[new Date(y,4,1),'Święto Pracy'],[new Date(y,4,3),'Święto 3 Maja'],[hAdd(e,49),'Zielone Świątki'],[hAdd(e,60),'Boże Ciało'],[new Date(y,7,15),'Wniebowzięcie NMP'],[new Date(y,10,1),'Wszystkich Świętych'],[new Date(y,10,11),'Święto Niepodległości'],[new Date(y,11,24),'Wigilia'],[new Date(y,11,25),'Boże Narodzenie'],[new Date(y,11,26),'Drugi dzień Świąt']]}
let CAL={y:new Date().getFullYear(),m:new Date().getMonth(),s:null};
let HS={uk:1,pl:1,lead:3};function leadV(){return HS.lead}function calOn(k){return k=='calUK'?!!HS.uk:!!HS.pl}
async function hsPost(o){try{await fetch('/api/settings',{method:'POST',body:JSON.stringify(o)})}catch(e){m_('Nie udało się zapisać')}}
async function calSet(k,v){if(k=='calUK')HS.uk=v?1:0;else HS.pl=v?1:0;await hsPost({holUK:HS.uk,holPL:HS.pl});calDraw();draw()}
async function calLead(v){HS.lead=+v;await hsPost({holLead:HS.lead})}
async function ldh(){try{const r=await fetch('/api/settings'),q=await r.json();HS.uk=q.holUK==null?1:+q.holUK;HS.pl=q.holPL==null?1:+q.holPL;HS.lead=q.holLead==null?3:+q.holLead}catch(e){}}
let HC={};function calHols(y){const M={};HC={};const add=(L,t)=>L.forEach(x=>{const k=x[0].getMonth()+'-'+x[0].getDate();(M[k]=M[k]||[]).push(x[1]);if((HC[k]||'').indexOf(t)<0)HC[k]=(HC[k]||'')+t});if(calOn('calUK'))add(holUK(y),'u');if(calOn('calPL'))add(holPL(y),'p');return M}
const KC=['#ffd23f','#35d07f','#ff6fb5','#b07cff','#ff9f1a','#19d3c5','#ff8a5c','#cfe0ff'];function calCol(code,own){return code=='up'||code=='pu'?'background:linear-gradient(135deg,#2f6fff 50%,#e0314b 50%);color:#fff;font-weight:700':code=='u'?'background:#2f6fff;color:#fff;font-weight:700':code=='p'?'background:#e0314b;color:#fff;font-weight:700':own?'background:'+own+';color:#000;font-weight:700':''}
function calDraw(){const b=document.getElementById('cal');if(!b)return;const y=CAL.y,m=CAL.m,H=calHols(y),L=calList(),f=new Date(y,m,1),off=(f.getDay()+6)%7,dim=new Date(y,m+1,0).getDate(),td=new Date();
 let h='<div class=calh><button onclick="calGo(-1)">‹</button><select onchange="CAL.m=+this.value;calDraw()">'+CALM.map((n,i)=>`<option value=${i}${i==m?' selected':''}>${n}</option>`).join('')+'</select><select onchange="CAL.y=+this.value;calDraw()">'+[...Array(12).keys()].map(i=>td.getFullYear()-1+i).map(v=>`<option${v==y?' selected':''}>${v}</option>`).join('')+'</select><button onclick="calGo(1)">›</button></div><div class=calg>'+['Pn','Wt','Śr','Cz','Pt','So','Nd'].map(d=>`<b>${d}</b>`).join('');
 for(let i=0;i<off;i++)h+='<i></i>';
 const HNM=new Set(holUK(2026).concat(holPL(2026)).map(x=>x[1]));for(let d=1;d<=dim;d++){const hn=H[m+'-'+d],has=L.some(r=>r.d==d&&r.m==m+1&&(!r.y||r.y==y)),oe=L.find(r=>r.d==d&&r.m==m+1&&(!r.y||r.y==y)&&!(r.ic==4&&HNM.has(r.t))),own=oe?KC[oe.kd?7:(oe.ic==null?7:oe.ic)]:'',cst=calCol(HC[m+'-'+d]||'',own),sel=CAL.s&&CAL.s[0]==y&&CAL.s[1]==m&&CAL.s[2]==d,tdy=td.getFullYear()==y&&td.getMonth()==m&&td.getDate()==d;
  h+=`<button class="calc${sel?' sel':''}${tdy?' td':''}${hn?' hol':''}" ${cst&&!sel?'style="'+cst+'"':''} ${hn?'title="'+hn.join(', ')+'"':''} onclick="calPick(${d})">${d}${has?'<u style="background:'+(own||'#35d07f')+'"></u>':''}</button>`}
 h+='</div><div class=calt style="color:#9fb3d6"><span><i style="display:inline-block;width:10px;height:10px;border-radius:3px;background:#ffd23f"></i> urodziny</span><span><i style="display:inline-block;width:10px;height:10px;border-radius:3px;background:#35d07f"></i> spotkania</span><span><i style="display:inline-block;width:10px;height:10px;border-radius:3px;background:#ff6fb5"></i> wizyty</span><span><i style="display:inline-block;width:10px;height:10px;border-radius:3px;background:#b07cff"></i> rocznice</span><span><i style="display:inline-block;width:10px;height:10px;border-radius:3px;background:#ff9f1a"></i> święta własne</span><span><i style="display:inline-block;width:10px;height:10px;border-radius:3px;background:#19d3c5"></i> zadania</span><span><i style="display:inline-block;width:10px;height:10px;border-radius:3px;background:#ff8a5c"></i> prezenty</span><span><i style="display:inline-block;width:10px;height:10px;border-radius:3px;background:#cfe0ff"></i> inne</span><span>🟦 święta UK</span><span>🟥 święta PL</span></div>';const ks=Object.keys(H).filter(k=>k.split('-')[0]==m).sort((a,c)=>a.split('-')[1]-c.split('-')[1]);
 if(ks.length)h+='<div class=calt>'+ks.map(k=>'<span><b>'+k.split('-')[1]+'</b> '+H[k].join(', ')+'</span>').join('')+'</div>';
 h+=`<div class=calo><label><input type=checkbox ${calOn('calUK')?'checked':''} onchange="calSet('calUK',this.checked)"> 🇬🇧 Święta UK (bank holidays)</label><label><input type=checkbox ${calOn('calPL')?'checked':''} onchange="calSet('calPL',this.checked)"> 🇵🇱 Święta polskie</label></div><div class=calo><span>Przypominaj o świętach na ekranie radia</span><select onchange="calLead(this.value)">${[[0,'tylko w dniu'],[1,'1 dzień wcześniej'],[2,'2 dni wcześniej'],[3,'3 dni wcześniej'],[7,'7 dni wcześniej'],[14,'14 dni wcześniej']].map(x=>`<option value=${x[0]}${x[0]==leadV()?' selected':''}>${x[1]}</option>`).join('')}</select></div><div class=calt style="color:#9fb3d6">Święta radio liczy samo – nie trzeba ich dodawać ani usuwać. Włącz lub wyłącz całą grupę.</div>`;
 b.innerHTML=h}
function calGo(n){CAL.m+=n;if(CAL.m<0){CAL.m=11;CAL.y--}if(CAL.m>11){CAL.m=0;CAL.y++}calDraw()}
function calPick(d){CAL.s=[CAL.y,CAL.m,d];calDraw();calPicked(CAL.y,CAL.m+1,d)}


const calList=()=>L,calPicked=(y,m,d)=>{$('d').value=y+'-'+String(m).padStart(2,'0')+'-'+String(d).padStart(2,'0')};function dch(){const p=$('d').value.split('-').map(Number);if(p[0]){CAL.y=p[0];CAL.m=p[1]-1;CAL.s=[p[0],p[1]-1,p[2]];calDraw()}}
function m_(t){$('m').textContent=t}
const I=[['🎂','Urodziny'],['🤝','Spotkanie'],['🩺','Wizyta'],['💍','Rocznica'],['🎉','Święto'],['✅','Zadanie'],['🎁','Prezent'],['⭐','Inne']],MN=['sty','lut','mar','kwi','maj','cze','lip','sie','wrz','paź','lis','gru'];let k=0,L=[],ed=-1;const $=i=>document.getElementById(i);
let kd=0;const KD=[['⏰','Przypomnienie'],['⏳','Odliczanie do daty'],['📅','Dni od daty']];
function sk(i){kd=i;$('kb').innerHTML=KD.map((x,j)=>'<button class="'+(j==i?'on':'')+'" onclick="sk('+j+')">'+x[0]+'<span>'+x[1]+'</span></button>').join('');$('icw').style.display=i?'none':'';$('rmw').style.display=i?'none':'';$('aww').style.display=i==1?'flex':'none';$('yw').style.display=i==2?'none':'flex';if(i)$('y').checked=false;if(!i&&ed<0)pk(0)}
async function tg(i){const r=L[i];if(!r)return;if(r.off)delete r.off;else r.off=1;try{if(!await sv())throw 0}catch(e){$('m').textContent='Nie udało się zapisać';await ld();return}draw()}
function dr(){$('ic').innerHTML=I.map((x,i)=>'<button class="'+(i==k?'on':'')+'" onclick="pk('+i+')">'+x[0]+'<span>'+x[1]+'</span></button>').join('')}
function pk(i){k=i;$('y').checked=i==0||i==3;try{const v=localStorage.getItem('rl'+i);$('l').value=v==null?'-1':v}catch(e){$('l').value='-1'}dr()}
function dd(n){const x=new Date(Date.now()+n*864e5);$('d').value=x.getFullYear()+'-'+String(x.getMonth()+1).padStart(2,'0')+'-'+String(x.getDate()).padStart(2,'0');dch()}
function inn(r){const n=new Date(),t0=new Date(n.getFullYear(),n.getMonth(),n.getDate());if(r.kd==2){const q=Math.round((t0-new Date(r.y,r.m-1,r.d))/864e5);return [9999+q,'od '+q+(q==1?' dzień':' dni'),'#9fb3d6']}let d=r.y?new Date(r.y,r.m-1,r.d):new Date(n.getFullYear(),r.m-1,r.d);if(!r.y&&d<t0)d=new Date(n.getFullYear()+1,r.m-1,r.d);const q=Math.round((d-t0)/864e5);return q<0?[q,'minęło','#ff8a8a']:q==0?[q,'dziś','#35d07f']:q==1?[q,'jutro','#35d07f']:[q,'za '+q+' dni',q<=7?'#ffb35c':'#9fb3d6']}
function esc(s){return String(s).replace(/&/g,'&amp;').replace(/</g,'&lt;')}
let TB=0;const HU=new Set(holUK(2026).map(x=>x[1])),HP=new Set(holPL(2026).map(x=>x[1]));
function hk(r){return r.hol||0}
function hols(k){const t=new Date(),t0=new Date(t.getFullYear(),t.getMonth(),t.getDate()),A=[];for(const y of [t.getFullYear(),t.getFullYear()+1])(k==1?holUK(y):holPL(y)).forEach(x=>{if(x[0]>=t0&&x[0]<hAdd(t0,366)){const r={d:x[0].getDate(),m:x[0].getMonth()+1,y:x[0].getFullYear(),t:x[1],ic:4,hol:k};A.push([-1,r,inn(r)])}});return A}
function stab(i){TB=i;draw()}
let GO={i0:1};function gt(k){GO[k]=!GO[k];draw()}
function itm(x){const r=x[1],q=x[2],t=r.kd?KD[r.kd]:I[r.ic==null?7:r.ic],fl=hk(r)==1?'🇬🇧':hk(r)==2?'🇵🇱':t[0];if(r.hol)return '<div class=it><span style="font-size:22px">'+fl+'</span><div class=tx><b>'+esc(r.t)+'</b><small>Święto · '+r.d+' '+MN[r.m-1]+' '+r.y+'</small></div><span class=dn style="color:'+q[2]+'">'+q[1]+'</span></div>';return '<div class=it'+(r.off?' style="opacity:.45"':'')+'><span style="font-size:22px">'+fl+'</span><div class=tx><b>'+esc(r.t)+'</b><small>'+t[1]+' · '+r.d+' '+MN[r.m-1]+(r.y?' '+r.y:' (co roku)')+(r.h!=null&&r.h>=0?' · czyta '+String(r.h).padStart(2,'0')+':'+String(r.mi||0).padStart(2,'0'):'')+(r.l>0?' · od '+r.l+' dni':'')+'</small></div><span class=dn style="color:'+q[2]+'">'+q[1]+'</span><button onclick="tg('+x[0]+')" title="Włącz / wyłącz">'+(r.off?'⚪':'🟢')+'</button><button onclick="ei('+x[0]+')">✏️</button><button onclick="di('+x[0]+')" title="Usuń">🗑</button></div>'}
function grp(k,title,arr){const o=!!GO[k],n=arr[0]&&arr[0][2][0]<9999?arr[0][2][1]:'';return '<button class=gh onclick="gt(\''+k+'\')"><span>'+title+' <b>('+arr.length+')</b></span><em>'+(o?'':n)+'</em><span>'+(o?'▲':'▼')+'</span></button>'+(o?'<div class=gb>'+arr.map(itm).join('')+'</div>':'')}
function draw(){setTimeout(calDraw,0);$('tb').innerHTML=[['📋 Lista'],['📆 Rok']].map((x,i)=>'<button class="'+((i?TB==3:TB!=3)?'on':'')+'" onclick="stab('+(i?3:0)+')">'+x[0]+'</button>').join('');
if(TB==3){$('ls').innerHTML=yrHtml();return}
const o=L.map((r,i)=>[i,r,inn(r)]).sort((a,b)=>a[2][0]-b[2][0]),G={},hl=[];o.forEach(x=>{const r=x[1],key=r.kd?'k'+r.kd:'i'+(r.ic==null?7:r.ic);(G[key]=G[key]||[]).push(x)});
let h='';I.forEach((t,i)=>{const a=G['i'+i];if(a)h+=grp('i'+i,t[0]+' '+t[1],a)});[1,2].forEach(j=>{const a=G['k'+j];if(a)h+=grp('k'+j,KD[j][0]+' '+KD[j][1],a)});if(HS.uk)h+=grp('hu','🇬🇧 Święta UK',hols(1));if(HS.pl)h+=grp('hp','🇵🇱 Święta PL',hols(2));
$('ls').innerHTML=h||'<small>Brak wpisów. Dodaj pierwsze poniżej.</small>'}
function yrHtml(){const y=CAL.y,td=new Date();let h='<div class=yh><button onclick="CAL.y--;draw()">‹</button><b>'+y+'</b><button onclick="CAL.y++;draw()">›</button></div><div class=yleg>🟩 moje · 🟦 święta UK · 🟥 święta PL · kliknij dzień: edytuje wpis albo ustawia datę nowego</div><div class=yr>';
const M={},HM={};L.forEach((r,i)=>{if(r.y&&r.y!=y)return;if(r.kd==2)return;const k=r.m+'-'+r.d;(M[k]=M[k]||[]).push(i)});if(HS.uk)holUK(y).forEach(x=>HM[(x[0].getMonth()+1)+'-'+x[0].getDate()]='u');if(HS.pl)holPL(y).forEach(x=>{const k=(x[0].getMonth()+1)+'-'+x[0].getDate();if(!HM[k])HM[k]='p'});
for(let m=0;m<12;m++){const off=(new Date(y,m,1).getDay()+6)%7,dim=new Date(y,m+1,0).getDate();h+='<div class=ym><h3>'+CALM[m]+'</h3><div class=yg>';for(let i=0;i<off;i++)h+='<i></i>';
 for(let d=1;d<=dim;d++){const ix=M[(m+1)+'-'+d],c=ix?(hk(L[ix[0]])==1?'u':hk(L[ix[0]])==2?'p':'m'):(HM[(m+1)+'-'+d]||''),t=td.getFullYear()==y&&td.getMonth()==m&&td.getDate()==d;h+='<i class="'+c+(t?' t':'')+'" onclick="yrPick('+m+','+d+')">'+d+'</i>'}
 h+='</div></div>'}return h+'</div>'}
function yrPick(m,d){const y=CAL.y,ix=L.findIndex(r=>r.m==m+1&&r.d==d&&(!r.y||r.y==y)&&r.kd!=2);if(ix>=0){TB=0;ei(ix)}else{nw();fopen();calPicked(y,m+1,d);dch();$('ft').scrollIntoView({behavior:'smooth'})}}
async function delEd(){if(ed>=0&&await di(ed))nw()}
async function ld(){try{L=await(await fetch('/api/rem')).json();if(!Array.isArray(L))L=[]}catch(e){L=[];$('m').textContent='Brak połączenia z radiem'}draw()}
async function sv(){const r=await fetch('/api/rem',{method:'POST',body:JSON.stringify(L)});return r.ok}
function ei(i){const r=L[i];fopen();ed=i;k=r.ic==null?7:r.ic;sk(r.kd||0);$('aw').checked=!!r.aw;$('t').value=r.t;$('d').value=(r.y||new Date().getFullYear())+'-'+String(r.m).padStart(2,'0')+'-'+String(r.d).padStart(2,'0');$('y').checked=!r.y;$('h').value=r.h!=null&&r.h>=0?String(r.h).padStart(2,'0')+':'+String(r.mi||0).padStart(2,'0'):'';$('l').value=r.l!=null?r.l:-1;dr();dch();$('go').textContent='Zapisz zmiany';$('cn').style.display='block';$('dl').style.display='block';$('ft').textContent='Edycja przypomnienia';$('ft').scrollIntoView({behavior:'smooth'})}
function fopen(){$('fw').scrollIntoView({behavior:'smooth'})}function fhide(){}function nw(){fhide();ed=-1;sk(0);$('t').value='';$('h').value='';$('go').textContent='Dodaj';$('cn').style.display='none';$('dl').style.display='none';$('ft').textContent='Nowe przypomnienie';pk(0);dd(0)}
async function di(i){if(!confirm('Usunąć „'+L[i].t+'”?'))return;L.splice(i,1);try{if(!await sv())throw 0;$('m').textContent='🗑 Usunięto'}catch(e){$('m').textContent='Nie udało się usunąć';await ld();return}draw();return true}
async function add(){const t=$('t').value.trim(),d=$('d').value,m=$('m');if(!t||!d){m.textContent='Wpisz opis i datę';return}
const p=d.split('-').map(Number),h=$('h').value;await ld();if(kd==2){const dt=new Date(p[0],p[1]-1,p[2]);if(dt>new Date()){m.textContent='Dla „Dni od daty” data musi być z przeszłości';return}}const o={d:p[2],m:p[1],t:t,ic:kd?7:k};if(kd){o.kd=kd;if(kd==1&&$('aw').checked)o.aw=1;if(kd==2||!$('y').checked)o.y=p[0]}else{const ll=+$('l').value;if(ll>=0)o.l=ll;try{localStorage.setItem('rl'+k,ll)}catch(e){}if(!$('y').checked)o.y=p[0];if(h){o.h=+h.split(':')[0];const hm=+h.split(':')[1]||0;if(hm>0)o.mi=hm}}if(ed>=0&&L[ed]&&L[ed].off)o.off=1;
if(ed>=0&&ed<L.length)L[ed]=o;else{if(L.length>=30){m.textContent='Maksymalnie 30 wpisów';return}L.push(o)}
try{if(!await sv())throw 0;m.textContent=ed>=0?'✅ Zapisano zmiany':'✅ Dodano';nw()}catch(e){m.textContent='Radio nie przyjęło zapisu'}draw()}
sk(0);pk(0);dd(0);ldh().then(ld).then(calDraw);document.addEventListener('visibilitychange',()=>{if(!document.hidden&&ed<0)ldh().then(ld).then(calDraw)});
</script></body></html>)rawliteral";
static const char PHOTO_HTML[] PROGMEM = R"rawliteral(<!doctype html><html lang=pl><head><meta charset=utf-8><meta name=viewport content="width=device-width,initial-scale=1"><title>Zdjęcia – DarkNeon V2</title><style>
body{margin:0;background:#050c1e;color:#eaf6ff;font:16px system-ui,sans-serif;padding:14px;max-width:520px;margin:auto}h1{margin:0 0 8px;font-size:20px;color:#ffb35c}h2{font-size:17px;color:#8fd8ff;margin:2px 0 4px}small{color:#9fb3d6}
button{font:inherit}.ad{width:100%;font-size:16px;padding:11px;border-radius:12px;border:0;background:linear-gradient(90deg,#ff9f1a,#19b8ff);color:#000;font-weight:800;margin:6px 0}.ad:disabled{background:#16233f;color:#6b7da3}
.g{display:flex;gap:8px;overflow-x:auto;padding-bottom:4px}.t{flex:0 0 108px;position:relative}.t canvas{width:108px;height:108px;border-radius:10px;display:block;border:2px solid #1c3a66}.t button{position:absolute;top:3px;font-size:14px;background:#0d2a44;border:1px solid #19b8ff;border-radius:8px;padding:3px 6px;color:#fff}.t .rp{left:3px}.t .pn{top:auto;bottom:3px;right:3px;left:auto;background:#0d1a33;border-color:#ffd23f;font-size:15px}.t .pn.on{background:#ffd23f;color:#000}.t .dl{right:3px;background:#3a1020;border-color:#a33}
.box{border:1px solid #1c3a66;border-radius:14px;padding:8px 10px;margin-bottom:10px;background:#0a1630}.pg{border-top:1px solid #1c3a66;padding:6px 0}.pg:first-of-type{border:0}.ph{display:flex;justify-content:space-between;margin-bottom:6px}.ph b{color:#ffb35c}.ph span{color:#9fb3d6;font-size:13px}.off .ph b{color:#6b7da3}.off .ph span{color:#e0a060}#pv{display:none;width:160px;height:160px;margin:8px auto;border-radius:12px;border:2px solid #ff9f1a}</style></head><body><h1>📷 Zdjęcia – DarkNeon V2 by Haczek</h1>
<input type=file id=f accept="image/*" style="display:none" onchange="up(this.files[0]);this.value=''">
<div class=box><h2>🏠 Zdjęcia strony głównej</h2><small>Wspólna pula – pokazuje się tam, gdzie w panelu wstawisz „Zdjęcia strony głównej”.</small><div id=cnt></div><button class=ad onclick="addH()">➕ Dodaj zdjęcie</button><canvas id=pv width=160 height=160></canvas><div class=g id=gh></div></div>
<div class=box><h2>🖼 Zdjęcia własne stron</h2><small>Każda strona ma swoje zdjęcia – nie zmieniają strony głównej ani innych stron. ☆ przypina zdjęcie (zatrzymuje pokaz slajdów), 🔄 zamienia, 🗑 usuwa.</small><div id=pgs></div></div><p id=m style="color:#ffb35c"></p>
<script>
const $=i=>document.getElementById(i);let PH={ids:[],max:12},PC={},PQ={},SC={el:[]},ACT='H',REP=0;
function draw(cv,b){const x=cv.getContext('2d'),S=160,u=new Uint16Array(b),im=x.createImageData(S,S);for(let i=0;i<S*S;i++){const v=u[i];im.data[i*4]=((v>>11)&31)*255/31;im.data[i*4+1]=((v>>5)&63)*255/63;im.data[i*4+2]=(v&31)*255/31;im.data[i*4+3]=255}x.putImageData(im,0,0)}
async function th(id,cv){try{if(!PC[id]){const r=await fetch('/api/photo?id='+id+'&t='+Date.now());if(!r.ok)return;PC[id]=await r.arrayBuffer()}if(PC[id].byteLength==51200)draw(cv,PC[id])}catch(e){}}
let PTQ=Promise.resolve();function pth(id,cv){PTQ=PTQ.then(()=>pth0(id,cv)).catch(()=>{})}   // miniatury pobierane po kolei (radio obsluguje jedno zapytanie naraz - muzyka ma pierwszenstwo)
async function pth0(id,cv){try{if(!PQ[id]){const r=await fetch('/api/cpic?id='+id+'&t='+Date.now());if(!r.ok)return;PQ[id]=await r.arrayBuffer()}const b=PQ[id],u8=new Uint8Array(b,0,2);if(u8[0]==0xFF&&u8[1]==0xD8){const I=new Image();I.onload=()=>{const x=cv.getContext('2d'),k=Math.max(160/I.width,160/I.height);x.fillStyle='#000';x.fillRect(0,0,160,160);x.drawImage(I,(160-I.width*k)/2,(160-I.height*k)/2,I.width*k,I.height*k)};I.src=URL.createObjectURL(new Blob([b],{type:'image/jpeg'}));return}const h=new Uint16Array(b.slice(0,4)),W=h[0],H=h[1],u=new Uint16Array(b.slice(4)),c=document.createElement('canvas');c.width=W;c.height=H;const x=c.getContext('2d'),im=x.createImageData(W,H);for(let i=0;i<W*H;i++){const v=u[i];im.data[i*4]=((v>>11)&31)*255/31;im.data[i*4+1]=((v>>5)&63)*255/63;im.data[i*4+2]=(v&31)*255/31;im.data[i*4+3]=255}x.putImageData(im,0,0);const y=cv.getContext('2d'),k=Math.max(160/W,160/H);y.fillStyle='#000';y.fillRect(0,0,160,160);y.drawImage(c,(160-W*k)/2,(160-H*k)/2,W*k,H*k)}catch(e){}}
function sdn(im,sx,sy,sw,sh,W,H){let src=im,cx=sx,cy=sy,cw=sw,ch=sh;while(cw/2>=W&&ch/2>=H){const t=document.createElement('canvas');t.width=Math.ceil(cw/2);t.height=Math.ceil(ch/2);const y=t.getContext('2d');y.imageSmoothingEnabled=true;y.imageSmoothingQuality='high';y.drawImage(src,cx,cy,cw,ch,0,0,t.width,t.height);src=t;cx=cy=0;cw=t.width;ch=t.height}const o=document.createElement('canvas');o.width=W;o.height=H;const z=o.getContext('2d');z.fillStyle='#000';z.fillRect(0,0,W,H);z.imageSmoothingEnabled=true;z.imageSmoothingQuality='high';z.drawImage(src,cx,cy,cw,ch,0,0,W,H);return o}
function wids(e){return (e.ids&&e.ids.length)?e.ids:[e.id]}
async function load(){try{const r=await fetch('/api/photos');if(!r.ok)throw 0;PH=await r.json()}catch(e){$('cnt').innerHTML='<small>Brak połączenia z radiem</small>';return}
 try{const r=await fetch('/api/scr');SC=await r.json();if(!Array.isArray(SC.el))SC.el=[]}catch(e){SC={el:[]}}show()}
function tile(id,pool,owner){const d=document.createElement('div');d.className='t';const cv=document.createElement('canvas');cv.width=cv.height=160;const rp=document.createElement('button');rp.className='rp';rp.textContent='🔄';rp.onclick=()=>{ACT=owner;REP=id;$('f').click()};const b=document.createElement('button');b.className='dl';b.textContent='🗑';b.onclick=()=>del(owner,id);const e0=owner=='H'?null:SC.el[owner],pinned=owner=='H'?PH.sel==id:(e0&&e0.fv==id),sb=document.createElement('button');sb.className='pn'+(pinned?' on':'');sb.textContent=pinned?'★':'☆';sb.title=pinned?'Odepnij – pokaz slajdów rusza dalej':'Przypnij to zdjęcie – pokaz slajdów zatrzymany';sb.onclick=()=>pin(owner,id,pinned);d.appendChild(cv);d.appendChild(rp);d.appendChild(b);d.appendChild(sb);if(pool)th(id,cv);else pth(id,cv);return d}
function show(){$('cnt').innerHTML='<small>Zdjęć: '+PH.ids.length+' / '+PH.max+'</small>';const gh=$('gh');gh.innerHTML='';PH.ids.forEach(id=>gh.appendChild(tile(id,true,'H')));
 const np=Math.max(1,+SC.pages||1),box=$('pgs');box.innerHTML='';
 for(let p=1;p<=Math.max(np,6);p++){if(p>np&&(p!=6||!SC.el.some(e=>e.t=='pic'&&e.pg==6)))continue;const L=SC.el.map((e,i)=>[e,i]).filter(x=>x[0].t=='pic'&&(x[0].pg||1)==p);
  if(!L.length){const d=document.createElement('div');d.className='pg off';d.innerHTML='<div class=ph><b>Strona '+p+(p==6?' (kreator)':'')+'</b><span>brak okna – dodaj „Własne zdjęcie” w panelu</span></div><button class=ad disabled>➕ Dodaj</button>';box.appendChild(d);continue}
  L.forEach((x,n)=>{const e=x[0],ids=wids(e),d=document.createElement('div');d.className='pg';const nm=(p==6?'🛠 Kreator':'Strona '+p)+(L.length>1?' · okno '+(n+1):'')+(e.bgp?' (tło)':'');d.innerHTML='<div class=ph><b>'+nm+'</b><span>'+ids.length+' / 10 zdj.</span></div>';const g=document.createElement('div');g.className='g';ids.forEach(id=>g.appendChild(tile(id,false,x[1])));d.appendChild(g);const ab=document.createElement('button');ab.className='ad';ab.textContent='➕ Dodaj '+(p==6?'do kreatora':'do strony '+p);ab.onclick=()=>addP(x[1]);d.appendChild(ab);box.appendChild(d)})}}
function addH(){if(PH.ids.length>=PH.max){$('m').textContent='Limit '+PH.max+' zdjęć – usuń albo zamień któreś 🔄';return}ACT='H';REP=0;$('f').click()}
function addP(i){const e=SC.el[i];if(e&&wids(e).length>=10){$('m').textContent='Maksymalnie 10 zdjęć w jednym oknie';return}ACT=i;REP=0;$('f').click()}
function up(f){if(!f)return;if(ACT=='H')poolUp(f);else pageUp(f)}
async function poolUp(f){const rep=REP;REP=0;$('m').textContent='Przetwarzam…';try{const img=await createImageBitmap(f),S=160,s0=Math.min(img.width,img.height),c=sdn(img,(img.width-s0)/2,(img.height-s0)/2,s0,s0,S,S),d=c.getContext('2d').getImageData(0,0,S,S).data,o=new Uint16Array(S*S);for(let i=0;i<S*S;i++)o[i]=((d[i*4]&0xF8)<<8)|((d[i*4+1]&0xFC)<<3)|(d[i*4+2]>>3);
 const pv=$('pv');pv.style.display='block';pv.getContext('2d').drawImage(c,0,0);const ids0=PH.ids.slice();let delFirst=false;if(rep&&ids0.length>=PH.max){const q=await fetch('/api/photo/del?id='+rep,{method:'POST'});if(!q.ok)throw new Error('nie można zamienić');delFirst=true}
 const fd=new FormData();fd.append('f',new Blob([o.buffer]),'photo.bin');const r=await fetch('/api/photo',{method:'POST',body:fd});if(!r.ok)throw new Error(await r.text());const nid=(await r.json()).id;
 if(rep){if(!delFirst)await fetch('/api/photo/del?id='+rep,{method:'POST'});const ix=ids0.indexOf(rep),n=ids0.filter(i=>i!=rep);n.splice(ix<0?n.length:ix,0,nid);await fetch('/api/photos',{method:'POST',body:JSON.stringify({ids:n})});delete PC[rep]}
 $('m').textContent=rep?'✅ Zdjęcie zamienione':'✅ Zdjęcie dodane';pv.style.display='none'}catch(e){$('m').textContent='Błąd: '+(e.message||'nie można odczytać zdjęcia')}load()}
async function pin(owner,id,was){try{if(owner=='H'){const r=await fetch('/api/photos',{method:'POST',body:JSON.stringify({sel:was?0:id})});if(!r.ok)throw 0}else{const e=SC.el[owner];if(!e)return;if(was)delete e.fv;else e.fv=id;await wsave()}$('m').textContent=was?'⭐ Odpięto – pokaz slajdów rusza dalej':'⭐ Zdjęcie przypięte – pokaz zatrzymany'}catch(er){$('m').textContent='Nie udało się zapisać'}load()}
async function wsave(){const o=Object.assign({},SC);delete o.cp;   // bez numeru strony z kreatora: radio zostaje na swojej stronie
 const r=await fetch('/api/scr',{method:'POST',body:JSON.stringify(o)});if(!r.ok)throw new Error(await r.text())}
async function pageUp(f){const rep=REP;REP=0;$('m').textContent='Przetwarzam…';try{const e=SC.el[ACT];if(!e||e.t!='pic')throw new Error('brak okna');
 const im=await createImageBitmap(f),kk0=Math.min(1,480/im.width,320/im.height),kc=Math.max(Math.max(8,e.w||160)/im.width,Math.max(8,e.h||160)/im.height),kr=Math.min(kk0,kc),RAWOK=(Math.max(8,Math.round(im.width*kr))*Math.max(8,Math.round(im.height*kr))*2+4)<=160*1024,kk=RAWOK?kr:kk0,W=Math.max(8,Math.round(im.width*kk)),H=Math.max(8,Math.round(im.height*kk)),c=sdn(im,0,0,im.width,im.height,W,H);let jb=null;
 if(RAWOK){const d=c.getContext('2d').getImageData(0,0,W,H).data,o=new Uint16Array(2+W*H),by=[0,8,2,10,12,4,14,6,3,11,1,9,15,7,13,5];o[0]=W;o[1]=H;for(let yy=0;yy<H;yy++)for(let xx=0;xx<W;xx++){const i=yy*W+xx,t=(by[((yy&3)<<2)|(xx&3)]+.5)/16,r5=Math.min(31,(d[i*4]/8+t)|0),g6=Math.min(63,(d[i*4+1]/4+t)|0),b5=Math.min(31,(d[i*4+2]/8+t)|0);o[2+i]=(r5<<11)|(g6<<5)|b5}jb=new Blob([o.buffer])}   // zdjecie gotowe w rozmiarze okna: radio nie rozpakowuje JPEG
 else{for(let q=.8;q>=.38;q-=.06){jb=await new Promise(r=>c.toBlob(r,'image/jpeg',q));if(!jb||jb.size<=85*1024)break}}if(!jb||jb.size<100)throw new Error('nie można zapisać zdjęcia');
 let tid=rep;if(!tid){const used=new Set();SC.el.forEach(q=>{if(q.t=='pic')wids(q).forEach(k=>used.add(k))});do{tid=1+Math.floor(Math.random()*9000)}while(used.has(tid))}
 const fd=new FormData();fd.append('f',jb,'pic.bin');const r=await fetch('/api/cpic?id='+tid,{method:'POST',body:fd});if(!r.ok)throw new Error(await r.text());
 if(!rep){e.ids=wids(e).concat(tid);e.id=e.ids[0];e.pv=e.ids.length-1;await wsave()}delete PQ[tid];$('m').textContent=rep?'✅ Zdjęcie zamienione':'✅ Zdjęcie dodane'}catch(er){$('m').textContent='Błąd: '+(er.message||'?')}load()}
async function del(owner,id){if(owner=='H'){if(!confirm('Usunąć to zdjęcie z radia?'))return;try{const r=await fetch('/api/photo/del?id='+id,{method:'POST'});if(!r.ok)throw 0;delete PC[id];$('m').textContent='🗑 Usunięto'}catch(e){$('m').textContent='Nie udało się usunąć'}load();return}
 const e=SC.el[owner];if(!e)return;const L=wids(e);if(L.length<2){$('m').textContent='To jedyne zdjęcie w oknie – dodaj najpierw inne albo zamień je 🔄';return}if(!confirm('Usunąć to zdjęcie z tej strony?'))return;e.ids=L.filter(i=>i!=id);if(e.fv==id)delete e.fv;e.id=e.ids[0];e.pv=0;try{await wsave();$('m').textContent='🗑 Usunięto'}catch(er){$('m').textContent='Nie udało się usunąć'}load()}
load();document.addEventListener('visibilitychange',()=>{if(!document.hidden){PQ={};PC={};load()}});   // po powrocie na strone miniatury pobierane od nowa (zdjecia dodane na komputerze)
</script></body></html>)rawliteral";
static const char RADIO_HTML[] PROGMEM = R"rawliteral(<!doctype html><html lang=pl><head><meta charset=utf-8><meta name=viewport content="width=device-width,initial-scale=1"><title>Radio – DarkNeon V2</title><link rel=stylesheet href="https://fonts.googleapis.com/css2?family=Orbitron:wght@600;800&family=Rajdhani:wght@500;700&display=swap"><style>
*{box-sizing:border-box}body{margin:0;background:#050c1e;color:#eaf6ff;font:17px system-ui,sans-serif;padding:12px;max-width:520px;margin:auto;min-height:100vh}
button,input,select{font:inherit;color:#fff;font-size:17px;padding:11px;border-radius:12px;border:2px solid #1c3a66;background:#0d1a33}
.card{background:#0a1630;border:1px solid #1c3a66;border-radius:14px;padding:10px 12px;margin-bottom:10px}
#hd{text-align:center;padding:8px 12px}#hd h1{margin:0}#hd h1 span{color:#ffb35c}#hd div{display:none}
#info{display:flex;justify-content:space-between;align-items:center;font-size:15px;color:#9fb3d6}#info small{display:inline;margin-left:6px}#info .c{color:#ffb35c;font-weight:700}
#vc{text-align:center}#vin{width:96px;height:96px;margin:0 auto 6px;border-radius:50%;border:6px solid transparent;background:radial-gradient(circle,#0a1630 0 34%,#12233f 35% 100%) padding-box,linear-gradient(90deg,#ffc27a,#8fd8ff) border-box;position:relative}#vin:after{content:"";position:absolute;left:50%;top:50%;width:30px;height:30px;margin:-15px;border-radius:50%;border:3px solid #ffc27a}#vin.spin{animation:sp 6s linear infinite}@keyframes sp{to{transform:rotate(360deg)}}
#sn{font-size:19px;color:#ffb35c;font-weight:700;display:block}#ti{color:#8fd8ff;display:block;min-height:22px}
#pl{display:flex;align-items:center;gap:8px}#pl .tx{flex:1;min-width:0}#sn2{font-weight:700;display:block;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}#ti2{color:#9fb3d6;font-size:14px;display:block;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
.ctl{border:2px solid #1c3a66;background:#0d1a33;font-size:22px;padding:8px 12px}#pp{width:64px;height:64px;border-radius:50%;background:linear-gradient(90deg,#ffc27a,#8fd8ff);color:#000;font-size:26px;border:0}
.tabs{display:grid;grid-template-columns:repeat(3,1fr);gap:8px;margin-bottom:10px}.tabs button{padding:11px 2px;font-size:15px;font-weight:700;color:#cfe0ff}.tabs button.on{background:linear-gradient(90deg,#ffc27a,#8fd8ff);color:#000;border-color:#000}
#vr{display:flex;align-items:center;gap:10px;padding:2px 4px 12px}#vr button{background:none;border:0;font-size:22px;padding:0}#vol{flex:1;padding:0;border:0;background:none}
.sec{display:none}h2{font-size:17px;color:#8fd8ff;margin:2px 0 8px}small{color:#9fb3d6}
#ls,#rs{max-height:calc(100vh - 470px);min-height:240px;overflow-y:auto}.sl{display:flex;align-items:center;gap:10px;margin:8px 0}.sl span{width:72px;font-size:14px;color:#9fb3d6}.sl input{flex:1;padding:0;border:0;background:none}.sl b{width:30px;text-align:right}
.st{display:flex;align-items:center;gap:10px;padding:6px 0;border-bottom:1px solid #1c3a66}.st canvas{width:42px;height:42px;border-radius:50%;background:#0d1a33;flex:none}.st .tx{flex:1;min-width:0;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}.st.on .tx{color:#35d07f;font-weight:700}.st button{padding:7px 10px;font-size:15px}
.pri{background:linear-gradient(90deg,#ffc27a,#8fd8ff)!important;color:#000!important;font-weight:800;border:0!important}input:not([type]){width:100%}#m{color:#ffb35c;margin:4px 6px}

#vin{display:none}#vc{padding:14px 10px}#sn{font:800 26px 'Orbitron',system-ui,sans-serif;letter-spacing:1px;color:#ff9f1a;text-shadow:0 0 14px rgba(255,159,26,.55)}#ti{font:700 17px 'Orbitron',system-ui,sans-serif;color:#22d8ff;text-shadow:0 0 10px rgba(34,216,255,.45);margin-top:6px}
.st canvas,#t_st h2+small+div+input+h2~button:nth-of-type(1){display:none!important}
.tabs{grid-template-columns:repeat(3,1fr)!important}.st{padding:10px 0}

body{background:radial-gradient(ellipse at top,#0b1a33,#030812 75%)!important}
.card{background:linear-gradient(160deg,#0a1a30,#050c1c)!important;border:2px solid transparent!important;background:linear-gradient(160deg,#0a1a30,#050c1c) padding-box,linear-gradient(90deg,#c9801a,#1a78b8) border-box!important;border-radius:18px!important}
#hd h1{font:800 20px 'Orbitron',system-ui,sans-serif!important;color:#19b8ff!important;text-shadow:0 0 12px rgba(25,184,255,.55);letter-spacing:2px}
h2{font:800 17px 'Orbitron',system-ui,sans-serif!important;color:#19b8ff!important;text-shadow:0 0 12px rgba(25,184,255,.55);letter-spacing:2px;margin-bottom:10px!important}
#info{color:#9fb3d6}#info .c{color:#ff9f1a;letter-spacing:2px;font-weight:800}
.st{border:2px solid transparent;background:linear-gradient(#050c1c,#050c1c) padding-box,linear-gradient(90deg,#c9801a,#1a78b8) border-box;border-radius:16px;padding:12px 14px!important;margin-bottom:8px;color:#8d9bb8;font-size:18px}
.st.on{background:linear-gradient(#0f3550,#0c2a44) padding-box,linear-gradient(90deg,#ff9f1a,#19b8ff) border-box;box-shadow:0 0 12px rgba(25,184,255,.35)}.st.on .tx{color:#fff!important;font-weight:800!important}.st.on:after{content:"● LIVE";color:#ff9f1a;font:800 13px 'Orbitron',system-ui,sans-serif;letter-spacing:1px;order:3}
.st button{background:none!important;border:0!important;opacity:.6}
.tabs button{border:2px solid #1a78b8!important;background:#050c1c!important;color:#19b8ff!important;font:800 13px 'Orbitron',system-ui,sans-serif!important;letter-spacing:1px}.tabs button.on{background:linear-gradient(#0f3550,#0c2a44)!important;border-color:#ff9f1a!important;color:#fff!important}
#sn{font:800 24px 'Orbitron',system-ui,sans-serif!important}#vol{accent-color:#19b8ff}
#pl{box-shadow:0 0 18px rgba(0,0,0,.7)}.ctl{background:#050c1c!important;border:2px solid #1a78b8!important;color:#19b8ff!important}#pp{background:#ff9f1a!important;box-shadow:0 0 14px rgba(255,159,26,.6)}
.pri{background:linear-gradient(90deg,#ff9f1a,#19b8ff)!important}
.tabs,#info,#t_se{display:none!important}#t_eq h2{display:none}#eqb{width:100%;text-align:left;margin:0 0 10px;font-weight:800;color:#19b8ff;border:2px solid #1a78b8;background:#050c1c;border-radius:14px;padding:12px 14px}
</style></head><body>

<div class=card id=hd><h1>DARKNEON RADIO</h1></div>
<div class=card id=info><div>★ <span id=cnt>–</span></div><div class=c id=stt>…</div><div id=cod></div></div>
<div class="card" id=vc><div id=vin></div><b id=sn>…</b><span id=ti></span><div id=vr style="margin-top:12px"><button id=mu onclick=mt()>🔈</button><input type=range id=vol min=0 max=100 oninput=vl(this.value)><b id=vv style="width:38px;text-align:right">0</b></div>
</div>
<div class=tabs><button id=b_st onclick="tab('st')">★ STACJE</button><button id=b_eq onclick="tab('eq')">⚙ KOREKTOR</button><button id=b_se onclick="tab('se')">🔍 DODAJ</button></div>
<div class="card sec" id=t_st><h2>MOJE STACJE</h2><small>Dotknij nazwy, żeby włączyć stację. 🗑 usuwa stację (z pytaniem).</small><div id=ls><small>Wczytuję…</small></div><input type=file id=lf accept="image/*" style="display:none" onchange="lg(this.files[0]);this.value=''">
</div>
<div class="card sec" id=t_eq><h2>KOREKTOR</h2><div class=sl><span>Niskie</span><input type=range id=e0 min=-12 max=6 oninput=eqs()><b id=v0></b></div><div class=sl><span>Średnie</span><input type=range id=e1 min=-12 max=6 oninput=eqs()><b id=v1></b></div><div class=sl><span>Wysokie</span><input type=range id=e2 min=-12 max=6 oninput=eqs()><b id=v2></b></div></div>
<div class="card sec" id=t_se><h2>SZUKAJ W INTERNECIE</h2><div style="display:flex;gap:8px"><input id=q placeholder="np. RMF, Chillout, Radio Zet"><button class=pri onclick=se()>Szukaj</button></div><div id=rs></div></div>
<p id=m></p><div style="height:110px"></div><div class="card" id=pl style="position:fixed;left:50%;transform:translateX(-50%);bottom:8px;width:calc(100% - 20px);max-width:500px;z-index:5"><div class=tx><b id=sn2>…</b><span id=ti2></span></div><button class=ctl onclick=stp(-1)>⏮</button><button id=pp onclick=pp()>⏯</button><button class=ctl onclick=stp(1)>⏭</button></div>
<script>
const $=i=>document.getElementById(i);let ST=[],NOW={},SL=0;const esc=s=>String(s).replace(/&/g,'&amp;').replace(/</g,'&lt;');const mm=t=>$('m').textContent=t;
async function now(){try{const r=await fetch('/api/now');NOW=await r.json()}catch(e){return}const nm=NOW.station||'(nic nie gra)',tt=[NOW.artist,NOW.title].filter(x=>x).join(' - '),pl=!(NOW.paused||!NOW.playing);$('sn').textContent=nm;$('sn2').textContent=nm;$('ti').textContent=tt;$('ti2').textContent=tt;$('pp').textContent=pl?'⏸':'▶';$('vin').className=pl?'spin':'';const ix=ST.findIndex(s=>s.id==NOW.id);$('cnt').textContent=(ix>=0?ix+1:'–')+'/'+ST.length;$('cod').innerHTML=NOW.codec?(NOW.codec+'<small>'+(NOW.kbps||'?')+' kbps</small>'):'';$('stt').textContent=pl?'GRA':'PAUZA';if(Date.now()-SL>2500){$('vol').value=NOW.vol;$('vv').textContent=NOW.vol;[0,1,2].forEach(i=>{$('e'+i).value=NOW.eq[i];$('v'+i).textContent=NOW.eq[i]})}$('mu').style.opacity=NOW.muted?.35:1;rl()}
async function ctl(o){SL=Date.now();try{await fetch('/api/ctl',{method:'POST',body:JSON.stringify(o)})}catch(e){mm('Brak połączenia z radiem')}}
function vl(v){$('vv').textContent=v;clearTimeout(vl.t);vl.t=setTimeout(()=>ctl({vol:+v}),150)}
function eqs(){const e=[0,1,2].map(i=>+$('e'+i).value);e.forEach((v,i)=>$('v'+i).textContent=v);clearTimeout(eqs.t);eqs.t=setTimeout(()=>ctl({eq:e}),200)}
function pp(){ctl({pause:!(NOW.paused||!NOW.playing)});setTimeout(now,700)}
function mt(){ctl({mute:!NOW.muted});setTimeout(now,500)}
function play(id){fetch('/api/play?id='+id,{method:'POST'});mm('Przełączam stację…');setTimeout(now,1500)}
function stp(d){if(!ST.length)return;let i=ST.findIndex(s=>s.id==NOW.id);i=(i+d+ST.length)%ST.length;play(ST[i].id)}
async function ldst(){try{ST=await(await fetch('/api/stations')).json();if(!Array.isArray(ST))ST=[]}catch(e){ST=[];mm('Brak połączenia z radiem')}rl();now()}
function rl(){const L=$('ls');if(rl.k==JSON.stringify(ST.map(s=>[s.id,s.name,s.logo]))+NOW.id)return;rl.k=JSON.stringify(ST.map(s=>[s.id,s.name,s.logo]))+NOW.id;L.innerHTML='';ST.forEach((s,i)=>{const d=document.createElement('div');d.className='st'+(s.id==NOW.id?' on':'');const t=document.createElement('div');t.className='tx';t.textContent=s.name;t.onclick=()=>play(s.id);const db=document.createElement('button');db.textContent='🗑';db.onclick=()=>dl(i);d.appendChild(t);d.appendChild(db);L.appendChild(d);})}
let LG=-1;async function lgd(id,cv){try{const r=await fetch('/api/logo?id='+id+'&t='+Date.now());if(!r.ok)return;const b=await r.arrayBuffer();if(b.byteLength!=84*84*2)return;const u=new Uint16Array(b),x=cv.getContext('2d'),im=x.createImageData(84,84);for(let i=0;i<84*84;i++){const v=u[i];im.data[i*4]=((v>>11)&31)*255/31;im.data[i*4+1]=((v>>5)&63)*255/63;im.data[i*4+2]=(v&31)*255/31;im.data[i*4+3]=255}x.putImageData(im,0,0)}catch(e){}}
async function lblob(img){const S=84,c=document.createElement('canvas');c.width=c.height=S;const x=c.getContext('2d');x.fillStyle='#000';x.fillRect(0,0,S,S);const sc=Math.min(S/img.width,S/img.height)*0.8,w=img.width*sc,h=img.height*sc;x.save();x.beginPath();x.arc(S/2,S/2,S/2,0,7);x.clip();x.drawImage(img,(S-w)/2,(S-h)/2,w,h);x.restore();const d=x.getImageData(0,0,S,S).data,o=new Uint16Array(S*S);for(let i=0;i<S*S;i++)o[i]=((d[i*4]&0xF8)<<8)|((d[i*4+1]&0xFC)<<3)|(d[i*4+2]>>3);return new Blob([o.buffer])}
async function upl(id,b){const fd=new FormData();fd.append('f',b,'logo.bin');const r=await fetch('/api/logo?id='+id,{method:'POST',body:fd});if(!r.ok)throw 0}
async function sv(){const r=await fetch('/api/stations',{method:'POST',body:JSON.stringify(ST)});if(!r.ok)throw new Error(await r.text())}
async function lg(f){if(!f||LG<0)return;try{await upl(ST[LG].id,await lblob(await createImageBitmap(f)));ST[LG].logo=true;await sv();rl.k='';mm('✅ Logo zmienione');ldst()}catch(e){mm('Nie udało się wgrać logo')}LG=-1}
async function dl(i){if(!confirm('Usunąć stację „'+ST[i].name+'”?'))return;await ldst();const id=ST[i]&&ST[i].id;ST=ST.filter(s=>s.id!=id);try{await sv();mm('🗑 Usunięto');rl.k=''}catch(e){mm('Nie udało się usunąć');}ldst()}
async function addSt(name,url,blob){await ldst();if(ST.length>=60){mm('Za dużo stacji (max 60)');return false}const id=Math.max(0,...ST.map(s=>s.id))+1;const o={id,name:name.slice(0,40),url,col:'Stacje'};try{if(blob){await upl(id,blob);o.logo=true}ST.push(o);await sv();mm('✅ Dodano: '+name);rl.k='';ldst();return true}catch(e){ST=ST.filter(s=>s.id!=id);mm('Radio nie przyjęło stacji');return false}}
async function ad(){const n=$('nn').value.trim(),u=$('nu').value.trim();if(!n||!/^https?:\/\//i.test(u)){mm('Wpisz nazwę i adres zaczynający się od http');return}let b=null;const f=$('nl').files[0];if(f){try{b=await lblob(await createImageBitmap(f))}catch(e){}}if(await addSt(n,u,b)){$('nn').value=$('nu').value='';$('nl').value='';$('nlt').textContent=''}}
const RB=['https://de1.api.radio-browser.info','https://nl1.api.radio-browser.info','https://at1.api.radio-browser.info'];let RR=[];
async function se(){const q=$('q').value.trim();if(!q)return;$('rs').innerHTML='<small>Szukam…</small>';let r=null;for(const h of RB){try{const x=await fetch(h+'/json/stations/search?hidebroken=true&order=clickcount&reverse=true&limit=40&name='+encodeURIComponent(q));if(x.ok){r=await x.json();break}}catch(e){}}if(!r){$('rs').innerHTML='<small>Nie udało się połączyć z bazą stacji (potrzebny internet w telefonie)</small>';return}RR=r.filter(x=>!x.is_hls&&x.url_resolved);$('rs').innerHTML=RR.length?RR.map((x,i)=>'<div class=rs><div class=tx><b>'+esc(x.name.trim())+'</b><small>'+esc(x.countrycode)+' · '+esc(x.codec)+' '+(x.bitrate||'?')+' kbps</small></div><button class=pri onclick=ar('+i+')>Dodaj</button></div>').join(''):'<small>Brak wyników</small>'}
async function ar(i){const x=RR[i];await addSt(x.name.trim(),x.url_resolved,null)}
now();ldst();setInterval(now,3000);document.addEventListener('visibilitychange',()=>{if(!document.hidden){now();ldst()}});

function tab(n){if(n=='eq'){const e=$('t_eq'),o=e.style.display!='block';e.style.display=o?'block':'none';$('eqb').textContent='🎚 KOREKTOR '+(o?'▲':'▼')}}
function tab_old(n){['st','eq','se'].forEach(k=>{$('t_'+k).style.display=k==n&&$('t_'+k).style.display!='block'?'block':'none';$('b_'+k).classList.toggle('on',$('t_'+k).style.display=='block')})}
(function(){const e=$('t_eq'),b=document.createElement('button');b.id='eqb';b.textContent='🎚 KOREKTOR ▼';b.onclick=()=>tab('eq');e.parentNode.insertBefore(b,e);$('t_st').style.display='block'})();
</script></body></html>)rawliteral";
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
.card[data-sub=rt],.card[data-sub=zs]{display:none!important}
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




#lm .card{max-width:520px;width:100%;max-height:92vh;overflow:auto;margin:0}
.lmt{display:flex;gap:6px;margin:10px 0}.lmt button{flex:1;padding:8px 6px;white-space:normal}
.lmg{display:grid;grid-template-columns:repeat(auto-fill,minmax(64px,1fr));gap:8px;margin-top:8px}
.lmg img{width:100%;aspect-ratio:1;object-fit:contain;background:#000;border-radius:10px;border:1.5px solid var(--l);cursor:pointer}.lmg img:hover{border-color:var(--o)}
/* ===== v5 ===== */
:root{--cb:#070e22}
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
#s5>.card{margin:0;overflow:visible;min-height:0}.lr{overflow:visible;min-height:0;padding-right:4px}.lr>.card{margin:0 0 10px}
#lob{width:min(100%,calc((100vh - 290px)*1.5))!important;max-width:none!important}
@media(max-width:900px){header{display:block!important}.hc{margin:8px 0}.hr2{margin-top:6px;justify-self:auto}.pdisc{width:150px}.eqv{min-height:60px;flex:none;height:60px}#s5:not(.hide){display:block;overflow:visible}#lob{width:100%!important}.st2{grid-template-columns:1fr}.row{grid-template-columns:22px 44px 1fr 1fr}}
/* v6 fix: wysokosci przez flex, nie procenty */
.hg{align-items:stretch}
#pcard,#lcard,#scard{margin:0!important}#pcard{top:auto!important}#pcard:not(.x){overflow-y:auto}.pdisc{width:min(170px,21vh)!important}.eqv{min-height:50px}.pb button{padding:6px}.tone{font-size:12px}#pcard:not(.x){gap:6px}
main{display:flex;flex-direction:column}
main>section{height:auto;flex:1 1 0;min-height:0}
#sh:not(.hide){display:flex;flex-direction:column;overflow:hidden}
#sh .hg{flex:1 1 0;min-height:0;height:auto}
#s5:not(.hide){grid-template-rows:auto;align-items:start;overflow:visible}
@media(max-width:900px){main{display:block}main>section{flex:none}#sh:not(.hide){display:block}#sh .hg{display:block}}
#wmap{border-radius:14px;border:1.5px solid var(--l);overflow:hidden;background:#0a1226}@media(max-width:900px){.wg{grid-template-columns:1fr}}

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
.pw{overflow:hidden}#wmap{flex:1;min-height:220px;height:auto}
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
#cuc{width:min(100%,calc((100vh - 290px)*1.5));aspect-ratio:3/2;border-radius:0;border:1.5px solid var(--l);cursor:crosshair;touch-action:none;background:#000;display:block}
#s6 .cur{display:flex;flex-direction:column;gap:8px;min-height:0;min-width:0}
#culist{flex:0 1 150px;overflow:auto;min-height:60px}#cuprop{flex:1;overflow:auto;margin:0;min-height:0}
.cuit{display:flex;gap:6px;align-items:center;padding:4px 8px;border-radius:10px;border:1px solid var(--l);margin:3px 0;cursor:pointer;font-size:13px}.cuit.on{border-color:var(--o);background:rgba(255,159,26,.12)}
.cuit button{padding:1px 8px;font-size:12px}.pad{display:grid;grid-template-columns:repeat(3,34px);gap:3px;margin-top:3px}.pad button{padding:0!important;height:30px;font-size:14px;min-width:0}.pad i{display:block}
.calh{display:flex;gap:6px;margin-bottom:6px}.calh select{flex:1}.calh button{width:42px}.calg{display:grid;grid-template-columns:repeat(7,1fr);gap:3px}.calg b{text-align:center;font-size:12px;color:var(--m);font-weight:600}.calc{position:relative;padding:8px 0!important;font-size:15px!important;border-radius:9px!important;min-width:0}.calc.td{outline:2px solid #19b8ff}.calc.sel{background:linear-gradient(135deg,#ff9f1a,#19b8ff)!important;color:#000!important;font-weight:800}.calc.hol{color:#ffb35c;border-color:#ff9f1a!important}.calc u{position:absolute;left:50%;bottom:3px;width:5px;height:5px;margin-left:-2.5px;border-radius:50%;background:#35d07f}.calt{display:flex;flex-wrap:wrap;gap:4px 12px;font-size:12px;color:#ffb35c;margin:6px 0}.calo{display:flex;flex-wrap:wrap;gap:8px 14px;align-items:center;margin:8px 0;font-size:13px;color:var(--m)}.calo select,.calo button{width:auto!important;font-size:13px!important;padding:6px 10px!important}.calo label{display:flex;gap:6px;align-items:center;margin:0!important;color:#cfe0ff!important;font-size:13px!important}.calo input[type=checkbox]{width:20px!important;height:20px!important}
.cuit .gr{cursor:grab;color:var(--m);font-size:13px}.cuit.ms{border-color:#19b8ff;background:rgba(25,184,255,.12)}.cuit.dgo{border-color:var(--o);border-style:dashed}
.hd{display:inline-block;width:9px;height:9px;border-radius:50%;flex:none}.hd.ok{background:#35d07f}.hd.bad{background:#ff4d4d}.hm{color:#ff8a8a;font-size:11px;white-space:nowrap;overflow:hidden;text-overflow:ellipsis;max-width:46%}
.stw{display:inline-flex;align-items:center;gap:1px}.stp{padding:0 5px!important;min-width:0!important;font-size:13px!important;line-height:20px;height:26px}
.pf{display:inline-flex;flex-direction:column;font-size:11px;color:var(--m);margin:2px 4px 2px 0;gap:1px}.pf input,.pf select{font-size:13px;padding:4px 6px}
@media(max-width:900px){#s6:not(.hide){display:block;overflow:visible}#cuc{width:100%}}

/* ===== v12 motywy strony ===== */
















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

/* ===== v24: zdjecia ===== */
#pm{position:fixed;inset:0;background:rgba(2,5,14,.82);backdrop-filter:blur(6px);z-index:20;display:flex;align-items:center;justify-content:center;padding:14px}
#pm.hide{display:none}#pm .card{max-width:420px;width:100%;max-height:92vh;overflow:auto;margin:0}
#bm{position:fixed;inset:0;background:rgba(2,5,14,.82);backdrop-filter:blur(6px);z-index:20;display:flex;align-items:center;justify-content:center;padding:14px}
#bm.hide{display:none}#bm .card{max-width:560px;width:100%;max-height:92vh;overflow:auto;margin:0}
.phg{display:grid;grid-template-columns:repeat(auto-fill,minmax(104px,1fr));gap:8px}
.phg .ph{border:1.5px solid var(--l);border-radius:12px;padding:6px;text-align:center;background:rgba(255,255,255,.03)}
.phg .ph.fx{border-color:var(--o);box-shadow:0 0 10px color-mix(in srgb,var(--o) 40%,transparent)}
.phg canvas{width:92px;height:92px;border-radius:8px;background:#000;display:block;margin:0 auto 4px}
.phg .ph div{display:flex;gap:3px;justify-content:center}.phg .ph button{padding:2px 7px;font-size:12px;min-height:0}
[data-sub=ph] .f>label{display:flex;flex-direction:column;gap:3px}
#s3.wa>#subt button.tile{padding:5px 4px!important;gap:4px!important;min-width:0;justify-content:center}
#s3.wa>#subt button.tile i{font-size:14px!important}#s3.wa>#subt button.tile b{font-size:10px!important;line-height:1.1;white-space:normal;text-align:left}

/* ===== v2.30 ===== */
html[data-th=neond]{--a:#ff9f1a;--o:#19b8ff;--l:rgba(255,159,26,.3);--gd:90deg}
html[data-th=neond] body{background:radial-gradient(ellipse at 50% -10%,rgba(255,159,26,.16),transparent 60%),#070b14}
html[data-th=neond] input:focus,html[data-th=neond] select:focus{box-shadow:0 0 10px rgba(255,159,26,.35)}
*{scrollbar-width:thin;scrollbar-color:color-mix(in srgb,var(--a) 70%,transparent) transparent}
#pn{height:2.7em;overflow:hidden;display:-webkit-box;-webkit-line-clamp:2;-webkit-box-orient:vertical;word-break:break-word;line-height:1.3}
#pt{height:4.5em;overflow:hidden;display:-webkit-box;-webkit-line-clamp:3;-webkit-box-orient:vertical;word-break:break-word;line-height:1.4}
.hl2 .np{min-height:58px}.np .r1{min-height:30px}#npt{height:1.4em;line-height:1.4em}#npn{line-height:1.3}
#rows .row,#rows .row:nth-child(n){padding:3px 6px;gap:5px;margin:3px 0;grid-template-columns:22px 36px 1.2fr 2fr auto auto auto!important}
#rows canvas.rl,#rows span.rl{width:32px;height:32px}
#rows .row input,#rows .row select,#rows .row button{padding:5px 8px;font-size:13px}
#gres{height:250px;overflow:auto;margin:6px 0}#wcap{min-height:2.6em}
@media(max-width:900px){#s5>.card,.lr{overflow:visible!important;max-height:none!important}}
.fbx{width:100%;contain:inline-size;box-sizing:border-box;flex:1 0 100%;display:flex;flex-direction:column;gap:8px;border:1px solid var(--l);border-radius:10px;padding:10px;margin-top:6px}.fbx .r{display:flex;gap:6px;align-items:center;flex-wrap:wrap}.fbx .r>span{color:var(--m);font-size:13px}.fbx .r>b{min-width:14px;color:var(--o)}.fbx select{flex:1;min-width:110px;font-size:13px;padding:5px 8px}.fbx input[type=text]{flex:1;min-width:110px;font-size:13px;padding:5px 8px}.fbx input[type=color]{width:44px;height:26px;padding:2px}.fbx>b{color:var(--t,#fff);font-size:14px}.fbx label{font-size:13px}.fbx .np{padding-left:20px}#cukd{display:block;margin:0 auto;border-radius:8px;border:1.5px solid var(--a);cursor:grab;touch-action:none;background:#000}#cukd:active{cursor:grabbing}.fbx>b+.np{padding-left:0}.fbx .sg button{flex:1;padding:5px 8px}</style>
<style id=ly32>
.icg{display:flex;flex-wrap:wrap;gap:4px;max-height:132px;overflow:auto;margin:4px 0 8px}.icb{width:36px;height:36px;padding:0;font-size:21px;line-height:1}.icb.on{border-color:var(--o);box-shadow:0 0 8px var(--o)}
#cuw{display:grid;grid-template-columns:minmax(0,1.3fr) minmax(260px,1fr);gap:12px;align-items:start}#cuw .cur{display:flex;flex-direction:column;gap:8px;min-width:0}#cuw .cul{min-width:0}#cuw #cuc{width:min(100%,calc((100vh - 340px)*1.5))}
#s3.wa.cu>[data-pin]{display:none!important}
#s3.wa.cu:not(.hide){grid-template-columns:minmax(0,1fr)!important;grid-template-rows:auto minmax(0,1fr)!important}
#s3.wa.cu>#subt{grid-column:1!important;grid-row:1!important}
#s3.wa.cu>.card[data-sub=cu]{grid-column:1!important;grid-row:2!important;overflow:hidden!important;padding:10px}
#s3.wa.cu #cuw{height:100%;grid-template-columns:auto minmax(0,1fr)!important;align-items:stretch;overflow:hidden}
#s3.wa.cu #cuw .cul{overflow:hidden;align-self:start;width:clamp(300px,calc((100vh - 200px)*1.5),40vw)}#s3.wa.cu #cuw .cul .f{flex-wrap:wrap}
#s3.wa.cu #cuw #cuc{width:clamp(300px,calc((100vh - 200px)*1.5),40vw)!important;height:auto}
#s3.wa.cu #cuw .cur{overflow:auto;min-height:0;max-height:100%;display:block;column-count:2;column-gap:12px}
#s3.wa.cu #cuw .cur>*{break-inside:avoid;margin-bottom:8px}
#s3.wa.cu #cuw .cur{display:grid!important;grid-template-columns:minmax(0,1fr) minmax(0,1fr);column-count:auto!important;gap:8px 10px;align-content:start}
#s3.wa.cu #cuw .cur>*{grid-column:1;margin-bottom:0}#s3.wa.cu #cuw .cur>#cuprop{grid-column:2;grid-row:1/span 4;position:sticky;top:0;align-self:start}#culist{max-height:30vh;overflow:auto;min-height:60px}
.nb{font-weight:900!important;font-size:18px!important;padding:7px 16px!important;border:2px solid transparent!important;border-radius:12px!important;color:#fff!important;background:linear-gradient(#0a1428,#0a1428) padding-box,linear-gradient(90deg,#ff9f1a,#19b8ff) border-box!important;-webkit-text-stroke:.6px #000;paint-order:stroke fill;box-shadow:0 0 12px rgba(25,184,255,.45)}.cutb .nb{font-size:15px!important;padding:5px 11px!important}
.cutb{flex-wrap:wrap;gap:6px!important}.cutb button,.cutb label,.cutb #cupg button,.cutb #cupg span{font-size:13px!important;padding:5px 10px}.cutb .bk{font-size:17px!important;padding:6px 14px}.cutb #cupg{margin:0}
#s3.wa.cu>.card[data-sub=cu]:not(.hide){display:flex!important;flex-direction:column;gap:8px}#s3.wa.cu #cuw{flex:1;min-height:0;height:auto!important}
#s3.wa.cu #cuw .cur{overflow:hidden!important;grid-template-rows:auto auto minmax(0,1fr) auto;height:100%}
#s3.wa.cu #cuw .cur>#cuprop{grid-row:1/-1;max-height:100%;overflow:auto;scrollbar-width:auto}#s3.wa.cu #cuw #culist{max-height:none;min-height:0;overflow:scroll}
#culist::-webkit-scrollbar,#cuprop::-webkit-scrollbar{width:16px}#culist::-webkit-scrollbar-thumb,#cuprop::-webkit-scrollbar-thumb{background:var(--o);border-radius:8px;border:3px solid transparent;background-clip:content-box}#culist::-webkit-scrollbar-track,#cuprop::-webkit-scrollbar-track{background:rgba(255,255,255,.1);border-radius:8px}
.mk{display:block;width:26px;height:26px;margin:auto;-webkit-mask:var(--m) center/contain no-repeat;mask:var(--m) center/contain no-repeat}
.cutl2{margin:6px 0 0}.cutl2>b{font-size:13px;color:var(--m);display:block;margin-bottom:3px}.cutl2 button{font-size:13px;padding:5px 9px}
.cuh{font-weight:700;margin:0 0 4px}
#s3.wa.cu #cuw .cur{grid-template-rows:auto minmax(0,1fr)!important}
#s3.wa.cu #cuw .cur>.cuh{grid-column:1;grid-row:1}#s3.wa.cu #cuw .cur>#culist{grid-column:1;grid-row:2;overflow-x:hidden!important;overflow-y:scroll!important}
#s3.wa.cu #cuw .cur>#cuprop{grid-column:2;grid-row:1/span 2}
#s3.wa.cu #cuw .cul{overflow:auto!important}
.cumodal{position:fixed;inset:0;z-index:98;background:rgba(0,0,0,.65);display:flex;align-items:center;justify-content:center}.cumodal.hide{display:none!important}.cumodal>div{background:#0a1224;border:1px solid var(--o);border-radius:14px;padding:16px 20px;max-width:560px;max-height:85vh;overflow:auto}

#s3.wa.cu #cuw .cur{overflow:hidden!important}
#s3.wa.cu #cuw{grid-template-columns:auto minmax(220px,1fr) minmax(260px,1.1fr)!important;grid-template-rows:minmax(0,1fr);gap:10px}
#s3.wa.cu #cuw .cur{display:contents!important}
#s3.wa.cu #cuw .cur>.cuh{grid-column:2;grid-row:1;align-self:start;position:relative;z-index:1}
#s3.wa.cu #cuw .cur>#culist{grid-column:2;grid-row:1;margin-top:42px;min-height:0;overflow-y:auto!important;overflow-x:hidden!important;max-height:calc(100% - 42px)}
#s3.wa.cu #cuw .cur>#cuprop{grid-column:3;grid-row:1;max-height:100%;overflow-y:auto;overflow-x:hidden;position:static;align-self:start}
#s3.wa.cu #cuw .cul{width:calc(var(--cuz,100)*4.8px)!important;max-width:60vw;max-height:100%;overflow-y:auto!important;overflow-x:hidden}
#s3.wa.cu #cuw #cuc{width:100%!important;height:auto!important;display:block}
#s3.wa.cu .cul .cutl2 button,#s3.wa.cu .cul .f button{font-size:12px!important;padding:3px 7px!important}
#s3.wa.cu .cul .cutl2{margin:4px 0 0}#s3.wa.cu .cul input[type=color]{height:22px!important}
#s3.wa.cu .cul .cutl2:has(button[onclick^="cuNew"]) button{padding:3px 5px!important;font-size:11.5px!important}#s3.wa.cu .cul .cutl2:has(button[onclick^="cuNew"]) .f{gap:3px}#s3.wa.cu .cul .cutl2>b{font-size:12px;margin-bottom:2px}
#s3.wa.cu .cul small{font-size:11px}
#s3.wa.cu .cul .f{gap:5px}
#s3.wa.cu .cul .cutl2:nth-of-type(n){margin:3px 0 0}#s3.wa.cu .cul details.card{padding:4px 8px!important;margin-top:4px}#s3.wa.cu .cul select{font-size:12px;padding:2px 4px}
.cutb3 button{font-size:12px!important;padding:4px 9px!important}
#s3.wa.cu #cuw .cul button{padding:3px 8px!important}
#s3.wa.cu #cuw .cul{gap:4px!important;width:max(calc(var(--cuz,100)*4.8px),480px)!important;max-width:60vw}
#s3.wa.cu #cuw #cuc{width:min(100%,calc(var(--cuz,100)*4.8px))!important}
.scrsw{display:flex;align-items:center;gap:4px;border:2px solid #000;border-radius:999px;background:#0d1a33;padding:3px;flex:none}.scrsw span{font-size:12px;color:var(--m);padding:0 8px}.scrsw button{border:0!important;border-radius:999px!important;margin:0!important;font-weight:800;padding:6px 14px!important;background:rgba(160,190,255,.10);color:#9fb3d6;font-size:13px!important}.scrsw button.on{background:linear-gradient(90deg,#ffc27a,#8fd8ff)!important;color:#10213d;box-shadow:0 0 12px rgba(143,216,255,.55)}
.cutb{flex-wrap:nowrap!important;overflow:hidden;align-items:center}.cutb>*{flex:none}.cutb>span[style*="flex:1"]{flex:1 1 auto!important;min-width:4px}.cutb3{margin:0!important;min-height:34px;gap:6px}
#subt .scrsw{margin-left:auto}
.scrsw{flex-wrap:wrap}.scrsw.cm button{padding:5px 10px!important;min-width:30px}#subt .scrsw.cm{grid-column:span 3}
#subt:has(button[data-s=ly].on) .scrsw{display:none}
@media(max-width:1100px){#s3.wa.cu #cuw .cur{display:block!important}}

.cutb{justify-content:flex-start;gap:10px;margin:0 0 4px}.cutb .bk{font-size:20px;font-weight:800;padding:8px 18px;border-color:var(--o)}
.cutb2{justify-content:space-between;align-items:flex-end;gap:8px;margin:0 0 4px}.cutl,.cutr{display:flex;flex-direction:column;gap:5px}.cutr{align-items:flex-end}
.cutb2 button,.cutb2 label,#cupg button,#cupg span{font-size:12px!important;padding:4px 9px}#cupg{gap:5px;margin:0 0 4px}.cul small{font-size:11px}
body.cuf header,body.cuf #tiles,body.cuf #nav,body.cuf #s3>#subt{display:none!important}
body.cuf .cutb{display:flex}.cutb{display:none}
body.cuf #cutit{display:flex}
#cuw .cur{scrollbar-width:auto;scrollbar-color:var(--o) rgba(255,255,255,.12)}#cuw .cur::-webkit-scrollbar{width:18px;height:18px}#cuw .cur::-webkit-scrollbar-track{background:rgba(255,255,255,.1);border-radius:9px}#cuw .cur::-webkit-scrollbar-thumb{background:var(--o);border-radius:9px;border:3px solid transparent;background-clip:content-box;min-height:60px}
#s3.wa.cu #cuw .cur{overflow:scroll!important}
body.cuf #s3.wa{padding-top:4px}body.cuf #cuc{touch-action:none}#cuc.out{outline:3px solid #ff3b3b;outline-offset:-3px}
#cuxit{position:fixed;inset:0;background:rgba(0,0,0,.65);z-index:99;display:flex;align-items:center;justify-content:center}#cuxit>div{background:var(--bg,#0a1224);border:1px solid var(--o);border-radius:14px;padding:18px 22px;max-width:420px}
@media(max-width:900px){#cuw{display:block}#cuw #cuc{width:100%}}
#s4>#subt,#s1>#subt{display:flex!important;flex-wrap:wrap;gap:8px}#s4>#subt button.tile,#s1>#subt button.tile{flex:0 0 auto!important;width:auto!important;padding:8px 18px!important;white-space:nowrap}#subt button.tile i{flex:none;line-height:1}
#s3 .card[data-sub=col]>small,#s3 .card[data-sub=col]>div>small{display:none}
#s3 .card[data-sub=col]>div{margin:2px 0!important}#s3 .card[data-sub=col] #pfn{min-width:100px!important}
#s3 .card[data-sub=col] .f[style*="margin:10px 0"]{margin:4px 0!important}
#s3 .card[data-sub=col]>.f:first-child b{font-size:15px}

#s3.wa:not(.hide){grid-template-columns:clamp(300px,27vw,400px) minmax(0,1fr)!important;grid-template-rows:auto minmax(0,1fr)!important;gap:10px!important}
#s3.wa>#subt{grid-column:2!important;grid-row:1!important;margin:0!important;display:flex!important;flex-wrap:nowrap!important;gap:8px!important;align-self:start}
#s3.wa>#subt button.tile{flex:1 1 0!important;min-width:0;padding:7px 6px!important}
#s3.wa>#subt button.tile b{font-size:12px!important;white-space:normal}
#s3.wa>[data-pin]{grid-column:1!important;grid-row:1/span 2!important;align-self:stretch;overflow:auto;padding:10px}
#s3.wa>[data-pin] canvas#lvc{width:100%!important;min-width:0!important}
#s3.wa>[data-pin] input[type=range]{width:100%!important}
#s3.wa>.card[data-sub]{grid-column:2!important;grid-row:2!important;overflow:auto;min-height:0}
#lyw{display:grid;grid-template-columns:minmax(0,1.3fr) minmax(260px,1fr);gap:12px;align-items:stretch;min-height:100%}
#lyw>.card,#lyw .lr>.card{margin:0;padding:10px}
#lyw>.card:first-child{overflow:hidden}#lyw #lob{width:100%!important;max-width:none!important}
#lyw>.card:first-child>div[style*="color:var(--m)"]{display:none}
#lyw .lr{display:flex;flex-direction:column;gap:8px;min-height:0;overflow:visible;padding:0}
#lyw .lr>.card:last-child{margin-top:auto}
#lyw #pnc>small{display:none!important}#lyw .lr .f{margin-top:6px!important}#lyw #lpn{min-width:90px!important}#lyw .f{gap:6px}#lyw button,#lyw select{padding:4px 8px;font-size:13px}
#s3.wa>.card[data-sub=col]{padding:10px 12px}#s3.wa>.card[data-sub=col] .f{margin:4px 0!important}
#s3.wa>.card[data-sub=col] button{padding:4px 9px;font-size:13px}
@media(max-width:900px){#s3.wa:not(.hide){display:block!important}#s3.wa>#subt{flex-wrap:wrap!important}#lyw{display:block}#lyw>.card{overflow:visible!important}#s3.wa>[data-pin],#s3.wa>.card[data-sub]{overflow:visible}}
</style>

<style id=atl>
/* ===== v2.63: uklad jak w nowoczesnym edytorze (boczne menu, srodek, prawy panel) – kolory DarkNeon ===== */
.cuhd,#tiles::before{font:700 11px Orbitron,system-ui,sans-serif;letter-spacing:2px;color:var(--m);padding:2px 6px 8px;display:block;flex:none}
.chip{display:inline-block;min-width:24px;text-align:center;padding:1px 8px;border-radius:10px;background:rgba(25,184,255,.18);border:1px solid rgba(25,184,255,.5);color:var(--t);font:600 12px system-ui;vertical-align:middle}
#tiles::before{content:"MENU"}
.cxy{color:var(--m);font:11px ui-monospace,Consolas,monospace;white-space:nowrap;margin-left:6px}
@media(min-width:901px){
body:not(.cuf){display:grid;grid-template-columns:clamp(176px,15vw,236px) minmax(0,1fr);grid-template-rows:auto auto minmax(0,1fr) auto}
body:not(.cuf)>header{grid-column:1/-1;grid-row:1}
body:not(.cuf)>#warn{grid-column:1/-1;grid-row:2}
body:not(.cuf)>#tiles{grid-column:1;grid-row:3}
body:not(.cuf)>main{grid-column:2;grid-row:3;min-width:0;padding:0 14px 6px 10px}
body:not(.cuf)>footer{grid-column:1/-1;grid-row:4}
#tiles{flex-direction:column!important;flex-wrap:nowrap;overflow-x:hidden;overflow-y:auto;gap:4px!important;padding:12px 10px!important;margin:0 0 6px 14px;border-radius:18px;border:1.5px solid var(--l);background:rgba(7,14,34,.72);box-shadow:0 0 24px rgba(25,184,255,.08)}
#tiles .tile{flex:none!important;width:100%;min-width:0!important;padding:9px 10px!important;gap:12px!important;border-radius:12px!important;background:transparent!important;border-color:transparent!important;box-shadow:none!important;transform:none}
#tiles .tile i{font-size:20px!important;width:26px;text-align:center}
#tiles .tile b{font-size:12px!important;letter-spacing:1.2px}
#tiles .tile small{font-size:10.5px!important;max-width:none!important}
#tiles .tile:hover{background:rgba(25,184,255,.10)!important;border-color:rgba(25,184,255,.35)!important}
#tiles .tile.on{background:linear-gradient(90deg,rgba(25,184,255,.26),rgba(255,159,26,.12))!important;border-color:rgba(25,184,255,.5)!important;box-shadow:inset 3px 0 0 var(--o),0 0 16px rgba(25,184,255,.22)!important}
#tiles .tile.on::after{content:"";width:7px;height:7px;border-radius:50%;background:var(--a);box-shadow:0 0 9px var(--a);margin-left:auto;flex:none}
}
@media(min-width:1000px){
body.cuf #s3.wa.cu>.card[data-sub=cu]{padding:0!important}
body.cuf #s3.wa.cu .cutb{padding:10px 14px 8px;margin:0;border-bottom:1px solid var(--l)}
body.cuf #s3.wa.cu .cutb3{padding:6px 14px 0;margin:0}
#s3.wa.cu #cuw{grid-template-columns:clamp(170px,14vw,236px) minmax(0,1fr) clamp(270px,25vw,380px)!important;gap:0!important;align-items:stretch;margin-top:8px}
#s3.wa.cu #cuw>.cuL{display:flex;flex-direction:column;gap:12px;overflow-y:auto;min-height:0;padding:12px 12px 12px 14px;border-right:1px solid var(--l);background:rgba(4,9,22,.55)}
#s3.wa.cu #cuw>.cuL .cutl2{margin:0}
#s3.wa.cu #cuw>.cuL .cutl2>b{display:block;font:700 11px Orbitron,system-ui,sans-serif;letter-spacing:1.6px;text-transform:uppercase;color:var(--m);padding:0 2px 7px;margin-bottom:8px;border-bottom:1px solid var(--l)}
#s3.wa.cu #cuw>.cuL .cutl2 .f{display:grid;grid-template-columns:1fr 1fr;gap:6px}
#s3.wa.cu #cuw>.cuL button{width:100%;text-align:left;padding:7px 9px!important;font-size:12.5px!important;border-radius:10px;overflow:hidden;text-overflow:ellipsis}
#s3.wa.cu #cuw>.cuL button:hover{background:rgba(25,184,255,.14)}
#s3.wa.cu #cuw .cul{width:auto!important;max-width:none!important;padding:12px 14px;overflow:auto!important;align-self:stretch;align-items:center;gap:8px!important;background:radial-gradient(rgba(120,150,210,.16) 1px,transparent 1px) 0 0/16px 16px,rgba(3,7,18,.6)}
#s3.wa.cu #cuw .cul>*{max-width:100%}
#s3.wa.cu #cuw #cuc{width:min(100%,calc((100vh - 360px)*1.5))!important;height:auto!important;box-shadow:0 0 0 1px rgba(25,184,255,.35),0 0 30px rgba(25,184,255,.18)}
#s3.wa.cu #cuw .cul>.f{justify-content:center;padding:5px 12px;border-radius:12px;border:1px solid var(--l);background:rgba(7,14,34,.85)}
#s3.wa.cu #cuw>.cur{display:flex!important;flex-direction:column;gap:10px;overflow:hidden!important;padding:12px 14px 12px 12px;border-left:1px solid var(--l);background:rgba(4,9,22,.55);min-height:0}
#s3.wa.cu #cuw>.cur>.cuh{flex:none;font:700 15px system-ui;padding:0 2px;display:flex;align-items:center;gap:8px}
#s3.wa.cu #cuw>.cur>.cuh small{display:none}
#s3.wa.cu #cuw .cur>#culist{margin:0!important;flex:0 1 34%!important;min-height:90px!important;max-height:none!important;overflow-y:auto!important;border-bottom:1px solid var(--l);padding-bottom:8px}
#s3.wa.cu #cuw .cur>#cuprop{grid-column:auto!important;grid-row:auto!important;position:static!important;flex:1 1 0!important;min-height:0;max-height:none!important;overflow-y:auto!important;background:rgba(10,20,44,.55);border-radius:14px;padding:12px!important}
.cuit{border-color:transparent;background:rgba(255,255,255,.03);padding:6px 9px}.cuit:hover{background:rgba(25,184,255,.1)}
.cuit.on{background:linear-gradient(90deg,rgba(25,184,255,.22),rgba(255,159,26,.12));border-color:rgba(25,184,255,.55);box-shadow:inset 3px 0 0 var(--o)}
#cuprop .f>.pf{flex:1 1 100%;flex-direction:row;align-items:center;justify-content:space-between;gap:10px;margin:0;padding:5px 2px;font-size:13px;color:var(--t);border-bottom:1px solid rgba(120,150,210,.12)}
#cuprop .f>.pf>input:not([type=checkbox]):not([type=color]):not([type=range]),#cuprop .f>.pf>select{width:52%;font-size:13px;padding:5px 8px}
#cuprop .f>.pf>input[type=range]{width:52%}
#cuprop .f>.pf>input[type=color]{width:56px;height:30px}
}
@media(max-width:999px){#s3.wa.cu #cuw>.cuL{grid-column:1/-1;display:flex;flex-wrap:wrap;gap:6px 18px}#s3.wa.cu #cuw>.cuL .cutl2{flex:1 1 280px}}
/* ---- v2.64: wspolny uklad: srodek = praca, prawa kolumna = podfunkcje; nizszy naglowek ---- */
@media(min-width:901px){
body:not(.cuf)>header{padding:5px 16px!important;gap:10px!important}
header .hl2 .tt b{font-size:19px}
header .hl2 .np{min-height:0!important;flex-direction:row!important;align-items:baseline;gap:10px!important;margin-top:0!important}
header .np .r1{min-height:0!important}header #npt{height:auto!important;line-height:1.2!important}
header .hc{flex-direction:row!important;flex-wrap:wrap;justify-content:center;align-items:baseline;gap:4px 14px}
header .hc #hclk{font-size:26px!important;letter-spacing:2px}header .hc #hdt{font-size:13px!important}header .hc .hl3{font-size:12px!important}
header #wxt{font-size:11px!important}
/* podfunkcje w lewej kolumnie zamiast menu glownego */
body.subside>#tiles{display:none!important}
body.subside>#subt{grid-column:1;grid-row:3;display:flex!important;flex-direction:column;flex-wrap:nowrap;gap:4px;overflow-y:auto;padding:12px 10px;margin:0 0 6px 14px!important;border-radius:18px;border:1.5px solid var(--l);background:rgba(7,14,34,.72);box-shadow:0 0 24px rgba(25,184,255,.08)}
body.subside>#subt::before{content:"USTAWIENIA";font:700 11px Orbitron,system-ui,sans-serif;letter-spacing:2px;color:var(--m);padding:2px 6px 8px}
body.subside>#subt button.tile{width:100%!important;flex:none!important;display:flex;justify-content:flex-start;text-align:left;padding:10px 12px!important;gap:12px!important;min-height:0!important;border-radius:12px!important;background:transparent!important;border-color:transparent!important;box-shadow:none!important}
body.subside>#subt button.tile b{font-size:12px!important;letter-spacing:1.2px;white-space:normal}
body.subside>#subt button.tile i{font-size:19px;width:26px;text-align:center}
body.subside>#subt button.tile:hover{background:rgba(25,184,255,.10)!important;border-color:rgba(25,184,255,.35)!important}
body.subside>#subt button.tile.on{background:linear-gradient(90deg,rgba(25,184,255,.26),rgba(255,159,26,.12))!important;border-color:rgba(25,184,255,.5)!important;box-shadow:inset 3px 0 0 var(--o)!important}
body.subside>#subt button.tile.back{order:-1;margin-bottom:8px;border-color:rgba(255,159,26,.5)!important;color:var(--o)}
body.cuf>#subt{display:none!important}
/* Wyglad: ekran edytowany z lewej, ustawienia po prawej (cala wysokosc) */
#s3.wa:not(.cu):not(.hide){display:grid!important;grid-template-columns:calc((100vh - 262px)*.75 + 44px) minmax(0,1fr)!important;grid-template-rows:auto minmax(0,1fr)!important;gap:10px 12px;overflow:hidden}
#s3.wa:not(.ly):not(.cu):not(.hide){grid-template-columns:calc((100vh - 330px)*1.25 + 44px) minmax(0,1fr)!important}
#s3.wa:not(.cu)>[data-pin]:not(.hide){grid-column:1;grid-row:1/-1;align-self:start;margin:0;overflow:hidden}
#s3.wa.ly>[data-pin]:not(.hide){grid-row:1!important}
#s3.wa:not(.cu)>.card[data-sub]:not(.hide){grid-column:2;grid-row:1/-1;contain:size;height:100%;overflow:auto;margin:0}
#s3.wa.ly>.card[data-sub=ly]:not(.hide){display:contents}
#s3.wa.ly #lyw{display:contents}
#s3.wa.ly #lyw>.card:first-child{grid-column:1;grid-row:2;align-self:start;margin:0;padding:10px 12px}
#s3.wa.ly #lyw>.card:first-child>div:not(#lob){display:none}
#s3.wa.ly #lyw>.card:first-child b{font-size:14px}
#s3.wa.ly #lyw>.lr{grid-column:2;grid-row:1/-1;contain:size;height:100%;overflow:auto;padding-right:4px}
#s3.wa.ly #lob,#s3.wa.ly>[data-pin] canvas#lvc{width:calc((100vh - 262px)*.75)!important;max-width:100%!important;min-width:0;margin:6px 0 0}
#s3.wa.ly>[data-pin] #lvs,#s3.wa.ly>[data-pin]>label,#s3.wa.ly>[data-pin]>input{display:none}
#s3.wa:not(.ly):not(.cu)>[data-pin] canvas#lvc{width:calc((100vh - 330px)*1.25)!important;max-width:100%!important;margin:8px 0 0}
#s3.wa>[data-pin]>.f:first-child{gap:6px}
/* kreator: podglad przy lewej krawedzi, prawa kolumna szersza */
#cuprop input[type=number]::-webkit-inner-spin-button,#cuprop input[type=number]::-webkit-outer-spin-button{-webkit-appearance:none;margin:0}
#cuprop .stp{display:none!important}
#cuprop .stw input[type=number]{cursor:ns-resize;text-align:center;border-radius:20px;background:rgba(25,184,255,.08)}
#cuprop .stw input[type=number]:hover{border-color:var(--o);box-shadow:0 0 8px rgba(255,159,26,.4)}
#cuprop input.hx{width:84px;font:12px ui-monospace,Consolas,monospace;padding:4px 6px;border-radius:20px;margin-left:6px;text-align:center}
#cuprop .f>.pf{display:grid!important;grid-auto-flow:column;grid-template-columns:104px;justify-content:start;align-items:center;column-gap:8px;padding:4px 2px}
#cuprop .f>.pf>select{width:100%;min-width:0}
#cuprop input.hx{width:86px!important;min-width:86px}
#cuprop button.ico{width:28px;height:28px;padding:0;margin-left:4px;border-radius:50%;font-size:14px;line-height:1}

}
@media(min-width:1000px){
#s3.wa.cu #cuw{--cw:min(calc((100vh - 345px)*1.5),56vw);grid-template-columns:clamp(170px,13vw,210px) calc(var(--cw) + 28px) minmax(0,1fr)!important}
#s3.wa.cu #cuw .cul{align-items:flex-start!important;padding:12px 14px!important}
#s3.wa.cu #cuw #cuc{width:var(--cw)!important}
#s3.wa.cu #cuw .cul>.f{align-self:flex-start;justify-content:flex-start}
#s3.wa.cu #cuw .cul>.cutl2{width:var(--cw);align-self:flex-start}
#s3.wa.cu #cuw .cul>.cutl2>b{display:none}
#s3.wa.cu #cuw .cul>.cutl2 .f{display:grid;grid-template-columns:repeat(6,1fr);gap:6px}
#s3.wa.cu #cuw .cul>.cutl2 button{width:100%;padding:6px 2px!important;font-size:12px!important;border-radius:20px}
#s3.wa.cu #cuw>.cuL .cutl2 .f{grid-template-columns:1fr!important;gap:7px}
#s3.wa.cu #cuw>.cuL button{border-radius:22px;padding:8px 16px!important;text-align:left}
#s3.wa.cu #cuw>.cuL{padding-top:10px}
#s3.wa.cu #cuw .cur>#culist{flex:0 1 24%!important;min-height:80px!important}
}
@media(min-width:901px) and (max-width:1350px){header .wr2{display:none}header #thb{padding:6px 9px}#tiles .tile b{font-size:11px!important;letter-spacing:.4px!important;white-space:normal!important}#tiles .tile small{display:none}}
body.subside>#subt .scrsw{display:flex!important;flex-direction:column;gap:4px;margin:10px 0 0!important;padding:0!important;border:0!important;background:none!important;box-shadow:none!important}
body.subside>#subt .scrsw>span{font:700 11px Orbitron,system-ui,sans-serif;letter-spacing:2px;color:var(--m);padding:8px 6px 6px;text-transform:uppercase}
body.subside>#subt .scrsw>button{width:100%!important;flex:none;display:flex!important;align-items:center;justify-content:flex-start;text-align:left;padding:10px 12px!important;gap:12px;min-height:0!important;border-radius:12px!important;background:transparent!important;border:1.5px solid transparent!important;box-shadow:none!important;color:var(--t);font:700 12px Orbitron,system-ui,sans-serif!important;letter-spacing:1.2px;text-transform:uppercase}
body.subside>#subt .scrsw>button::before{content:"🖼";font-size:19px;width:26px;text-align:center;letter-spacing:0}
body.subside>#subt .scrsw>button[data-v="0"]::before{content:"🖥"}
body.subside>#subt .scrsw>button:hover{background:rgba(25,184,255,.10)!important;border-color:rgba(25,184,255,.35)!important}
body.subside>#subt .scrsw>button.on{background:linear-gradient(90deg,rgba(25,184,255,.26),rgba(255,159,26,.12))!important;border-color:rgba(25,184,255,.5)!important;box-shadow:inset 3px 0 0 var(--o)!important}
body.subside>#subt .scrsw.cm>button{padding:10px 12px!important}
body.subside>#subt .scrsw{display:grid!important;grid-template-columns:1fr 1fr;gap:4px}
body.subside>#subt .scrsw>span{grid-column:1/-1}
body.subside>#subt .scrsw>button{padding:7px 8px!important;gap:6px;font-size:10.5px!important;letter-spacing:.5px;border-radius:10px!important;min-width:0;white-space:nowrap}
body.subside>#subt .scrsw>button::before{font-size:14px;width:18px;flex:none}
body.subside>#subt .scrsw>button{font-size:9.5px!important;letter-spacing:0!important;padding:8px 5px!important;gap:4px!important;overflow:hidden;justify-content:flex-start;width:100%!important;box-sizing:border-box}
body.subside>#subt .scrsw>button::before{font-size:12px!important;width:14px!important}
body.subside>#subt .scrsw>button{font-size:8.6px!important;padding:8px 3px!important;gap:3px!important}
body.subside>#subt .scrsw>button::before{font-size:11px!important;width:12px!important}
body.subside>#subt .cath{font:700 10px Orbitron,system-ui,sans-serif;letter-spacing:2px;color:var(--m);text-transform:uppercase;margin:10px 6px 3px}
body.subside>#subt button.tile{padding:5px 10px!important;height:31px!important;margin:0 0 3px!important;gap:8px!important}
body.subside>#subt button.tile b{font-size:11px!important;white-space:nowrap}
body.subside>#subt button.tile i{font-size:15px!important;width:20px!important}
body.subside>#subt{gap:0!important}
body.subside>#subt{overflow-x:hidden!important;padding:10px 8px!important;margin-left:8px!important}
body.subside>#subt::before,body.subside>#subt .cath,body.subside>#subt button.tile b,body.subside>#subt .scrsw>span,body.subside>#subt .scrsw>button{font-family:Inter,system-ui,-apple-system,"Segoe UI",sans-serif!important}
body.subside>#subt::before{font-size:11px!important;font-weight:700!important;letter-spacing:1.6px!important;padding:2px 6px 4px!important}
body.subside>#subt .cath,body.subside>#subt .scrsw>span{font-size:10.5px!important;font-weight:700!important;letter-spacing:1.6px!important;text-transform:uppercase}
body.subside>#subt button.tile{min-width:0!important;gap:9px!important;padding:5px 8px!important;overflow:hidden}
body.subside>#subt button.tile b{font-size:12px!important;font-weight:600!important;letter-spacing:.5px!important;overflow:hidden;text-overflow:ellipsis;min-width:0;flex:1;text-align:left}
body.subside>#subt button.tile i{font-size:15px!important;width:20px!important;flex:none}
body.subside>#subt .scrsw>button{font-size:11px!important;font-weight:600!important;letter-spacing:.3px!important;text-transform:none!important;padding:7px 6px!important;gap:5px!important;overflow:hidden;text-overflow:ellipsis}
body.subside>#subt .scrsw>button::before{font-size:12px!important;width:14px!important}
.cupn{display:flex;gap:6px;width:100%;margin:5px 0 0}
.cupn button{flex:1 1 0;min-width:0;border-radius:999px!important;padding:4px 4px!important;font:600 12.5px Inter,system-ui,sans-serif!important;background:rgba(7,14,34,.7)!important;border:1.5px solid rgba(25,184,255,.35)!important;color:var(--t,#e8f0ff)}
.cupn button:hover{border-color:rgba(25,184,255,.8)!important}
.cupn button.on{background:linear-gradient(90deg,rgba(25,184,255,.45),rgba(255,159,26,.3))!important;border-color:var(--o)!important;color:#fff;box-shadow:0 0 8px rgba(255,159,26,.35)}
#s3 .mgt{display:flex;gap:6px;margin:0 0 10px;grid-column:1/-1;width:100%}
#s3 .mgt button{flex:1;border-radius:999px!important;padding:7px 10px!important;font:600 12.5px Inter,system-ui,sans-serif!important;background:rgba(7,14,34,.7)!important;border:1.5px solid rgba(25,184,255,.35)!important}
#s3 .mgt button.on{background:linear-gradient(90deg,rgba(25,184,255,.45),rgba(255,159,26,.3))!important;border-color:var(--o)!important;color:#fff}
html:has(body.cuf),body.cuf,html:has(#s3.ly:not(.hide)),html:has(#s3.cu:not(.hide)){overflow:hidden!important}
body.cuf{height:100vh!important}
</style>
<style id=atm>
/* strzalki przy polach liczbowych, bez nachodzenia napisow */
html body #cuprop .stp{display:inline-flex!important;align-items:center;justify-content:center;width:22px!important;height:22px!important;min-width:22px!important;padding:0!important;border-radius:50%!important;font-size:15px!important;line-height:1;flex:0 0 22px;background:rgba(25,184,255,.10);border:1px solid rgba(25,184,255,.35);color:var(--t)}
html body #cuprop .stp:hover{border-color:var(--o);box-shadow:0 0 8px rgba(255,159,26,.45)}
html body #cuprop .cg .cgg>.pf>.stw{display:inline-flex!important;align-items:center;gap:3px;width:auto!important;flex:0 0 auto}
html body #cuprop .cg .cgg>.pf>.stw input[type=number]{width:52px!important;flex:0 0 52px!important}
html body #cuprop .cgp .cgg,html body #cuprop>div.f[data-grp]>.cg.cgw .cgg{grid-template-columns:repeat(auto-fit,minmax(230px,1fr))!important;gap:2px 14px!important}
html body #cuprop .cgp .cgg>.pf{grid-template-columns:96px auto!important}
html body #cuprop .cg:not(.cgp) .cgg>.pf{grid-template-columns:minmax(96px,max-content) auto!important}
html body #cuprop .cg:not(.cgp) .cgg{grid-template-columns:repeat(auto-fit,minmax(250px,1fr))!important}
html body #cuprop .cg .cgg>.pf.wide{grid-column:1/-1!important;display:flex!important;flex-direction:row!important;flex-wrap:nowrap!important;align-items:center!important;gap:10px!important;white-space:nowrap!important}
html body #cuprop .cg .cgg>.pf.wide>select,html body #cuprop .cg .cgg>.pf.wide>input:not([type=checkbox]):not([type=color]){flex:1 1 0!important;width:auto!important;min-width:0!important;max-width:none!important;text-align:left}
html body #cuprop .cg .cgg>.pf.wide>input[type=range]{flex:1 1 0!important;width:auto!important;min-width:60px!important}
html body #cuprop .cg .cgg>.pf.wide>b{flex:0 0 auto;min-width:38px;text-align:right}
html body #cuprop .cg .cgg>.pf.wide>input:not([type=checkbox]):not([type=color]):not([type=range]){height:28px!important;font-size:13px!important}
html body #cuprop .cg .cgg>.pf.wide>select{height:28px!important;font-size:13px!important;text-overflow:ellipsis}

.pth{display:flex;flex-direction:column;align-items:center;gap:4px;padding:5px;border:1.5px solid var(--l);border-radius:12px;background:rgba(25,184,255,.05)}
.pth.on{border-color:var(--o)}.pth.fav{box-shadow:0 0 10px rgba(255,200,40,.35)}
.pti{position:relative;width:84px;height:58px;border-radius:8px;overflow:hidden;background:#1a2a44;cursor:pointer}.pti img{width:100%;height:100%;object-fit:cover}
.pti .pin{position:absolute;top:1px;right:3px;font-style:normal;font-size:13px}
.ptb{display:flex;gap:3px}.ptb button{width:22px;height:22px;min-width:22px;padding:0!important;border-radius:50%!important;font-size:11px!important;line-height:1;display:inline-flex;align-items:center;justify-content:center;background:rgba(25,184,255,.10);border:1px solid rgba(25,184,255,.35);color:var(--t)}
.ptb button.on{color:#ffc928;border-color:#ffc928;box-shadow:0 0 8px rgba(255,200,40,.5)}.ptb button:disabled{opacity:.3}
#s3.wa.cu #cuw .cul{overflow:hidden!important}
#cupset{display:grid!important;grid-template-columns:repeat(auto-fill,minmax(94px,1fr));gap:6px;width:100%}#cupset .pth{width:auto;min-width:0;padding:4px;box-sizing:border-box}#cupset .pti{width:100%;height:auto;aspect-ratio:3/2}#cupset .ptb{width:100%;justify-content:space-between;gap:2px}#cupset .ptb button{width:19px;height:19px;min-width:19px;font-size:10px!important}
/* strona kreatora i edytora ekranu glownego stoi nieruchomo */
body.cuf{position:fixed!important;inset:0!important;width:100%!important;overflow:hidden!important;overscroll-behavior:none}
html:has(body.cuf),html:has(#s3.ly:not(.hide)),html:has(#s3.cu:not(.hide)){overscroll-behavior:none}
</style>

<style id=cgs>#cuprop .cg{flex:1 1 100%;margin:0 0 8px;padding:6px 8px 4px;border:1px solid rgba(25,184,255,.22);border-radius:12px;background:rgba(25,184,255,.04)}#cuprop .cg h4{margin:0 0 4px;font:700 11px/1 inherit;letter-spacing:.12em;text-transform:uppercase;color:var(--o)}#cuprop .cgg{display:grid;grid-template-columns:repeat(auto-fill,minmax(168px,1fr));gap:0 12px}#cuprop .cgg>.pf{width:auto!important;grid-template-columns:78px!important;margin:0!important}#cuprop .cgg>.pf[style*="100%"]{grid-column:1/-1}#cuprop .cgg>.pf>input:not([type=checkbox]):not([type=color]),#cuprop .cgg>.pf>select{width:100%!important;min-width:0}#cuopt .cgw{display:grid;grid-template-columns:1fr 1fr;gap:14px;margin:10px 0}#cuopt .cgk{border:1px solid rgba(25,184,255,.25);border-radius:12px;padding:8px 10px}#cuopt .cgk>b{display:block;color:var(--o);margin-bottom:4px}#cuopt .cgk{min-width:0}#cuopt .cgk .pf>span{min-width:0;width:100%}#cuopt .cgk .pf{display:grid;grid-template-columns:112px minmax(0,1fr);align-items:center;gap:8px;margin:3px 0}#cuopt .cgk select{min-width:0;flex:1}
#cuprop .cg{padding:4px 8px 2px!important;margin:0 0 6px!important}#cuprop .cg h4{margin:0 0 2px!important;font-size:10px!important}#cuprop .cgg{grid-template-columns:repeat(2,minmax(0,1fr))!important;gap:0 14px!important}#cuprop .cgg>.pf{display:flex!important;flex-direction:row!important;align-items:center!important;justify-content:space-between!important;gap:6px!important;padding:2px 0!important;font-size:12px!important;white-space:nowrap}#cuprop .cgg>.pf>input:not([type=checkbox]):not([type=color]){width:64px!important;flex:0 0 64px;padding:3px 6px!important}#cuprop .cgg>.pf>select{width:auto!important;flex:1 1 90px;max-width:170px;padding:3px 6px!important}#cuprop .cgg>.pf>.stw{flex:0 0 auto}#cuprop .cgg>.pf>input[type=color]{width:40px!important;height:24px!important}#cuprop button{padding:5px 10px!important;font-size:12px!important}#cuprop small{font-size:11.5px;line-height:1.3}#cuprop::-webkit-scrollbar{width:6px!important}#cuprop{scrollbar-width:thin!important}#cuprop .f{gap:4px}
.cuit{flex-wrap:wrap}.cuit .hm{white-space:normal!important;max-width:100%!important;flex:1 1 180px;overflow:visible!important;text-overflow:clip!important}#s3.wa.cu #cuw>.cuL button{white-space:normal!important;text-overflow:clip!important}html body #s3.wa.cu #cuw .cur>#culist{flex:0 0 auto!important;max-height:19vh!important;min-height:100px!important;overflow:auto!important}.cuit{padding-top:3px!important;padding-bottom:3px!important}#cuprop .pf,#cuprop .cgg>.pf{white-space:normal!important}.cuit .hm{font-size:11px}html body #cuprop .cgg{grid-template-columns:repeat(auto-fill,minmax(128px,1fr))!important;gap:6px 10px!important;padding:2px 0 4px}
html body #cuprop .cgg>.pf{display:flex!important;flex-direction:column!important;align-items:stretch!important;justify-content:flex-start!important;gap:2px!important;padding:0!important;font-size:11px!important;color:var(--m)!important;white-space:normal!important;line-height:1.2}
html body #cuprop .cgg>.pf>input:not([type=checkbox]):not([type=color]),html body #cuprop .cgg>.pf>select,html body #cuprop .cgg>.pf .stw input{width:100%!important;max-width:none!important;flex:none!important;box-sizing:border-box;font-size:13px!important;padding:5px 8px!important;color:var(--t)}
html body #cuprop .cgg>.pf>.stw{display:block!important;width:100%}
html body #cuprop .cgg>.pf>input[type=color]{width:100%!important;height:28px!important}
html body #cuprop .cgg>.pf>input[type=checkbox]{align-self:flex-start}
html body #cuprop .cgg>.pf>span{display:flex;align-items:center;gap:6px;flex-wrap:wrap}
html body #cuprop>div.f[style*="margin-top:8px"]{display:grid!important;grid-template-columns:repeat(3,1fr);gap:6px!important}
html body #cuprop>div.f[style*="margin-top:8px"] button{width:100%;white-space:nowrap}
html body #cuprop>div.f[style*="margin-top:6px"]{display:grid!important;grid-template-columns:1fr 1fr;gap:4px 12px!important}
html body #cuprop>div.f[style*="margin-top:6px"] label{margin:0!important;font-size:12px}
html body #cuprop>div.f[style*="margin-top:10px"]{display:grid!important;grid-template-columns:1fr 1fr;gap:6px!important}
html body #cuprop>div.f[style*="margin-top:10px"] button{width:100%}
html body #cuprop>div.f[style*="margin-top:10px"] small{grid-column:1/-1}
html body #cuprop>div.f[data-grp]{display:grid!important;grid-template-columns:minmax(0,1fr) minmax(0,1fr);min-width:0;gap:6px!important;align-items:start}
html body #cuprop>div.f[data-grp]>*{grid-column:1/-1;min-width:0}html body #cuprop .cg{min-width:0}html body #cuprop{overflow-x:hidden!important}
html body #cuprop>div.f[data-grp]>.cg:not(.cgp){grid-column:auto;margin:0!important}
html body #cuprop>div.f[data-grp]>.cg:not(.cgp) .cgg{grid-template-columns:repeat(auto-fill,minmax(96px,1fr))!important}
html body #cuprop .cgp .cgg{grid-template-columns:repeat(4,minmax(0,1fr))!important}
html body #cuprop .cg{margin:0!important}
html body #cuprop>div.f[data-grp]>.cg.cgw:not(.cgp){grid-column:1/-1!important}html body #cuprop>div.f[data-grp]>.cg.cgw .cgg{grid-template-columns:repeat(3,minmax(0,1fr))!important}html body #cuprop>div.f[data-grp]>button{grid-column:auto;width:100%}
html body #cuprop .cgg>.pf>input:not([type=checkbox]):not([type=color]),html body #cuprop .cgg>.pf>select,html body #cuprop .cgg>.pf .stw input{height:20px!important;padding:1px 8px!important;font-size:12px!important;line-height:1.1}
html body #cuprop .cgg>.pf>input[type=color]{height:18px!important;padding:0 2px!important}
html body #cuprop .cgg>.pf>span>input[type=color]{height:18px!important;width:44px!important;padding:0 2px!important}
html body #cuprop .cgg>.pf>input[type=checkbox],html body #cuprop .cgg>.pf>span>input[type=checkbox]{width:16px!important;height:16px!important}
html body #cuprop .cgg{gap:3px 8px!important}html body #cuprop .cg{padding:3px 8px 3px!important}
html body #cuprop button{padding:3px 8px!important;font-size:11.5px!important}
html body #cuprop>div.f[data-grp]>.cg{grid-column:1/-1!important}
html body #cuprop .cg .cgg,html body #cuprop>div.f[data-grp]>.cg.cgw .cgg,html body #cuprop .cgp .cgg{grid-template-columns:repeat(2,minmax(0,1fr))!important;gap:2px 16px!important}
html body #cuprop .cg .cgg>.pf{flex-direction:row!important;align-items:center!important;justify-content:space-between!important;gap:6px!important;font-size:12px!important;color:var(--t)!important;white-space:nowrap!important}
html body #cuprop .cg .cgg>.pf>input:not([type=checkbox]):not([type=color]),html body #cuprop .cg .cgg>.pf .stw input{width:56px!important;flex:0 0 56px!important;text-align:center}
html body #cuprop .cg .cgg>.pf>.stw{display:block!important;width:auto!important;flex:0 0 auto}
html body #cuprop .cg .cgg>.pf>select{width:112px!important;flex:0 0 112px!important}
html body #cuprop .cg .cgg>.pf>input[type=color],html body #cuprop .cg .cgg>.pf>span>input[type=color]{width:44px!important;flex:0 0 44px!important}
html body #cuprop .cg .cgg>.pf>span{flex-wrap:nowrap!important}
html body #cuprop .cg .cgg>.pf[style*="100%"]>input{width:100%!important;flex:1 1 auto!important;text-align:left}
html body #cuprop .cgp .cgg>.pf{justify-content:flex-start!important;gap:0!important}
html body #cuprop .cgp .cgg>.pf>.stw,html body #cuprop .cgp .cgg>.pf>input:not([type=checkbox]):not([type=color]){margin-left:auto}
html body #cuprop .cgp .cgg{grid-template-columns:repeat(2,minmax(0,1fr))!important;gap:2px 22px!important}
html body #cuprop .cgp .cgg>.pf{display:grid!important;grid-template-columns:100px 56px!important;column-gap:6px;align-items:center!important;justify-content:start!important}
html body #cuprop .cgp .cgg>.pf>.stw,html body #cuprop .cgp .cgg>.pf>input{margin-left:0!important}
html body #cuprop .cg .cgg>.pf{display:grid!important;grid-template-columns:100px auto!important;column-gap:6px;align-items:center!important;justify-content:start!important}
html body #cuprop .cg .cgg>.pf>.stw,html body #cuprop .cg .cgg>.pf>input,html body #cuprop .cg .cgg>.pf>select,html body #cuprop .cg .cgg>.pf>span{margin-left:0!important;justify-self:start}
html body #cuprop .cg .cgg>.pf[style*="100%"]{grid-template-columns:100px 1fr!important}
html body #cuprop .cg .cgg>.pf[style*="100%"]>input{justify-self:stretch}
html body #cuprop>div.f[data-grp]>.cg:not(.cgp) .cgg{grid-template-columns:repeat(2,minmax(0,1fr))!important}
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
<label>Miasto do pogody</label><input id=city><div id=gres></div>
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
<div id=wmap></div><small id=wcap style="color:var(--m);display:block;margin-top:4px">Kliknij na mapie, żeby wybrać dokładne miejsce. Nazwa miejscowości wpisze się sama.</small></div></div>
<div class=card data-g=a data-pin=lv><div class=f style="justify-content:space-between"><b class=neo>PODGLĄD RADIA NA ŻYWO</b><div class=f><label style="margin:0"><input type=checkbox id=lvauto onchange=lvTick()> Odświeżaj</label><button onclick=lvGet()>↻ Teraz</button><button onclick=lvPng()>⤓ Zapisz PNG</button></div></div>
<canvas id=lvc width=480 height=320 style="width:100%;max-width:100%;aspect-ratio:3/2;border-radius:14px;border:1.5px solid var(--l);margin-top:10px;background:#000;display:block"></canvas><div id=lvpn class=cupn></div>
<small id=lvs style="color:var(--m);display:block;margin-top:6px">Podgląd odświeża się co kilka sekund. Ruchome elementy (korektor, napisy, czas) pokazują się tu tylko jako stop-klatka.</small>
<label style="margin-top:8px">Jasność wyświetlacza (zmienia się od razu)</label><input id=bright type=range min=10 max=255 style="width:100%" oninput=brLive(this.value) onchange=brSave(this.value)><label><input type=checkbox id=stlist> Pokazuj listę stacji z zaznaczeniem, gdy kręcisz gałką stacji</label><label><input type=checkbox id=flip onchange=flipSet(this.checked)> Obróć ekran radia o 180° (gdy wyświetlacz jest zamontowany do góry nogami; działa od razu)</label></div>
<div class=card data-g=a data-sub=ly><div id=lyw>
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
<div class=card id=pnc><b id=pnt>Wygląd panelu</b><small style="display:block;color:var(--m);margin:2px 0 8px">Dotyczy panelu wybranego powyżej (albo panelu, w którym jest wybrany element). Zmiany widać od razu na radiu i są zapisywane.</small>
<div class=f style="gap:14px"><label style="margin:0;display:flex;gap:6px;align-items:center;color:var(--t)"><input type=checkbox id=pnf onchange=pnSet()>tło (wypełnienie)</label><label style="margin:0;display:flex;gap:6px;align-items:center;color:var(--t)"><input type=checkbox id=pnb onchange=pnSet()>ramka i poświata</label></div>
<div class=f style="margin-top:8px"><span style="color:var(--m)">Przezroczystość tła:</span><select id=pnt2 onchange=pnSet()></select><button onclick=pnRst()>↺ Domyślne dla panelu</button></div>
<div class=f id=pnpill style="margin-top:8px"><span style="color:var(--m)">Zawartość pastylki:</span><select id=pnpm onchange=pillSet(this.value)><option value=0>antenka i „NA ŻYWO”<option value=1>logo aktualnej stacji<option value=2>logo nad napisem „NA ŻYWO”</select><span style="color:var(--m)">Kształt logo:</span><select id=pnps onchange=pillShapeSet(this.value)><option value=0>koło<option value=1>kwadrat</select><small style="color:var(--m)">Gdy stacja nie ma logo, pokazuje się antenka. Rozmiar logo zmienisz w oknie „Logo” przy stacji.</small></div>
<div class=f id=pnfld style="margin-top:8px"><span style="color:var(--m)">Co pokazuje to pole:</span><select id=pnfm onchange=fldSet()><option value=0>jak dotąd<option value=1>nazwa stacji<option value=2>licznik ulubionych<option value=3>rodzaj i prędkość (kbps)<option value=4>godzina i data<option value=5>nazwa sieci Wi-Fi<option value=6>własny napis<option value=7>puste<option value=8>przypomnienia</select><input id=pnft maxlength=24 placeholder="Własny napis (do 24 znaków)" style="flex:1;min-width:160px" onchange=fldSet()></div><div class=f id=pnfb style="margin-top:8px;display:none"><span style="color:var(--m)">Gdy brak przypomnienia pokaż:</span><select id=pnfbm onchange=fldSet()><option value=0>jak dotąd (zawartość domyślna)<option value=1>nazwa stacji<option value=2>licznik ulubionych<option value=3>rodzaj i prędkość (kbps)<option value=4>godzina i data<option value=5>nazwa sieci Wi-Fi<option value=9>najbliższe święto<option value=6>własny napis<option value=7>puste<option value=10>➕ wybrane dane (od 1 do 4)</select><input id=pnfbt maxlength=24 placeholder="Własny napis (do 24 znaków)" style="flex:1;min-width:160px" onchange=fldSet()><small style="color:var(--m);width:100%">Pole pokazuje przypomnienia tylko wtedy, gdy któreś jest akurat aktywne (termin blisko). W pozostałym czasie pokazuje to, co tu wybierzesz. Czytanie na głos działa niezależnie od tego pola.</small><div id=pnfx class=fbx></div></div></div>
<div class=card><div class=f><b>Profile układu:</b><select id=lpsel></select><button onclick=lpLoad()>Wczytaj</button><button onclick=lpDel()>Usuń</button><input id=lpn placeholder="Nazwa nowego profilu" style="flex:1;min-width:140px"><button class=pri onclick=lpSave()>Zapisz profil</button></div></div>
<div class=card><div class=f><button class=pri onclick="lsave()">💾 Zapisz układ</button><button onclick="lreset()">Przywróć domyślny</button></div></div>
</div></div></div>
<div class=card data-g=a data-sub=cu><div class="f cutb"><button class="nb bk" onclick=cuBack() title="Wyjdź z kreatora">← Wróć</button><div class="scrsw"></div><input type=checkbox id=cuon class=hide onchange=cuMeta()><button onclick=cuOptToggle() title="Przejścia między stronami i przypisanie gałek">⚙️ Przejścia i gałki</button><span style="flex:1"></span><button class="nb ud" onclick=cuUndo() title="Cofnij ostatni krok">↶ Cofnij</button><button class="nb ud" onclick=cuRedo() title="Ponów cofnięty krok">Ponów ↷</button><span id=cupgx class=f style="gap:6px"></span></div>
<div class="f cutb3"><div class=f id=cupg style="flex:1"></div><small id=cupgk style="display:none;width:100%;color:var(--m)"></small><button style="display:none" onclick=cuThemeAll() title="Elementy z danymi, linie i ramki biorą kolory z „Kolory radia”">🎨 Użyj kolorów motywu</button></div>
<div id=cuw><div class=cuL><div class=cutl2><b>Dodaj element:</b><div class=f><button onclick="cuNew('rect')">▭ Prostokąt</button><button onclick="cuNew('circle')">● Koło</button><button onclick="cuNew('shape')">⬟ Kształt</button><button onclick="cuNew('frame')" title="Ramka z przejściem kolorów i poświatą">▢ Ramka</button><button onclick="cuNew('arc')">◠ Łuk</button><button onclick="cuNew('vinyl')">💿 Winyl</button><button onclick="cuNew('grad')">▦ Gradient</button><button onclick="cuNew('aclk')" title="Zegar analogowy">🕒 Zegar</button><button onclick="cuNew('line')">╱ Linia</button><button onclick="cuNew('text')">T Napis</button><button onclick="cuNew('data')">◈ Dane</button><button onclick="cuNew('img')">🖼 Ikona</button><button onclick="cuNew('photo')" title="Wspólne zdjęcia ekranu głównego (z zakładki Zdjęcia i tło), dopasowane do pastylki">🏠 Zdjęcia strony głównej</button><button onclick="cuNew('pic')" title="Osobne zdjęcia tylko dla tej strony – każda strona może mieć inne">🖼 Własne zdjęcie (ta strona)</button><button onclick="cuNew('eq')">📊 Korektor</button><button onclick="cuNew('bar')">▬ Pasek</button><button onclick="cuNew('slogo')">🏷 Logo stacji</button><button onclick="cuNew('seg')" title="Zegar cyfrowy w stylu wyświetlacza 7-segmentowego (24 h)">🔢 Zegar cyfrowy</button><button onclick="cuNew('cover')" title="Okładka granego utworu (z internetu); gdy jej nie ma, pokazuje logo stacji">💿 Okładka albumu</button><button onclick="cuNew('wx')">⛅ Pogoda</button><button class=pri onclick=cuDemo2() title="Drugi, ładniejszy szablon: okładka albumu, przewijany wykonawca i tytuł, korektor, pogoda i głośność w kafelkach – możesz go dowolnie zmieniać" style="grid-column:1/-1;text-align:center">🌟 Szablon 2 – neon z okładką</button></div></div></div><div class=cul><canvas id=cuc width=480 height=320></canvas><div class=cutl2><b>Wyrównaj do ekranu:</b><div class=f><button onclick="cuAl('l')" title="Do lewej">⇤ Lewo</button><button onclick="cuAl('ch')" title="Środek poziomo">↔ Środek</button><button onclick="cuAl('r')" title="Do prawej">⇥ Prawo</button><button onclick="cuAl('t')" title="Do góry">⤒ Góra</button><button onclick="cuAl('cv')" title="Środek pionowo">↕ Środek</button><button onclick="cuAl('b')" title="Na dół">⤓ Dół</button></div></div>
<div class=f><input type=file id=cupgf class=hide accept=.json onchange="cuPgImp(this.files[0]);this.value=''"><button onclick=cuExp()>⤓ Eksport</button><button onclick="$('#cuf').click()">⤒ Import</button><label style="margin:0">Tło tej strony <input type=color id=cubg value="#050c1e" oninput=cuMeta()></label><button onclick=cuBgPic() title="Własne zdjęcie w tle tylko tej strony (nie zmienia innych stron ani ekranu głównego)">🖼 Zdjęcie w tle tej strony</button><button onclick=cuBgDel() title="Usuń zdjęcie z tła tej strony">✕</button><input type=checkbox id=cuph class=hide><button onclick=cuShotRadio() title="Pobiera prawdziwy obraz z wyświetlacza radia (480×320) – dokładnie to, co widać na radiu">📷 Zrzut ekranu z radia</button><button id=cutst onclick=cuTestToggle() title="Wstawia najdłuższe możliwe dane (data, temperatura, tytuł…) i pokazuje na czerwono, co się nie mieści">🧪 Test ekranu</button><input type=file id=cuf class=hide accept=".json,application/json" onchange="cuImp(this.files[0]);this.value=''"></div>
<div class=f style="gap:6px;margin:2px 0;font-size:12px"><b style="font-size:12px">Podgląd:</b><select id=cuz onchange=cuZoom() title="Wielkość podglądu ekranu"><option value=70>mały</option><option value=85>średni</option><option value=100 selected>1:1</option><option value=125>duży</option></select><b style="font-size:12px">Siatka:</b><label style="margin:0;font-size:12px"><input type=checkbox id=cugs onchange=cuGrid()> przyciągaj</label><label style="margin:0;font-size:12px"><input type=checkbox id=cugv onchange=cuGrid()> pokaż</label><select id=cugn onchange=cuGrid() style="font-size:13px"><option>1</option><option>2</option><option>4</option><option>5</option><option>8</option><option selected>10</option><option>16</option><option>20</option><option>30</option><option>40</option><option>50</option></select><label style="margin:0;font-size:12px" title="Elementy nie wyjadą poza ekran 480×320. Odznacz, jeśli chcesz np. pół płyty."><input type=checkbox id=cuedge checked> 🔒 w ekranie</label></div>
</div>
<div class=cur><div class=cuh>Elementy <span id=cucnt class=chip></span> <small style="color:var(--m);font-weight:400">(pierwszy jest na spodzie, ostatni na wierzchu)</small></div><div id=culist></div><div id=cuprop class=card></div></div></div>
<div id=cuopt class="cumodal hide"></div></div>
<div class=card data-g=a data-sub=col><div class=f style="justify-content:space-between"><b>Kolory elementów</b><div class=f><button class=pri onclick=saveSet()>Zapisz ustawienia</button><button onclick=colReset()>Przywróć domyślne</button></div></div>
<small style="color:var(--m)">Zmiana działa od razu na ekranie radia.</small>
<div style="margin:8px 0"><label style="margin:0">Przezroczystość paneli (<span id=povt>ekran standardowy</span>): <b id=povl>0%</b></label><input id=pov type=range min=0 max=100 step=5 value=0 style="width:100%" oninput="$('#povl').textContent=this.value+'%'" onchange=povSet(this.value)><small style="color:var(--m)">0% = pełne tło paneli (jak dotąd). Wyższa wartość pokazuje zdjęcie w tle przez panele, napisy i ramki zostają.</small></div>
<div class=f style="margin:10px 0"><b>Profile:</b><select id=pfsel></select><button onclick=pfLoad()>Wczytaj</button><button onclick=pfDel()>Usuń</button><input id=pfn placeholder="Nazwa nowego profilu" style="flex:1;min-width:140px"><button class=pri onclick=pfSave()>Zapisz bieżące kolory</button></div><div id=cols2></div></div>
<div class=card data-g=a data-sub=rt><div class=f style="justify-content:space-between"><b class=neo>GOTOWE MOTYWY RADIA</b><button class=pri onclick=saveSet()>Zapisz ustawienia</button></div><small style="color:var(--m);display:block;margin:4px 0 8px">Dark Neon (główny) jest stały. Pozostałe możesz usunąć z listy przyciskiem ✕ (wracają przyciskiem „Przywróć usunięte”). Twoje profile zostają bez zmian.</small><div class=f><button onclick=bkSave()>⬇ Zapisz wygląd do pliku</button><button onclick="$('#bkf').click()">⬆ Wczytaj wygląd z pliku</button><button onclick="lcReset();toast('Wyczyszczono kolory listy na stronie')">↺ Domyślne kolory listy (strona)</button><button class=pri onclick="dnMain()">🌃 Dark Neon (główny)</button></div>
<div class=f id=rtl></div>
</div>
<div class=card data-g=a data-sub=zs><b class=neo>MOJE ZESTAWY</b><div style="color:var(--m);font-size:13px;margin:4px 0 10px;line-height:1.45">Tu zapisujesz swoje wyglądy pod własną nazwą i wracasz do nich jednym kliknięciem. Wszystko leży w jednym folderze w pamięci radia. Każdy zestaw możesz też pobrać jako plik na komputer i wczytać na innym radiu.</div>
<div class=f style="gap:8px;flex-wrap:wrap;align-items:flex-end"><label style="display:flex;flex-direction:column;gap:3px;font-size:13px;color:var(--m)">Co zapisać?<select id=zst><option value=kol>🎨 Kolory ekranu</option><option value=uk>🧩 Układ elementów</option><option value=wl>🛠 Własny ekran</option><option value=all>📺 Cały wyświetlacz (wszystko razem)</option></select></label>
<label style="display:flex;flex-direction:column;gap:3px;font-size:13px;color:var(--m)">Nazwa zestawu<input id=zsn placeholder="np. Wieczorny niebieski" maxlength=40 style="min-width:220px"></label><button class=pri onclick=zsSave()>💾 Zapisz bieżący wygląd jako zestaw</button></div>
<div id=zsh style="color:var(--m);font-size:12px;margin:6px 0 12px"></div>
<div class=f style="justify-content:space-between;margin-top:6px"><b>Zapisane zestawy</b><div class=f><button onclick="$('#zsf').click()">📂 Wczytaj z pliku</button><input id=zsf type=file accept=.json class=hide onchange=zsFile(this)></div></div>
<div id=zsl style="margin-top:8px"></div></div>
<div class=card data-g=a data-sub=ph><div id=bgbox style="margin:0 0 14px;padding:10px;border:1px solid var(--l);border-radius:10px"><b class=neo>TŁO EKRANU</b>
<small style="color:var(--m);display:block;margin:4px 0 8px">Własne zdjęcie zamiast tła radia (ekran główny i pogoda). Kadrujesz je do wymiaru ekranu 480×320 i ustawiasz przyciemnienie, żeby napisy były czytelne.</small>
<div class=f style="gap:10px"><label style="margin:0;display:flex;flex-direction:row;align-items:center;gap:6px"><input type=checkbox id=bgon onchange=bgOnSet()> Używaj własnego tła</label><label class="pri btn" style="margin:0;cursor:pointer;padding:6px 12px;border-radius:10px">＋ Wybierz zdjęcie<input type=file id=bgf accept="image/*,.heic,.heif" style="display:none" onchange="bgPick(this.files[0]);this.value=''"></label><button id=bgdel onclick=bgDel()>🗑 Usuń własne tło</button></div>
<div class=f style="margin-top:8px"><span style="color:var(--m)">Przyciemnienie:</span><b id=bgdv style="min-width:42px">0%</b><input type=range id=bgd min=0 max=85 step=5 value=0 style="flex:1;min-width:140px" oninput="$('#bgdv').textContent=this.value+'%'" onchange=bgDimSet(this.value)></div></div>
<div class=f style="justify-content:space-between"><b class=neo>ZDJĘCIA W ŚRODKU EKRANU</b><button class=pri onclick=phSave()>Zapisz ustawienia</button></div>
<small style="color:var(--m);display:block;margin:4px 0 8px">Zamiast winyla z logo stacji radio pokazuje Twoje zdjęcia (bez logo i nazwy stacji). Zmiana działa od razu na ekranie radia.</small>
<div class=f style="gap:10px;flex-wrap:wrap"><label style="margin:0">Środek ekranu<select id=phmode onchange=phChg()><option value=0>Winyl + logo stacji</option><option value=1>Zdjęcie okrągłe (z łukami)</option><option value=2>Zdjęcie kwadratowe (bez łuków)</option></select></label>
<label style="margin:0">Zmiana zdjęć<select id=phsec onchange=phChg()><option value=0>Jedno stałe zdjęcie</option><option value=10>co 10 s</option><option value=30>co 30 s</option><option value=60>co 1 min</option><option value=300>co 5 min</option><option value=900>co 15 min</option></select></label>
<label style="margin:0;display:flex;flex-direction:row;align-items:center;gap:6px"><input type=checkbox id=phrand onchange=phChg()> Losowa kolejność</label></div>
<div class=f style="margin:10px 0 6px;justify-content:space-between"><b>Zdjęcia: <span id=phcnt>0 / 20</span></b><label class="pri btn" style="margin:0;cursor:pointer;padding:6px 12px;border-radius:10px">＋ Dodaj zdjęcie<input type=file id=phf accept="image/*,.heic,.heif" style="display:none" onchange="phPick(this.files[0]);this.value=''"></label></div>
<small id=phhint style="color:var(--m);display:block;margin-bottom:6px">Przy jednym stałym zdjęciu kliknij ★ przy wybranym zdjęciu.</small>
<div id=phgrid class=phg></div></div>
<div class=card data-g=n><b>Wi-Fi</b> <button onclick="scan(1)">↻ Szukaj sieci</button> <button onclick="if(confirm('Zrestartować radio?'))act('/api/restart','Restart…')">⏻ Restart radia</button><div id=wfs style="margin:10px 0"></div><b style="font-size:13px">Sieci w okolicy</b> <small style="color:var(--m)">(kliknij, żeby wpisać nazwę)</small><div id=nets style="margin:8px 0"></div>
<div class=f><input id=ssid placeholder="Nazwa sieci"><input id=pass type=password placeholder="Hasło"><button class=pri onclick="wfDo('add')">＋ Dodaj do zapisanych</button><button onclick="wfDo('use')">Połącz teraz</button></div><small style="color:var(--m)">„Dodaj do zapisanych” nie przerywa grania. „Połącz teraz” restartuje radio.</small></div>
<div data-g=all style="margin:14px 0"><button class=pri onclick=saveSet()>Zapisz ustawienia</button> <span id=msg2></span></div></section>
<section id=s4 class=hide><div class=card data-sub=up><b>⬆ Aktualizacja programu radia</b><div style="color:var(--m);font-size:13px;margin:4px 0 8px">Twoja wersja: <b id=otcur>-</b>. Radio samo pobierze nową wersję z GitHuba (plik firmware.bin z najnowszego wydania) albo wgrasz plik .bin sam. Podczas aktualizacji muzyka się zatrzymuje, a radio restartuje się po kilkudziesięciu sekundach. Stacje i ustawienia zostają.</div>
<div class=f><span>Repozytorium GitHub</span><input id=otrepo style="width:260px" placeholder="konto/repozytorium"><button onclick=otChk()>🔎 Sprawdź aktualizację</button></div>
<div id=otmsg style="margin:8px 0;color:var(--m)"></div><pre id=otnote class=hide style="white-space:pre-wrap;color:var(--m);font-size:13px;margin:0 0 8px"></pre>
<div class=f><button class="pri hide" id=otgo onclick=otGo()>⬆ Aktualizuj teraz</button><button onclick="window.open('https://haczek14.github.io/DarkNeon-V2-Radio-ESP32/','_blank')">🔌 Instalacja kablem i czyszczenie pamięci</button></div>
<div id=otbar class=hide style="height:14px;border-radius:8px;background:rgba(255,255,255,.1);overflow:hidden;margin:8px 0"><div id=otfill style="height:100%;width:0;background:linear-gradient(90deg,var(--a,#27c4ff),var(--b,#ff9f1a))"></div></div>
<hr style="border:0;border-top:1px solid rgba(255,255,255,.12);margin:12px 0"><div class=f><button onclick="$('#otf').click()">📁 Wgraj plik .bin z komputera</button><input type=file id=otf accept=".bin" class=hide onchange=otUp(this)></div></div>
<div class=card data-sub=rm><b>🔔 Przypomnienia</b><div style="color:var(--m);font-size:13px;margin:4px 0 8px">Napis pojawia się w dolnym polu ekranu (Wygląd i układ → Panele i pola → dolne pole → „przypomnienia”) od wybranej liczby dni przed terminem do dnia włącznie, np. „Za 3 dni: urodziny Ani” albo „Jutro: spotkanie 18:00”. To mogą być urodziny, spotkania, wizyty, rocznice – cokolwiek. Wpisy powtarzają się co roku. Lista jest tylko w Twoim radiu i w pliku na Twoim komputerze – nigdzie więcej.</div>
<div class=f><button onclick=remTpl()>⬇ Pobierz szablon (.csv)</button><button onclick="$('#remf').click()">⬆ Wczytaj z pliku</button><input type=file id=remf accept=".csv,.txt" class=hide onchange=remFile(this)><button onclick=remExp()>⬇ Zapisz listę do pliku</button></div>
<div style="color:var(--m);font-size:13px;margin:6px 0">🟢 wpis włączony – kliknij, żeby go wyłączyć (wyłączony nie pokazuje się na ekranie radia, ale zostaje na liście) · ✏️ edycja · 🗑 usunięcie · kliknij nazwę grupy, żeby ją rozwinąć lub zwinąć</div><div id=remlist style="margin:10px 0"></div><div style="max-width:420px;margin:10px 0"><b>📅 Kalendarz</b> <small style="color:var(--m)">kliknij dzień, żeby go wybrać do nowego przypomnienia</small><div id=cal></div></div>
<div class=f><select id=remkd onchange=remKdCh() title="Rodzaj wpisu"><option value=0>⏰ Przypomnienie</option><option value=1>⏳ Odliczanie do daty</option><option value=2>📅 Dni od daty</option></select><select id=remic onchange=remIcCh()></select><select id=remd></select><select id=remm></select><input id=remt maxlength=24 placeholder="Tekst, np. urodziny Ani, spotkanie 18:00" style="flex:1;min-width:160px"><button onclick=remAdd()>＋ Dodaj</button></div>
<div class=f style="margin-top:6px"><label style="margin:0"><input type=checkbox id=remyr checked onchange=remYr()> powtarzaj co roku</label><select id=remy class=hide></select><span style="color:var(--m);font-size:13px" id=remyn>Bez zaznaczenia przypomnienie jest jednorazowe i samo znika dzień po terminie.</span><label style="margin:0">Czytaj o godz. <select id=remh></select></label><label style="margin:0">min <select id=remmi></select></label><label id=remawl class=hide style="margin:0"><input type=checkbox id=remaw checked> pokazuj na ekranie cały czas</label><label style="margin:0">Wyprzedzenie <select id=reml><option value=-1>ogólne</option><option value=0>w dniu</option><option value=1>1 dzień</option><option value=2>2 dni</option><option value=3>3 dni</option><option value=7>7 dni</option><option value=14>14 dni</option></select></label></div>
<div class=f style="margin-top:8px"><span>Pokazuj od</span><input type=number id=remdays min=1 max=14 value=7 style="width:64px" onchange=remOpt()><span>dni przed</span></div>
<div class=f style="margin-top:8px"><button class=pri onclick=remSave()>Zapisz w radiu</button><span id=remmsg style="color:var(--m)"></span></div>
<div style="border-top:2px solid var(--a);margin-top:14px;padding-top:10px"><b>🔊 Czytanie na głos</b><div style="color:var(--m);font-size:13px;margin:4px 0 8px">Radio wycisza stację, czyta dzisiejsze przypomnienia głosem Google (potrzebny internet) i wraca do tej samej stacji. Czyta po włączeniu radia, o północy oraz o godzinie ustawionej przy przypomnieniu.</div>
<div class=f><label style="margin:0"><input type=checkbox id=rsp onchange=remSp()> Czytaj przypomnienia na głos</label><span>po</span><select id=rmin onchange=remSp()></select><span>min od włączenia radia</span></div>
<div style="color:var(--m);font-size:13px;margin:8px 0 4px">Które rodzaje czytać:</div><div class=f id=rkinds></div>
<div class=f style="margin-top:8px"><button onclick=remTest()>🔊 Przeczytaj teraz (próba)</button><span style="color:var(--m);font-size:13px">Szybkie dodawanie z telefonu: <a id=remq href="/dodaj" target=_blank>/dodaj</a> (dodaj do ekranu głównego telefonu)</span></div></div></div>
<div class=card data-sub=fi><b>🔌 Pierwsza instalacja i czyszczenie pamięci</b><div style="color:var(--m);font-size:13px;margin:4px 0 8px">Zwykłe aktualizacje robisz w zakładce „Aktualizacja” (bez kabla). Kabel jest potrzebny tylko za <b>pierwszym razem</b> (nowa płytka), przy <b>pełnym czyszczeniu</b> (Erase) albo gdy radio przestało się uruchamiać.<ol style="margin:8px 0 0 18px;padding:0"><li>Na komputerze (Chrome lub Edge) otwórz stronę instalacji: <a href="https://haczek14.github.io/DarkNeon-V2-Radio-ESP32/" target=_blank style="color:var(--a,#27c4ff)">haczek14.github.io/DarkNeon-V2-Radio-ESP32</a>.</li><li>Podłącz radio kablem USB (kabel musi przesyłać dane).</li><li>Kliknij „Zainstaluj radio”, wybierz port i zaznacz <b>„Erase device” (wyczyść urządzenie)</b>, jeśli chcesz zacząć od zera.</li><li>Jeśli port się nie pokazuje: przytrzymaj przycisk BOOT, kliknij RESET (lub podłącz USB z wciśniętym BOOT), puść BOOT i spróbuj ponownie.</li><li>Po instalacji połącz się telefonem z siecią „RadioSetup” i wpisz dane swojego Wi-Fi.</li></ol>Przed czyszczeniem zapisz „pełną kopię” (zakładka Wygląd i kopia). Czyszczenie kasuje stacje, zdjęcia, ustawienia i hasło Wi-Fi.</div></div>
<div class=card data-sub=bk style="order:0"><b>🧹 Czyszczenie pamięci radia</b><div style="color:var(--m);font-size:13px;margin:4px 0 8px">Usuwa zbędne pliki: logo usuniętych stacji, zdjęcia spoza galerii, nieużywane zdjęcia z kreatora ekranu, resztki po nieudanym wgrywaniu i stare kopie ustawień. Twoje stacje, zdjęcia, zestawy i ustawienia zostają.</div><div class=f><button class=pri onclick=cleanGo()>🧹 Wyczyść zbędne pliki</button><span id=cleanres style="color:var(--m)"></span></div></div>
<div class=card data-sub=bk style="order:0"><b>📁 Folder na zapisy z panelu</b><div style="color:var(--m);font-size:13px;margin:4px 0 10px">Wskaż raz folder na komputerze (np. Dokumenty\DarkNeon) – kopie, lista stacji, wygląd, układy stron i zrzuty ekranu będą się zapisywać od razu tam, zamiast do folderu Pobrane. Działa w Chrome i Edge na komputerze.</div><div class=f style="align-items:center"><button class=pri onclick=dnPick()>📁 Wybierz folder</button><button onclick=dnOff()>Wyłącz</button><span id=dnst style="color:var(--m)"></span></div></div>
<div class=card data-sub=bk><b>💾 Zapis i kopia – 3 najważniejsze rzeczy</b><div style="color:var(--m);font-size:13px;margin:4px 0 10px">Wszystko, co ustawiasz w panelu, od razu zapisuje się w radiu. Tutaj robisz kopię na komputerze albo wczytujesz ją z powrotem (np. po wgraniu nowego programu). Pliki nie zawierają hasła Wi-Fi.</div>
<div class=f style="align-items:center;padding:8px 0;border-top:1px solid var(--l)"><span style="width:340px;flex:none"><b>📻 Stacje</b><br><small style="color:var(--m)">lista stacji z logo</small></span><button class=pri onclick="fullSave(['st'])">⬇ Zapisz na komputerze</button></div>
<div class=f style="align-items:center;padding:8px 0;border-top:1px solid var(--l)"><span style="width:340px;flex:none"><b>🎨 Cały wygląd radia + zdjęcia</b><br><small style="color:var(--m)">kolory, motywy, układ, własny ekran (wszystkie strony), ustawienia oraz zdjęcia (galeria, tło, zdjęcia z kreatora)</small></span><button class=pri onclick="fullSave(['lk','ph'])">⬇ Zapisz na komputerze</button></div>
<div class=f style="align-items:center;padding:8px 0;border-top:1px solid var(--l)"><span style="width:340px;flex:none"><b>🔔 Przypomnienia</b><br><small style="color:var(--m)">przypomnienia, odliczanie i dni od daty</small></span><button class=pri onclick="fullSave(['rm'])">⬇ Zapisz na komputerze</button></div>
<div class=f style="align-items:center;padding:8px 0;border-top:1px solid var(--l)"><span style="width:340px;flex:none"><b>📦 Wszystko naraz</b><br><small style="color:var(--m)">plik większy (kilka MB)</small></span><button onclick="fullSave(['st','ph','lk','rm'])">⬇ Zapisz wszystko</button></div>
<div class=f style="align-items:center;padding:10px 0 0;border-top:2px solid var(--a)"><span style="width:340px;flex:none"><b>⬆ Wczytaj z pliku</b><br><small style="color:var(--m)">dowolny plik z góry (także stary plik wyglądu)</small></span><button onclick="$('#fkf').click()">⬆ Wybierz plik i wczytaj</button><input type=file id=fkf accept=".json,application/json" class=hide onchange=fullLoad(this)></div></div>
<div class=card data-sub=st><div id=st class=st2></div></div>
<div class=card data-sub=lg><b>Ostatnie komunikaty audio</b><pre id=alog style="white-space:pre-wrap;color:var(--m);font-size:13px;margin:8px 0 0"></pre></div></section>
<section id=s6 class=hide></section>
<section id=s5 class=hide></section>
</main><footer style="text-align:center;color:var(--m);font-size:12px;padding:18px 10px 26px">DarkNeon V2 · by Haczek · © 2026 Haczek – wszelkie prawa zastrzeżone</footer><div id=pm class=hide><div class=card>
<div class=f style="justify-content:space-between"><b class=neo>NOWE ZDJĘCIE</b><button onclick=pmClose()>✕</button></div>
<div style="text-align:center;margin:8px 0"><canvas id=pmc width=240 height=240 style="max-width:100%;border:1.5px solid var(--a);background:#000;touch-action:none;border-radius:8px"></canvas>
<small style="display:block;color:var(--m)">Cały kwadrat = tryb kwadratowy. Przerywane kółko = obszar widoczny w trybie okrągłym. Przeciągnij zdjęcie, żeby je przesunąć.</small></div>
<label>Rozmiar: <b id=pmsv>100%</b></label><input type=range id=pms min=50 max=300 value=100 style="width:100%" oninput="PM.sc=this.value/100;$('#pmsv').textContent=this.value+'%';pmDraw()">
<div class=f style="margin-top:10px;justify-content:flex-end"><button onclick="PM.ox=PM.oy=0;pmDraw()">⌖ Wyśrodkuj</button><button onclick=pmClose()>Anuluj</button><button class=pri onclick=pmApply()>Dodaj do radia</button></div>
</div></div>
<div id=bm class=hide><div class=card>
<div class=f style="justify-content:space-between"><b class=neo>WŁASNE TŁO EKRANU</b><button onclick=bmClose()>✕</button></div>
<div style="text-align:center;margin:8px 0"><canvas id=bmc width=480 height=320 style="max-width:100%;border:1.5px solid var(--a);background:#000;touch-action:none;border-radius:8px"></canvas>
<small style="display:block;color:var(--m)">Cały obraz = ekran radia (480×320). Przeciągnij zdjęcie, żeby je przesunąć. Podgląd pokazuje przyciemnienie.</small></div>
<label>Rozmiar: <b id=bmsv>100%</b></label><input type=range id=bms min=100 max=400 value=100 style="width:100%" oninput="BM.sc=this.value/100;$('#bmsv').textContent=this.value+'%';bmDraw()">
<label>Przyciemnienie: <b id=bmdv>0%</b></label><input type=range id=bmd min=0 max=85 step=5 value=0 style="width:100%" oninput="BM.dim=+this.value;$('#bmdv').textContent=this.value+'%';bmDraw()">
<div class=f style="margin-top:10px;justify-content:flex-end"><button onclick="BM.ox=BM.oy=0;bmDraw()">⌖ Wyśrodkuj</button><button onclick=bmClose()>Anuluj</button><button class=pri onclick=bmApply()>Użyj jako tło</button></div>
</div></div>
<div id=lm class=hide><div class=card>
<div class=f style="justify-content:space-between"><b class=neo>LOGO STACJI</b><button onclick=lmClose()>✕</button></div>
<div id=lmt style="color:var(--m);margin:2px 0 8px"></div>
<div class=f style="justify-content:center;gap:16px"><div style="text-align:center"><canvas id=lmc width=168 height=168 style="border-radius:10px;background:#000;border:1.5px solid var(--a);touch-action:none"></canvas><small style="display:block;color:var(--m)">kwadrat (pastylka) – tu przeciągasz</small></div>
<div style="text-align:center"><canvas id=lmc2 width=168 height=168 style="border-radius:50%;background:#000;border:1.5px solid var(--o)"></canvas><small style="display:block;color:var(--m)">koło (winyl)</small></div>
<div style="text-align:center"><canvas id=lmcur width=84 height=84 style="border-radius:8px;background:#000;border:1.5px solid var(--l)"></canvas><small style="display:block;color:var(--m)">obecne logo</small></div></div>
<label>Rozmiar obrazu: <b id=lmsv>80%</b></label><input type=range id=lms min=40 max=300 value=80 style="width:100%" oninput="LM.sc=this.value/100;$('#lmsv').textContent=this.value+'%';lmDraw()">
<div class=f style="margin:10px 0 0"><span>Tło:</span><input type=color id=lmbg value="#000000" oninput="LM.bg=this.value;lmDraw()"><button onclick="LM.ox=LM.oy=0;lmDraw()">⌖ Wyśrodkuj</button><small style="color:var(--m)">Przeciągnij obraz w kwadracie, żeby go przesunąć.</small></div>
<div class=f style="margin:8px 0 0"><span>Zapisz jako:</span><select id=lmsh onchange="LM.shape=this.value;lmDraw()"><option value=sq>kwadrat (domyślnie)<option value=ci>koło (rogi w kolorze tła)</select><small style="color:var(--m)">Kwadrat wypełnia pastylkę, a na winylu radio samo wycina z niego koło.</small></div>
<div class=lmt><button id=lmb0 onclick=lmTab(0)>📁 Plik / zdjęcie</button><button id=lmb1 onclick=lmTab(1)>🌐 Z adresu URL</button><button id=lmb2 onclick=lmTab(2)>🔍 Szukaj w bazie</button></div>
<div id=lmp0><input type=file id=lmf accept="image/*,.heic,.heif" style="width:100%" onchange=lmFile(this.files[0])><small style="color:var(--m)">Na telefonie możesz wybrać zdjęcie z galerii albo zrobić nowe aparatem.</small></div>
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
const GBOX=[[139,6,202,64],[10,22,112,26],[360,22,118,26],[6,79,156,177],[318,79,156,177],[6,265,189,47],[205,242,70,62],[285,265,189,47]];
const GNAME=['Zegar (cały panel)','Wi-Fi i dBm','Głośność','Panel pogody (cały)','Panel „Teraz gra” (cały)','Dolne lewe pole (całe)','Środek – NA ŻYWO','Dolne prawe pole (całe)'];
const EBOX=[[144,8,192,40],[141,48,198,18],[40,88,116,18],[20,88,14,18],[14,108,62,48],[76,114,68,42],[145,119,12,18],[16,159,140,18],[14,178,70,18],[88,178,70,18],[16,200,138,3],[18,210,12,16],[38,210,118,18],[16,232,18,14],[38,230,118,18],[326,88,90,15],[450,83,16,20],[326,108,140,28],[326,137,140,22],[326,176,140,40],[326,224,140,5],[326,232,56,15],[402,232,64,15],[16,280,18,18],[42,279,60,20],[104,279,46,20],[142,279,42,20],[297,279,165,20],[0,60,480,3],[126,26,2,26],[354,22,2,30]];
const EPAR=[0,0,3,3,3,3,3,3,3,3,3,3,3,3,3,4,4,4,4,4,4,4,4,5,5,5,5,7,0,1,2];
const ENAME=['Godzina','Data','Miejscowość','Ikona pinezki','Ikona pogody','Temperatura','Litera C przy temperaturze','Opis pogody','Min','Maks','Linia pozioma','Ikona kropli','Wilgotność','Ikona wiatru','Wiatr','Napis „Teraz gra”','Ikona nuty','Nazwa stacji (góra)','Wykonawca i tytuł (dół)','Widmo (słupki)','Pasek bufora','Czas odtwarzania','Bufor %','Gwiazdka','Licznik ulubionych','Rodzaj strumienia (MP3…)','Bitrate','Nazwa stacji','Linia pozioma pod górnym paskiem','Kreska pionowa (przy Wi-Fi)','Kreska pionowa (przy głośności)'];
const EGRP=['Zegar','Zegar','Pogoda','Pogoda','Pogoda','Pogoda','Pogoda','Pogoda','Pogoda','Pogoda','Pogoda','Pogoda','Pogoda','Pogoda','Pogoda','Teraz gra','Teraz gra','Teraz gra','Teraz gra','Teraz gra','Teraz gra','Teraz gra','Teraz gra','Dolne lewe pole','Dolne lewe pole','Dolne lewe pole','Dolne lewe pole','Dolne prawe pole','Linie i kreski','Linie i kreski','Linie i kreski'];
const EBOLD=[1,1,1,-1,-1,1,1,1,1,1,-1,-1,1,-1,1,1,-1,1,1,-1,-1,1,1,-1,1,1,1,1,-1,-1,-1]; // 1 pogrubiony, 0 zwykły, -1 bez tekstu
let LDV=null;const LDEF=()=>LDV?JSON.parse(JSON.stringify(LDV)):({o:Array.from({length:8},()=>[0,0,0]),e:Array.from({length:31},()=>[0,0,0,0]),bgy:244,bgh:36});
const cl=(v,a,b)=>Math.max(a,Math.min(b,v));
function clampAll(){const o=LOD.o;while(LOD.e.length<31)LOD.e.push([0,0,0,0]);o.forEach((v,i)=>{const b=GBOX[i];v[0]=cl(v[0],-b[0],480-b[0]-b[2]);v[1]=cl(v[1],-b[1],320-b[1]-b[3])});
 LOD.e.forEach((v,i)=>{const b=EBOX[i],g=o[EPAR[i]];v[0]=cl(v[0],-(b[0]+g[0]),480-(b[0]+g[0])-b[2]);v[1]=cl(v[1],-(b[1]+g[1]),320-(b[1]+g[1])-b[3]);v[2]=cl(v[2],-4,4)})}
function lget(){return LSEL[0]=='g'?LOD.o[+LSEL.slice(1)]:LOD.e[+LSEL.slice(1)]}
async function loadLo(){try{LDV=await(await fetch('/api/layoutdef')).json();LOD=await(await fetch('/api/layout')).json();while(LOD.e.length<31)LOD.e.push([0,0,0,0]);LP=await(await fetch('/api/layprofiles')).json()}catch(e){toast('Nie można pobrać układu');return}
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

var DNF={h:null,n:''};
function dnDb(){return new Promise((ok,no)=>{const r=indexedDB.open('dnfold',1);r.onupgradeneeded=()=>r.result.createObjectStore('k');r.onsuccess=()=>ok(r.result);r.onerror=()=>no(r.error)})}
async function dnPut(h){try{const d=await dnDb();const t=d.transaction('k','readwrite');h?t.objectStore('k').put(h,'h'):t.objectStore('k').delete('h')}catch(e){}}
async function dnLoad(){try{const d=await dnDb();const r=d.transaction('k').objectStore('k').get('h');r.onsuccess=()=>{if(r.result){DNF.h=r.result;DNF.n=r.result.name}dnShow()}}catch(e){}}
function dnShow(){const e=document.getElementById('dnst');if(e)e.textContent=DNF.h?'Zapis do folderu: '+DNF.n:(window.showDirectoryPicker?'Brak – pliki idą do folderu Pobrane':(window.isSecureContext===false?'Chrome blokuje wybór folderu na stronie http – włącz flagę chrome://flags/#unsafely-treat-insecure-origin-as-secure i wpisz adres radia (patrz instrukcja)':'Ta przeglądarka nie obsługuje wyboru folderu – użyj Chrome lub Edge na komputerze'))}
async function dnPick(){if(!window.showDirectoryPicker){toast(window.isSecureContext===false?'Strona http – włącz flagę chrome://flags/#unsafely-treat-insecure-origin-as-secure (patrz instrukcja)':'Użyj Chrome lub Edge na komputerze');return}try{const h=await showDirectoryPicker({id:'darkneon-zapis',mode:'readwrite',startIn:'documents'});DNF.h=h;DNF.n=h.name;await dnPut(h);dnShow();toast('Zapisy będą trafiać do folderu „'+h.name+'”')}catch(e){}}
async function dnOff(){DNF.h=null;DNF.n='';await dnPut(null);dnShow();toast('Wyłączone – pliki idą do folderu Pobrane')}
async function dnWrite(a){const h=DNF.h;if(await h.queryPermission({mode:'readwrite'})!=='granted'&&await h.requestPermission({mode:'readwrite'})!=='granted')throw 0;const bl=await (await fetch(a.href)).blob();let nm=a.download,i=1;const m=nm.match(/^(.*?)(\.[^.]*)?$/);for(;;){try{await h.getFileHandle(nm);i++;nm=m[1]+' ('+i+')'+(m[2]||'')}catch(e){break}}const fh=await h.getFileHandle(nm,{create:true}),w=await fh.createWritable();await w.write(bl);await w.close();toast('Zapisano w folderze „'+DNF.n+'”: '+nm)}
(function(){const oc=HTMLAnchorElement.prototype.click;HTMLAnchorElement.prototype.click=function(){const a=this;if(!DNF.h||!a.download)return oc.call(a);dnWrite(a).catch(()=>{toast('Nie udało się zapisać w wybranym folderze – zwykłe pobieranie');oc.call(a)})}})();
dnLoad();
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
const b64=b=>{let s='';const u=new Uint8Array(b);for(let i=0;i<u.length;i+=8192)s+=String.fromCharCode.apply(null,u.subarray(i,i+8192));return btoa(s)};
const unb64=t=>{const s=atob(t),u=new Uint8Array(s.length);for(let i=0;i<s.length;i++)u[i]=s.charCodeAt(i);return u};
async function stExp(){toast('Przygotowuję plik z logo…');const L=[];for(const s of ST){const c=Object.assign({},s);delete c.logoData;if(s.logo){try{const r=await fetch('/api/logo?id='+s.id);if(r.ok)c.logoData=b64(await r.arrayBuffer());else c.logo=false}catch(e){c.logo=false}}L.push(c)}
const B={app:'DarkNeon V2 by Haczek',type:'stations',v:2,date:new Date().toISOString(),count:L.length,stations:L};const a=document.createElement('a');a.href=URL.createObjectURL(new Blob([JSON.stringify(B)],{type:'application/json'}));a.download='DarkNeon_stacje_'+new Date().toISOString().slice(0,10)+'.json';document.body.appendChild(a);a.click();a.remove();toast('Zapisano listę: '+L.length+' stacji (z logo: '+L.filter(x=>x.logoData).length+')')}
async function stImp(inp){const f=inp.files[0];inp.value='';if(!f)return;let B;try{B=JSON.parse(await f.text())}catch(e){toast('To nie jest plik z listą stacji');return}
const L=Array.isArray(B)?B:(B&&B.stations);if(!Array.isArray(L)||!L.length||!L.every(x=>x&&x.name&&x.url)){toast('Plik nie zawiera listy stacji');return}
const rp=confirm('W pliku jest stacji: '+L.length+'.\n\nOK = ZASTĄP obecną listę (masz teraz '+ST.length+' stacji)\nAnuluj = DOPISZ je na końcu obecnej listy');
const nl=[],had=new Set(ST.filter(x=>x.logo).map(x=>x.id));
if(rp){ST=L.map(x=>{const c=Object.assign({},x);if(c.logoData){nl.push([c.id,c.logoData]);c.logo=true}else c.logo=had.has(c.id);delete c.logoData;return c})}
else{let id=Math.max(0,...ST.map(x=>x.id))+1;L.forEach(x=>{const c=Object.assign({},x);c.id=id++;if(c.logoData){nl.push([c.id,c.logoData]);c.logo=true}else c.logo=false;delete c.logoData;ST.push(c)})}
render();if(typeof fill=='function')fill();const ok=await saveSt();let lf=0;
if(ok)for(const [id,d] of nl){try{await upLogo(id,new Blob([unb64(d)]));if(typeof LC!='undefined')delete LC[id]}catch(e){lf++}}
render();toast(ok?'Wczytano listę stacji ('+ST.length+(nl.length?', logo: '+(nl.length-lf):'')+')':'Wczytano, ale zapis w radiu się nie udał')}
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
let COLALL=false;   // (przycisk „Pokaż wszystkie kolory” usunięty: edytujesz tylko to, co jest na otwartej stronie)
let COLP=null;
async function loadCols(){CL=await(await fetch('/api/colors')).json();const by={};CL.forEach(c=>by[c.k]=c);const used=new Set();
 await cuLoadData();let ud=null;COLP=null;const pg0=SCRS.p||1;if(SCRS.on&&CU.el.length){ud=new Set();CU.el.forEach(e=>{if(e.pg&&e.pg!=pg0)return;['c','f','b','g2'].forEach(k=>{if(e[k]&&e[k][0]=='@')ud.add(e[k].slice(1))})});palN();COLP=CU.pal[pg0]=CU.pal[pg0]||{};ud.forEach(k=>{if(by[k]&&!COLP[k]){COLP[k]='#'+by[k].v;palCh(k,'#'+by[k].v)}})}
 COLALL=false;const flt=ud;
 const row=c=>{const cv=COLP&&COLP[c.k]?COLP[c.k].slice(1):c.v;return `<div class=f style="padding:5px 0;border-bottom:1px solid var(--l);gap:10px"><span>${esc(c.n)}</span><span class=f style="gap:4px;flex-wrap:nowrap"><input type=color id="c_${c.k}" value="#${cv}" oninput="colCh('${c.k}',this.value)"><input id="h_${c.k}" value="#${cv}" maxlength=7 style="width:84px;padding:6px;font-family:monospace" oninput="hexIn('${c.k}',this.value)"><button class=sm title="Kopiuj kolor" onclick="cpy('c_${c.k}')">⧉</button><button class=sm title="Wklej skopiowany kolor" onclick="pst('${c.k}')">⤓</button></span></div>`};
 const el1=ud?CU.el.map((e,i)=>[e,i]).filter(([e])=>!e.pg||e.pg==pg0):[];
 const GRN=e=>{if(e.t=='data'&&CTH[e.d]){const k=CTH[e.d],g=CGR.find(q=>q[1].includes(k));if(g)return g[0]}if(e.t=='bar'){const k=CTH[e.src]||e.src,g=CGR.find(q=>q[1].includes(k));if(g)return g[0];return CGR[2][0]}if(['rect','frame','line','grad','shape','circle'].includes(e.t))return CGR[0][0];if(['vinyl','arc','aclk','eq'].includes(e.t))return CGR[7][0];if(e.t=='wx')return CGR[3][0];if(e.t=='text')return '🔤 Napisy';return '🔹 Inne elementy'};
 const fg={},CNL={rect:{f:'Wypełnienie',b:'Obrys'},shape:{f:'Wypełnienie',b:'Obrys'},eq:{c:'Dół',f:'Środek',b:'Góra'},bar:{c:'Pasek – początek',f:'Pasek – środek',g2:'Pasek – koniec',b:'Tło paska'},frame:{c:'Kolor 1',f:'Kolor 2'},grad:{c:'Kolor 1',f:'Kolor 2'},arc:{c:'Kolor 1',f:'Kolor 2'},vinyl:{c:'Płyta',f:'Etykieta',b:'Połysk'},aclk:{c:'Wskazówki i podziałka',f:'Sekundnik',b:'Tło tarczy'},wx:{b:'Tło pod ikoną'}},EG2=e=>e.t=='bar'||e.t=='line'||(e.t=='vinyl'&&e.ic)||(+e.gm>0&&(e.t=='text'||e.t=='data'||((e.t=='rect'||e.t=='shape')&&e.f))),CNn=(e,k)=>k=='fbc'||k=='fbg'?(e.d=='rem'?'tekst, gdy brak przypomnienia':'tekst, gdy brak utworu')+(k=='fbg'?' (koniec)':e.fbg?' (początek)':''):(e.t=='text'||e.t=='data')&&EG2(e)?(k=='c'?'kolor 1 (początek)':k=='g2'?'kolor 2 (koniec)':CNL.rect[k]):(e.t=='rect'||e.t=='shape')&&EG2(e)&&k!='b'?(k=='g2'?'Wypełnienie, kolor 2':'Wypełnienie, kolor 1'):e.t=='line'?({c:'Początek',f:'Środek',g2:'Koniec'})[k]:e.t=='vinyl'&&k=='g2'?'Ikona':(CNL[e.t]&&CNL[e.t][k])||({c:'Kolor',f:'Wypełnienie',b:'Obrys'})[k];el1.forEach(([e,i])=>{const cs=['c','f','g2','b','fbc','fbg'].filter(k=>(k!='g2'||EG2(e))&&((k!='fbc'&&k!='fbg')||(FBX(e)&&e.fbn))&&typeof e[k]=='string'&&e[k][0]=='#'&&!(e.t=='wx'&&!e.alt));if(!cs.length)return;(fg[GRN(e)]=fg[GRN(e)]||[]).push(...cs.map(k=>{const id=i+'_'+k;return `<div class=f style="padding:5px 0;border-bottom:1px solid var(--l);gap:10px"><span>${esc(cuLbl(e))}${cs.length>1?' – '+CNn(e,k):''}</span><span class=f style="gap:4px;flex-wrap:nowrap"><input type=color id="ec_${id}" value="${e[k]}" oninput="elCi(${i},'${k}',this.value)"><input id="eh_${id}" value="${e[k]}" maxlength=7 style="width:84px;padding:6px;font-family:monospace" oninput="elHex(${i},'${k}',this.value)"><button class=sm title="Kopiuj kolor" onclick="cpy('ec_${id}')">⧉</button><button class=sm title="Wklej skopiowany kolor" onclick="elPst(${i},'${k}')">⤓</button></span></div>`}))});
 const fx=Object.keys(fg).map(n=>`<details class=card style="margin:8px 0;padding:12px 16px"><summary>${n} <span style="color:var(--m);font-weight:400">(${fg[n].length})</span></summary><div class=cg>${fg[n].join('')}</div></details>`).join('');
 let h=ud?`<div class=card style="margin:8px 0;padding:10px 16px"><b>Edytujesz kolory własnego ekranu (${pg0==CUWORK?'kreator':'strona '+pg0}).</b> <span style="color:var(--m);font-size:13px">${!CU.el.some(e=>!e.pg||e.pg==pg0)?'Ta strona jest pusta – dodaj elementy w kreatorze.':COLALL?'Pokazuję wszystkie kolory motywu.':'Pokazuję tylko elementy i kolory tej strony. Ekran standardowy się nie zmienia.'}</span> <button onclick="palReset()">↺ Kolory motywu</button></div>`+(fx&&!COLALL?fx:''):'<div class=card style="margin:8px 0;padding:10px 16px"><b>Edytujesz kolory ekranu standardowego.</b> <span style="color:var(--m);font-size:13px">Własny ekran ma osobne kolory: wybierz u góry „Strona 1” albo „Strona 2”.</span></div>';
 CGR.forEach(([t,ks],i)=>{const items=ks.filter(k=>by[k]&&(!flt||ud.has(k))).map(k=>{used.add(k);return by[k]});if(!items.length)return;
  h+=`<details class=card style="margin:8px 0;padding:12px 16px"><summary>${t}</summary>${i==0?'<div class=f style="justify-content:space-between;padding:8px 0;border-bottom:2px solid var(--a)"><b>Wszystkie obramówki naraz</b><input type=color id=c_all value="#19b8ff" oninput="allFr(this.value)"></div>':''}<div class=cg>${items.map(row).join('')}</div></details>`});
 const rest=flt?[]:CL.filter(c=>!used.has(c.k));if(rest.length)h+=`<details class=card style="margin:8px 0;padding:12px 16px"><summary>Inne</summary><div class=cg>${rest.map(row).join('')}</div></details>`;
 $('#cols2').innerHTML=h}
let ptm=0,ect=0,EP={};
function elCi(i,k,v){const h=$('#eh_'+i+'_'+k);if(h)h.value=v;elCol(i,k,v)}
function elHex(i,k,v){if(!hexOk(v))return;v=hx(v);const c=$('#ec_'+i+'_'+k);if(c)c.value=v;elCol(i,k,v)}
function elPst(i,k){if(!CB){toast('Najpierw skopiuj kolor (⧉)');return}const c=$('#ec_'+i+'_'+k),h=$('#eh_'+i+'_'+k);if(c)c.value=CB;if(h)h.value=CB;elCol(i,k,CB)}
function elCol(i,k,v){CU.el[i][k]=v;EP[i+'|'+k]=v;const pg0=SCRS.p||1;if($('#cuc'))try{cuDraw()}catch(e){};clearTimeout(ect);ect=setTimeout(async()=>{const b=EP;EP={};try{const d=await(await fetch('/api/scr')).json();for(const q in b){const [ii,kk]=q.split('|');if(d.el&&d.el[+ii])d.el[+ii][kk]=b[q]}d.cp=pg0;const r=await fetch('/api/scr?q=1',{method:'POST',body:JSON.stringify(d)});toast(r.ok?'Kolor zapisany':'Błąd zapisu koloru');setTimeout(()=>{if(typeof lvGet=='function')lvGet()},500)}catch(e){toast('Brak połączenia z radiem')}},700)}
function palM(p,n){p=p||{};if(Object.values(p).some(v=>typeof v=='string')){const m={};for(let i=1;i<=n;i++)m[i]=Object.assign({},p);return m}return p}
function palN(){CU.pal=palM(CU.pal,CU.pages||2)}
function palCh(k,v){const pg0=SCRS.p||1;palN();(CU.pal[pg0]=CU.pal[pg0]||{})[k]=v;if($('#cuc'))try{cuDraw()}catch(e){};clearTimeout(ptm);ptm=setTimeout(async()=>{try{const r0=await fetch('/api/scr');const d=await r0.json();d.pal=palM(d.pal,CU.pages||2);d.pal[pg0]=Object.assign({},d.pal[pg0],CU.pal[pg0]);d.cp=pg0;const r=await fetch('/api/scr?q=1',{method:'POST',body:JSON.stringify(d)});toast(r.ok?'Kolory ekranu zapisane':'Błąd zapisu kolorów');setTimeout(()=>{if(typeof lvGet=='function')lvGet()},500)}catch(e){toast('Brak połączenia z radiem')}},700)}
async function palReset(){if(!confirm('Przywrócić kolory tej strony własnego ekranu do kolorów motywu radia?'))return;const pg0=SCRS.p||1;palN();delete CU.pal[pg0];try{const r0=await fetch('/api/scr');const d=await r0.json();d.pal=palM(d.pal,CU.pages||2);delete d.pal[pg0];await fetch('/api/scr?q=1',{method:'POST',body:JSON.stringify(d)})}catch(e){}loadCols();if($('#cuc'))cuDraw();setTimeout(()=>{if(typeof lvGet=='function')lvGet()},500)}
function colCh(k,v){if(COLP)palCh(k,v);else colCh0(k,v)}
const FR=['fclock','fwx','fnow','fbl','fpill','fbr'];function allFr(v){FR.forEach(k=>{const e=$('#c_'+k);if(e)e.value=v;colCh(k,v)})}
let PF={};
function pfFill(){$('#pfsel').innerHTML=Object.keys(PF).map(n=>`<option>${esc(n)}</option>`).join('')||'<option value="">(brak profili)</option>'}
async function loadPf(){try{PF=await(await fetch('/api/profiles')).json()}catch(e){PF={}}pfFill()}
async function pfSave(){const n=$('#pfn').value.trim();if(!n){toast('Wpisz nazwę profilu');return}if(!PF[n]&&Object.keys(PF).length>=6){toast('Maksymalnie 6 profili');return}
const o={};CL.forEach(c=>{const e=$('#c_'+c.k);if(e)o[c.k]=e.value.slice(1)});PF[n]=o;const r=await fetch('/api/profiles',{method:'POST',body:JSON.stringify(PF)});toast(r.ok?'Zapisano profil: '+n:'Błąd zapisu profilu');pfFill();$('#pfsel').value=n;$('#pfn').value=''}
async function pfLoad(){const n=$('#pfsel').value;if(!PF[n])return;await fetch('/api/colors',{method:'POST',body:JSON.stringify(PF[n])});await loadCols();toast('Wczytano profil: '+n)}
async function pfDel(){const n=$('#pfsel').value;if(!PF[n]||!confirm('Usunąć profil '+n+'?'))return;delete PF[n];await fetch('/api/profiles',{method:'POST',body:JSON.stringify(PF)});pfFill();toast('Usunięto profil')}
async function bkSave(){try{const g=async u=>await(await fetch(u)).json();const ca=await g('/api/colors');const colors={};ca.forEach(c=>colors[c.k]=c.v);
const B={app:'DarkNeon V2 by Haczek',v:2,colors,layout:await g('/api/layout'),profiles:await g('/api/profiles'),layprofiles:await g('/api/layprofiles'),webui:await g('/api/webui'),scr:await g('/api/scr'),settings:{bright:SET.bright,stList:SET.stList!==false,panTr:SET.panTr||0,pillMode:SET.pillMode||0,pillShape:SET.pillShape||0,blMode:SET.blMode||0,brMode:SET.brMode||0,blTxt:SET.blTxt||"",brTxt:SET.brTxt||"",blFb:SET.blFb||0,brFb:SET.brFb||0,blFt:SET.blFt||"",brFt:SET.brFt||"",blX:SET.blX||"",brX:SET.brX||"",pn:(Array.isArray(SET.pn)&&SET.pn.length>=18)?SET.pn:undefined}};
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
const TILES=[['📻','Radio',()=>'Odtwarzacz · lista · szukaj',-1,''],['⭐','Moje stacje',()=>ST.length+' stacji',1,''],['🌤️','Pogoda',()=>(SET.city||'—')+(NOW.temp!==undefined?' · '+NOW.temp+'°C':''),3,'w'],['🎨','Wygląd i układ',()=>'Ekran · kolory · zdjęcia',3,'a'],['📶','Wi-Fi',()=>'Sieć radia',3,'n'],['⚙️','System',()=>'Kopia · restart',4,''],['🛠','Kreator',()=>'Własny ekran · strony · napisy',3,'k']];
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
async function lmFile(f){f=await heicFix(f);if(!f)return;try{LM.img=await createImageBitmap(f);lmDraw()}catch(e){toast('Nie można odczytać obrazu')}}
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
const SUBN={zs:['📁','Moje zestawy'],ly:['🧩','Elementy i położenie'],cu:['🛠','Własny ekran'],br:['💡','Jasność i lista'],col:['🎚','Kolory radia'],th:['🌃','Motyw strony'],lc:['📋','Wygląd listy'],rt:['🎛','Gotowe motywy'],ac:['🔁','Pogoda i restart'],bk:['💾','Zapis i kopia'],up:['⬆','Aktualizacja'],st:['📊','Status'],lg:['📜','Komunikaty'],lv:['📺','Podgląd na żywo']};
let CURG='';
function subBar(i,g){CURG=g;document.body.classList.remove('subside');let b=$('#subt');if(!b){b=document.createElement('div');b.id='subt';b.className='tiles';b.style.margin='6px 0 12px'}
 const sec=i<0?null:$('#s'+i);if(!sec){b.remove();return}
 const cs=[...sec.querySelectorAll(':scope>[data-sub]')].filter(e=>i!=3||e.dataset.g==g).filter(e=>e.dataset.sub!='rt'&&e.dataset.sub!='zs').sort((a,b)=>(a.dataset.sub=='cu')-(b.dataset.sub=='cu'));
 if(cs.length<2){b.remove();cs.forEach(e=>e.classList.remove('hide'));return}
 sec.insertBefore(b,sec.firstChild);window.SUBSEC=sec;
 b.innerHTML=cs.filter((e,ix)=>cs.findIndex(x=>x.dataset.sub==e.dataset.sub)==ix).map(e=>{const n=SUBN[e.dataset.sub]||['•',e.dataset.sub];return `<button class=tile style="min-height:0;padding:10px" data-s=${e.dataset.sub} onclick="subPick('${e.dataset.sub}')"><i>${n[0]}</i><b>${n[1].toUpperCase()}</b></button>`}).join('')+'<button class="tile back" onclick="tab(-1,\'\')"><i>←</i><b>MENU GŁÓWNE</b></button>';
 if(innerWidth>900){document.body.insertBefore(b,$('main'));document.body.classList.add('subside')}
 subPick(cs[0].dataset.sub)}
function subPick(k){const b=$('#subt');if(!b)return;(window.SUBSEC||b.parentNode).querySelectorAll(':scope>[data-sub]').forEach(e=>{if(T==3&&e.dataset.g!=CURG)return;e.classList.toggle('hide',e.dataset.sub!=k)});b.querySelectorAll('button').forEach(x=>x.classList.toggle('on',x.dataset.s==k))}
(()=>{const sp=subPick;subPick=function(k){sp(k);const s3=$('#s3');if(s3){s3.classList.toggle('ly',k=='ly'&&T==3);s3.classList.toggle('cu',k=='cu'&&T==3)}if(k=='ly'&&T==3){loadLo();if(typeof showScr=='function')showScr(0)}if(k=='cu'&&T==3)cuOpen()}})();
// ---- motywy strony ----
const THM=[['neon','🌃','Dark Neon','cyjan i pomarańcz'],['neond','🌗','Neon Dark','pomarańcz i cyjan']];
function themeSet(k){document.documentElement.dataset.th=k;try{localStorage.setItem('dnt',k)}catch(e){}thDraw()}
function thDraw(){const c=document.documentElement.dataset.th||'neon';if($('#thtiles'))$('#thtiles').innerHTML=THM.map(t=>`<button class="tile${t[0]==c?' on':''}" onclick="themeSet('${t[0]}')"><i>${t[1]}</i><b>${t[2].toUpperCase()}</b><small>${t[3]}</small></button>`).join('')}
// ---- kolory: kopiuj / wklej / kod ----
let CB='';
function cpy(id){CB=$('#'+id).value;try{navigator.clipboard.writeText(CB)}catch(e){}toast('Skopiowano '+CB)}
function hexOk(v){return /^#?[0-9a-f]{6}$/i.test(v)}
function hx(v){return(v[0]=='#'?v:'#'+v).toLowerCase()}
function hexIn(k,v){if(!hexOk(v))return;v=hx(v);$('#c_'+k).value=v;colCh(k,v)}
function pst(k){if(!CB){toast('Najpierw skopiuj kolor (⧉)');return}$('#c_'+k).value=CB;colCh(k,CB)}
function colCh0(k,v){pend[k]=v.slice(1);CLM[k]=v.slice(1);if($('#cuc'))try{cuDraw()}catch(e){};const h=$('#h_'+k);if(h)h.value=v;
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
try{LCS=JSON.parse(localStorage.getItem('dnl')||'{}');{let t=localStorage.getItem('dnt')||'neon';if(t!='neon'&&t!='neond')t='neon';document.documentElement.dataset.th=t}}catch(e){}
lcApply();lcDraw();thDraw();rthDraw();try{localStorage.removeItem('dnu')}catch(e){}
// ---- ustawienia strony zapisywane w radiu (te same na telefonie i komputerze) ----
async function fetchImg(u){for(const t of [u,'https://images.weserv.nl/?output=png&url='+encodeURIComponent(u.replace(/^https?:\/\//,''))]){try{const r=await fetch(t,{signal:AbortSignal.timeout(4000)});if(!r.ok)continue;return await createImageBitmap(await r.blob())}catch(e){}}return null}
function ppUp(){const m=!!NOW.muted;$('#pp').textContent=NOW.paused?'▶ Graj':'⏸ Pauza';$('#mb').textContent=m?'🔇 Wyciszone':'🔊 Wycisz';$('#pn').textContent=NOW.station||'—';$('#pt').textContent=(NOW.artist&&NOW.title&&NOW.artist!=NOW.station)?NOW.artist+' – '+NOW.title:(NOW.title||'');$('#vv').textContent=NOW.vol+'%'}
function ppToggle(){ctl({pause:!NOW.paused})}
async function wLoad(){try{const r=await fetch('/api/webui');if(!r.ok)return;const d=await r.json();if(!d||!Object.keys(d).length)return;LCS=d.lcs||{};let th=d.th||'neon';if(th!='neon'&&th!='neond')th='neon';document.documentElement.dataset.th=th;try{localStorage.removeItem('dnu')}catch(e){}lcApply();lcDraw();thDraw()}catch(e){}}
let wtm;function wSave(){clearTimeout(wtm);wtm=setTimeout(()=>fetch('/api/webui',{method:'POST',body:JSON.stringify({th:document.documentElement.dataset.th||'neon',lcs:LCS,unify:localStorage.getItem('dnu')=='1'})}).catch(()=>{}),500)}
function themeSet(k){document.documentElement.dataset.th=k;thDraw();wSave()}
function lcSet(k,v,fromHex){LCS[k]=v;lcApply();if(fromHex)$('#l_'+k).value=v;else $('#lh_'+k).value=v;wSave()}
function lcReset(){LCS={};lcApply();lcDraw();wSave()}
wLoad();
// ======== v5: stale kafelki, 3 kolumny, naglowek, Wi-Fi, logo z przesuwaniem ========
let ACT='-1';
function tiles(){const el=$('#tiles');el.innerHTML=TILES.map((t,k)=>`<button class="tile${ACT==t[3]+'|'+t[4]?' on':''}" onclick="tab(${t[3]},'${t[4]}')"><i>${t[0]}</i><div><b>${t[1].toUpperCase()}</b><small>${esc(t[2]())}</small></div></button>`).join('')}
function tab(i,g){g=g||'';const KK=g=='k';if(KK)g='a';T=i;ACT=i+'|'+(KK?'k':g);['sh','s0','s1','s2','s3','s4','s5','s6'].forEach(id=>$('#'+id).classList.add('hide'));
 $('#'+(i<0?'sh':'s'+i)).classList.remove('hide');
 if(i==3){document.querySelectorAll('#s3>[data-g]').forEach(e=>e.classList.toggle('hide',e.dataset.g!=g&&e.dataset.g!='all'))}
 if(i==4)status();if(i==3&&g=='n')scan(0);if(i==3&&g=='w')mapInit();if(i==5)loadLo();if(i==6)cuOpen();subBar(i,g);if(KK)subPick('cu');tiles();const m=$('main');if(m)m.scrollTop=0}
// naglowek
function hclk(){const d=new Date();$('#hclk').textContent=d.toLocaleTimeString('pl-PL',{hour:'2-digit',minute:'2-digit'});$('#hdt').textContent=d.toLocaleDateString('pl-PL',{weekday:'long',day:'numeric',month:'long'});$('#hip').textContent='IP: '+location.hostname}
setInterval(hclk,1000);hclk();
function ppUp(){const m=!!NOW.muted;$('#pp').textContent=NOW.paused?'▶ Graj':'⏸ Pauza';$('#mb').textContent=m?'🔇 Wyciszone':'🔊 Wycisz';$('#pn').textContent=NOW.station||'—';$('#pt').textContent=(NOW.artist&&NOW.title&&NOW.artist!=NOW.station)?NOW.artist+' – '+NOW.title:(NOW.title||'');$('#vv').textContent=NOW.vol+'%';
 $('#hwx').textContent=NOW.temp!==undefined?((NOW.city||'')+' · '+NOW.temp+'°C'):''}
function lcDraw(){}
// Wi-Fi
function sigSvg(r){const l=r>=-55?4:r>=-65?3:r>=-75?2:r>=-85?1:0;let h='<svg width=22 height=18 viewBox="0 0 22 18">';for(let k=0;k<4;k++)h+=`<rect x=${k*6} y=${14-k*4} width=4 height=${4+k*4} rx=1 fill="${k<l?(l>2?'#19e6a0':l>1?'#ffcc33':'#ff6b3d'):'rgba(150,170,210,.3)'}"/>`;return h+'</svg>'}
let WFS=[];
async function wfLoad(){const b=$('#wfs');if(!b)return;try{const r=await(await fetch('/api/wifi/saved')).json();WFS=r.nets||[];b.innerHTML='<b style="font-size:13px">Zapisane sieci ('+WFS.length+' / '+r.max+')</b> <small style="color:var(--m)">– po utracie sieci radio wraca do ostatniej, potem szuka kolejnych z listy</small>'+(WFS.length?WFS.map((s,i)=>`<div class=f style="align-items:center;gap:8px;padding:6px 10px;margin-top:6px;border:1px solid ${s==r.cur?'var(--o)':'var(--l)'};border-radius:10px"><b style="width:22px;color:var(--m)">${i+1}.</b><span style="flex:1;min-width:0;overflow:hidden;text-overflow:ellipsis">${esc(s)}</span>${s==r.cur?'<small style="color:#4be08a">● połączone</small>':`<button class=sm onclick="wfUse(${i})">Połącz</button><button class=sm onclick="wfDel(${i})" title="Usuń z zapisanych">🗑</button>`}</div>`).join(''):'<div style="color:var(--m);margin-top:6px">Brak zapisanych sieci</div>')}catch(e){b.textContent='Nie udało się wczytać zapisanych sieci'}}
async function wfPost(k,o){try{const r=await fetch('/api/wifi/'+k,{method:'POST',body:JSON.stringify(o)});if(!r.ok){toast(await r.text());return false}return true}catch(e){toast('Brak połączenia z radiem');return false}}
async function wfDo(k){const s=$('#ssid').value.trim(),p=$('#pass').value;if(!s){toast('Wpisz nazwę sieci albo kliknij ją na liście');return}if(k=='use'&&!confirm('Połączyć teraz z „'+s+'”? Radio się zrestartuje. Jeśli się nie uda, wróci do pozostałych zapisanych sieci.'))return;if(await wfPost(k,{s,p})){$('#ssid').value=$('#pass').value='';toast(k=='use'?'Radio się restartuje i łączy z „'+s+'”':'Zapisano sieć „'+s+'”');if(k=='add')wfLoad()}}
async function wfUse(i){if(confirm('Połączyć teraz z „'+WFS[i]+'”? Radio się zrestartuje.')&&await wfPost('use',{s:WFS[i]}))toast('Radio się restartuje i łączy z „'+WFS[i]+'”')}
async function wfDel(i){if(confirm('Usunąć „'+WFS[i]+'” z zapisanych sieci?')&&await wfPost('del',{s:WFS[i]}))wfLoad()}
async function scan(f){wfLoad();const b=$('#nets');b.className='nets';b.textContent='Szukam sieci…';try{const r=await(await fetch('/api/wifi/scan'+(f?'?fresh=1':''))).json();if(r.scanning){setTimeout(()=>scan(0),1500);return}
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
const CFS={},CFN={P:['Poppins','Poppins,Inter'],A:['Anton','Anton,Impact,Inter'],M:['Anonymous Pro (maszynowa)','"Anonymous Pro","Courier New",monospace']};['P','A','M'].forEach(f=>[16,22,34].forEach(s=>CFS[f+s]={s,b:true,lh:Math.round(s*1.27),asc:s,ff:CFN[f][1],fam:CFN[f][0]}));[10,11,12,14,16,18,22,34].forEach(s=>{const lh={10:13,11:14,12:15,14:18,16:20,18:22,22:28,34:42}[s];['R','B'].forEach(w=>CFS[s+w]={s,b:w=='B',lh,asc:s==34?33:s})});
const CD={time:['Godzina','21:37'],times:['Godzina z sekundami','21:37:05'],date:['Data pełna','Środa, 23 grudnia 2026'],dates:['Data krótka','23.12.2026'],day:['Dzień tygodnia','Środa'],station:['Nazwa stacji','RMF FM'],artist:['Wykonawca','Artysta'],title:['Tytuł utworu','Piosenka'],nowplaying:['Wykonawca – tytuł','Artysta - Piosenka'],temp:['Temperatura','8°C'],city:['Miasto','Reddich'],minmax:['Min / maks','5° / 10°'],hum:['Wilgotność','80%'],wind:['Wiatr','12 km/h'],vol:['Głośność','60%'],dbm:['Siła Wi-Fi','-58 dBm'],codec:['Format i bitrate','MP3 128 kb/s'],buf:['Bufor %','87%'],ptime:['Czas odtwarzania','01:33'],rem:['Przypomnienie (z listy)','Jutro: urodziny'],fav:['Licznik ulubionych','2/21'],tmin:['Temperatura min','5°'],tmax:['Temperatura maks','10°'],stn:['Numer stacji (która gra)','7'],stc:['Liczba stacji','120'],stnc:['Numer / liczba stacji','7/120'],colname:['Nazwa kolekcji','Ulubione'],colnum:['Numer kolekcji','2'],colcnt:['Liczba kolekcji','5'],sunrise:['Wschód słońca','07:46'],sunset:['Zachód słońca','15:52'],daylen:['Długość dnia','8 h 6 min'],moon:['Księżyc: faza i %','Garb ubywa - 62%'],moonpct:['Księżyc: oświetlenie %','62%'],moonname:['Księżyc: nazwa fazy','Garb ubywa'],uv:['Indeks UV (dziś)','UV 1'],press:['Ciśnienie','1014 hPa'],rain:['Opady (dziś, mm)','1.2 mm'],rainp:['Szansa opadów (dziś)','40%'],aqi:['Jakość powietrza (AQI)','AQI 32'],aqitxt:['Jakość powietrza (opis)','dobra'],pm25:['Pył PM2.5','9 ug/m3'],gbppln:['Kurs funta (zł)','5.02 zł'],eurpln:['Kurs euro (zł)','4.22 zł'],usdpln:['Kurs dolara (zł)','3.61 zł'],gbpeur:['Funt w euro','1.19 EUR'],wclock:['Zegar światowy (miasto)','16:37'],daynum:['Data – numer dnia','23'],month:['Data – miesiąc','grudnia'],year:['Data – rok','2026'],wxall:['Pogoda – cały opis (przewijany)','Pogodnie · 5°C (min 2° / maks 8°) · wiatr 12 km/h · wilgotność 80% · zachmurzenie 40% · ciśnienie 1012 hPa']};
const CDG=[['Czas',['time','times','date','dates','day','daynum','month','year','ptime']],['Radio',['station','artist','title','nowplaying','vol','dbm','codec','buf','fav','stn','stc','stnc','colname','colnum','colcnt']],['Pogoda',['wxall','temp','city','minmax','tmin','tmax','hum','wind','press','uv','rain','rainp']],['Słońce i księżyc',['sunrise','sunset','daylen','moon','moonpct','moonname']],['Powietrze',['aqi','aqitxt','pm25']],['Waluty (z internetu, kursy dzienne)',['gbppln','eurpln','usdpln','gbpeur']],['Zegary i przypomnienia',['wclock','rem']]];
const WCT={lon:['Londyn','Europe/London'],war:['Warszawa','Europe/Warsaw'],nyc:['Nowy Jork','America/New_York'],chi:['Chicago','America/Chicago'],lax:['Los Angeles','America/Los_Angeles'],tok:['Tokio','Asia/Tokyo'],syd:['Sydney','Australia/Sydney'],dxb:['Dubaj','Asia/Dubai'],pek:['Pekin','Asia/Shanghai'],mos:['Moskwa','Europe/Moscow'],del:['Delhi','Asia/Kolkata'],sao:['São Paulo','America/Sao_Paulo'],utc:['UTC','UTC']};
function cuSmpX(e){if(e.d=='wclock'){const z=(WCT[e.s]||WCT.lon)[1];try{return new Date().toLocaleTimeString('pl-PL',{timeZone:z,hour:'2-digit',minute:'2-digit',hour12:false})}catch(x){return '--:--'}}return null}
const CDL={time:'88:88',times:'88:88:88',date:'Poniedziałek, 28 października 2026',dates:'28.10.2026',day:'Poniedziałek',station:'Radio Zachód Szczecin – Muzyka Dla Każdego',artist:'Wolfgang Amadeus Mozart & Orchestra',title:'Bohemian Rhapsody (Remastered 2011) – Extended',nowplaying:'Wolfgang Amadeus Mozart & Orchestra - Bohemian Rhapsody (Remastered 2011)',temp:'-38°C',city:'Szczebrzeszyn Górny',minmax:'-38° / -38°',hum:'100%',wind:'188 km/h',vol:'100%',dbm:'-100 dBm',codec:'AAC+ 320 kb/s',buf:'100%',ptime:'99:59:59',rem:'Dzisiaj: urodziny Krzysztofa / Jutro: wizyta u lekarza',fav:'99/99',tmin:'-38°',tmax:'-38°',stn:'999',stc:'999',stnc:'999/999',colname:'Najlepsze stacje rockowe świata',colnum:'99',colcnt:'99',sunrise:'88:88',sunset:'88:88',daylen:'88 h 88 min',moon:'Ostatnia kwadra - 100%',moonpct:'100%',moonname:'Ostatnia kwadra',uv:'UV 88',press:'1088 hPa',rain:'88.8 mm',rainp:'100%',aqi:'AQI 188',aqitxt:'skrajnie zła',pm25:'888 ug/m3',gbppln:'8.88 zł',eurpln:'8.88 zł',usdpln:'8.88 zł',gbpeur:'8.88 EUR',wclock:'88:88',daynum:'88',month:'października',year:'2026',wxall:'Pogodnie · 88°C (min 88° / maks 88°) · wiatr 88 km/h · wilgotność 88% · zachmurzenie 88% · ciśnienie 8888 hPa'};
let CTEST=false;function cuSmp(e){const t=cuSmp0(e);return e.pre&&!e._fv&&e.d!='rem'&&t?e.pre+' '+t:t}
function cuSmp0(e){if(e._fv)return fbSmp(e,e._fv);const d=CD[e.d]||['',''];if(!CTEST){const x=cuSmpX(e);if(x!==null)return x}return CTEST&&CDL[e.d]?CDL[e.d]:d[1]}
const CICO={wifi:'Wi-Fi',speaker:'Głośnik',pin:'Pinezka',note:'Nuta',drop:'Kropla',wind:'Wiatr',radio:'Radio',sliders:'Suwaki',gear:'Koło zębate',antenna:'Antena',star:'Gwiazdka'},CICG={wifi:'📶',speaker:'🔊',pin:'📍',note:'♪',drop:'💧',wind:'≋',radio:'📻',sliders:'☰',gear:'⚙',antenna:'📡',star:'★'},CBR={vol:'Głośność',buf:'Bufor',wifi:'Siła Wi-Fi'};
const ICC=[["sun", "Słońce", "☀️"], ["partly", "Słońce i chmura", "🌤️"], ["cloudsun", "Chmury i słońce", "⛅"], ["cloud", "Chmura", "☁️"], ["rain", "Deszcz", "🌧️"], ["storm", "Burza", "⛈️"], ["snow", "Śnieg", "❄️"], ["moon", "Księżyc", "🌙"], ["thermo", "Termometr", "🌡️"], ["drop", "Kropla", "💧"], ["wind", "Wiatr", "💨"], ["star", "Gwiazdka", "⭐"], ["heart", "Serce", "❤️"], ["note", "Nuta", "🎵"], ["notes", "Nuty", "🎶"], ["headph", "Słuchawki", "🎧"], ["radio", "Radio", "📻"], ["speaker", "Głośnik głośno", "🔊"], ["bell", "Dzwonek", "🔔"], ["clock", "Budzik", "⏰"], ["cake", "Tort", "🎂"], ["home", "Dom", "🏠"], ["pin", "Pinezka", "📍"], ["signal", "Zasięg", "📶"], ["antenna", "Antena", "📡"], ["mic", "Mikrofon", "🎤"], ["guitar", "Gitara", "🎸"], ["piano", "Pianino", "🎹"], ["drum", "Bęben", "🥁"], ["bolt", "Błyskawica", "⚡"], ["mic2", "Mikrofon studyjny", "🎙️"], ["knobs", "Pokrętła", "🎛️"], ["sliders", "Suwaki equalizera", "🎚️"], ["cd", "Płyta CD", "💿"], ["dvd", "Płyta", "📀"], ["score", "Zapis nutowy", "🎼"], ["trumpet", "Trąbka", "🎺"], ["violin", "Skrzypce", "🎻"], ["volmid", "Głośnik średnio", "🔉"], ["vollow", "Głośnik cicho", "🔈"], ["mute", "Wyciszone", "🔇"], ["play", "Odtwarzaj", "▶️"], ["pause", "Pauza", "⏸️"], ["next", "Następny", "⏭️"], ["prev", "Poprzedni", "⏮️"], ["shuffle", "Losowo", "🔀"], ["repeat", "Powtarzaj", "🔁"], ["megaph", "Megafon", "📢"], ["sax", "Saksofon", "🎷"], ["vinyl_orange", "Płyta 3D pomarańczowa", "", "data:image/png;base64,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"], ["vinyl_neon", "Płyta 3D niebieska", "", "data:image/png;base64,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"], ["vinyl_red", "Płyta 3D czerwona", "", "data:image/png;base64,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"], ["vinyl_top", "Płyta winylowa z góry", "", "data:image/png;base64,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"], ["vinyl_gold", "Złota płyta", "", "data:image/png;base64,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"], ["vinyl_sleeve", "Płyta z okładką", "", "data:image/png;base64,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"], ["headphones3d", "Słuchawki 3D", "", "data:image/png;base64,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"], ["mic3d", "Mikrofon 3D", "", "data:image/png;base64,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"], ["boombox3d", "Radiomagnetofon 3D", "", "data:image/png;base64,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"], ["cassette3d", "Kaseta 3D", "", "data:image/png;base64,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"], ["turntable3d", "Gramofon 3D", "", "data:image/png;base64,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"], ["guitar3d", "Gitara 3D", "", "data:image/png;base64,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"], ["speaker3d", "Głośnik 3D", "", "data:image/png;base64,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"], ["note3d", "Nuta 3D", "", "data:image/png;base64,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"], ["radio3d", "Radio retro 3D", "", "data:image/png;base64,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"]],ICM=[["m_play", "Odtwarzaj", "▶", "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAACgAAAAoCAYAAACM/rhtAAACV0lEQVR4Xs2YMWgUURRFz4oRY2eaIBhDyoSQ2KQSEYuk1sJCUIRYWqdISCfYpRBSRrAQ7NROmxQaixSxUNRWIYKYIoiEIBqy4S7vLaO7m5k/82dmDwzbzP65e9/c99/fRrPZpJ850c/iRIhA3RtyfxRCHngIretUlCdnJItAv2cUuAj8AU7aVTohAmeATWANOLDrdNkKswh0fll57wLbwCzw25wsrewhAlVW70nngVfAc1OvssvNkPUyUWRBffcasAPMm5vRQ1REoHMWeAS8BYYtRCq5HC9MDIHOJeALsGwiFaTCIYopUAwC94FPwFSMEMUW6EwAW8CqtaPcISpLoBgA7llLmssbojIFOmpJL4FnFpwgN6sQ6EPJdeAHcCfEzaoEOkPAY+BN1pZUtUDnsrWkxURL6rpd1iXQW9ID4LO1JL2bHXrqFOiMA++Ap/0qUGhbvGDT0j+Tez84uAuthGur3LepXUNHO/51IRFPgHPAi15Hiboc/Aqt3eW2bYVKsELSQdUC/wIPgTFg3aYdOdlVnL+cVfEeuAV8tHJKmI4Mx1KFg3vAkp0IJU4zohzTvJhKlKm3Bzq/bFhClVQXlupakrIclCCV8wrw00oqYe32kZXYDkqAxqqbiXOzytkzBGnEdPAbcBW4YQ/Vj8/lWuwS62VfAUZsjFJP838eClO0xB+s2epTax3b0/IQUuJkW9CeuQBMQ0ucuxYcgjRCHDxji722EHxPCMsdgjQaGf4ClstyZtKarTZ40XP/jEkWgf9TWjm7EVJiHyRLK2c38jhYKSEproUj5Ax/OcQginEAAAAASUVORK5CYII="], ["m_pause", "Pauza", "‖", "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAACgAAAAoCAYAAACM/rhtAAABcElEQVR4Xu2YPUoEQRCF3yyLGLgYGBqbeReP4CU8wqYexbsYmRiaKPgXuKjgWvKWLmnG/qmmFnbA/mCYYbuqeP26d4auQUQwZWZTFke6QC9zYwE6PY79DivA+1emDnOYq7HEkvfLsKU/iYqISf3WTG0P6vgpgFsALwCeousRwDK4EjvMZzp1DuABwHOUw+c7AGdBbXkV6WDh2g9j15JnLSInIW4W3ecisirk3Yts4hmneX+01BxUFpW1ORqN6z4rubNXqdn0mllXiuXe9qWvgOkLYXVwsMy2EVNNq8Cd0QV66Q566Q566Q566Q566Q566Q566Q566Q56+TcOmg5AI7Z6quM5NwfFvY0Gte1REm5avVqQNoUuALwC+ExcVwBuQnNJJ8K6zL0E8JHIeY9aJiRrQGvz6DjqZFEEBbPXUuIAwOEojz0eCq9iFahOp2bK9kap/ZYaYz11uYhVIMlth9L+9ORtaBG4E3KuTIbJC/wB+xbZv5yrU5IAAAAASUVORK5CYII="], ["m_next", "Następny", "»", "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAACgAAAAoCAYAAACM/rhtAAACm0lEQVR4Xu2YT6hNURTGf/d5nkeiGGDAzJiSYmykhGIkhTI2VDJXSsnMhAyMjJSSgQwMmPKMFAOR8idS4vX8Wfpu69R+9519nP3nPnfgq9Ptnn332t/99rfXXnsPzIxJxtQkkxP+EyzFdEcAtf32pxY0Y+GYiq93P2PjDHoskhlgoRbDVMQ8KFI3gN1OTt9L/Nr03QW8AD4DH4FPwGtgnxNfOoYUHHlm/PtXM1sws3NBe9PW1q/r3azHuG/tmPP2JfG7VPkOrAQuAE+A7RXUVLw2xN53ElwRRNoBPAPOOkmZW9OeitiuoHit6FJwNNgq4CLwCNjqRGcLvdlgkEMwhr3Ac+AMMO8/ylGzF3JX5mrgCvAY2OBqrqmk5iLkEmywB3gJnAK+ebKtqmYpQWEdcA24C6yt7M0qBAWZfD/wBjgWeLNrK+2FGgqGWA/cBO74nqs9tmgXqk2wUfMA8BY46lOucbLGyurUExuBW8DtoFpJHi+5QyLkzUPAe/9s8mZvjJtgA+XILa5kEpaD4FMvNK56GkrCOAlqOs8DO73mU8r5lcRupPyuiTngIPDK04zIaaeJFgUx1FbwB3AZhuWZyKna0XEhWk79DcWZPoBK+SMwVE/JWUk6edWOooaC8tUlXwgiV6xaiFIFdeA5DjysqVqIXAXlqevAtoBckddiyFGwTbWxnZtTFFw21fp6MEwN74CTwD2vSvTHclSLneqid4BdCurcoY6q7zY7Oa1QEVcKyUHMUnGrtdwsTJkNnwdmdsLbp82ybxU0hvrr87CZfTGz+eDRDcbpYJxFnGKXR/pHjUq1L48UexMMdx3dKHzoskvX7ZaIlUxnGxpLhf5uqu1W2/S5fquNNt9H9+qcPFiKpMIhJQ/+E0w8wT8cQ3xuHTOeUwAAAABJRU5ErkJggg=="], ["m_prev", "Poprzedni", "«", "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAACgAAAAoCAYAAACM/rhtAAACl0lEQVR4Xu2YO4sVMRiGn7Ouy1oJooiXRkVsFBsLQWHx0nsBsRSsbcRaUNBeBAsLFQsLEVltBbURf4CdIlppIV4QdVld9ZP3kMA4m5mTSTLrKXwhxcmcJM+8k3xJvoGZMc6aGGc46T9griZbOpC7oee/gZ+5A1fkx/kR6nPwjxfJFITBvEJz0NdtBZ4Dn4D3wEfgDXDMNW5zf5Q0hodbDVwDNrlGfzPJwVqZcr9vW1gv3fPpQNtQf/W6STObcG1PmNkXM1sws3Wuzj8btmtzYcUIGzQXu2oamAdWAXeAfcDA1QX7awszKQBNkhEqgjsOvAL2OzhJkEG1OdjYqKO8a5pzd4EjbUB19Rmoq64dAt4CR7vASTkrsU3eNWkWhoBJX6S0g1XXZlxYOpwKJ5UE1BzTDqNyHXgErG/1OUIlPrFeUkVb1QHgJrAhYuwo5Tqoueb35qvAg5JwOYvEb1Vfgd3ALWBzlCUdleKg2sg1wV0GnvQFl+rggnPtHrC2oyGdleKg3BPYys6jJSgFUAvjPrDGhZJelQL4y4UVxTuFlZPA574oUwAlf9KRmzeAjcDDPiBTAT2kjk/aQbSiDwKngG8lQXMAvbSDqB+5ecWFnKelIEsA1t18B+wBTgNzuaClAENuXgK2A89yIEsD1t18DewEzo+6XjapD8CQm+eAHSlu9glYd/OFc/MCDLfLKPUNWHdT58+zwC4YAns15gBTAJdFvfpi+XOj4qYWzjbgojuBL4cGyEB2QDd/1c+Y2Qcz+25m867MmdkZ99z/LyabEMou+AzGXjN7bGZbQpmFmOSRju+aM3pL5WmyY1tF1dufPv+irFkboL9rVBuF6nKVnX6rz9OSKZGRirnVLSlQXSmreEk19oB/AFGecCwKLlegAAAAAElFTkSuQmCC"], ["m_stop", "Stop", "■", "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAACgAAAAoCAYAAACM/rhtAAABcklEQVR4Xu2YPU7EMBCFv/BX01DTABWcAlFQcAQOQMdhOAhX4ABcgIoGwVIgCiQQIIIesitiz2QdQwp/ZTZ2nt94vHru+r5nzqzMWZxoAkuZvYNrI1aod7WgrxFjhohzfHrm8QjUhHrv3TPhCOK3s0K7EcfMIXAAfBQ0l9xfB26BS89icg7G/bkFXAF7QOeZ1IEO3wfgBLgOFRp0MuegxGvQDbDr+OgyPAPbwEsY/Gt/p7pYzyXuCNhZ5stONoGz0HiD1cwJFPsTljWFtk7yT8M6B6fu3CHUdEksgdbvU5BtvL8QUEQTWEpzsJTmYCnNwVKag6U0B0uxHCxNcB6ydy+WQAWc2uRykSlQ6as2Ck9isFqe0PQIP8muBm8h89ynRFolFsfAUwV1r8ApcJe7sbCCe7ym2ADOQzZW2ls2H6shVkMmvgAW1nWKJVBoE2t/1OjomL2TeARG5KJnS3jQYlUJc9FjBP4LUzlSjSawlNk7+A0+LEukw8pWXQAAAABJRU5ErkJggg=="], ["m_plus", "Plus", "+", "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAACgAAAAoCAYAAACM/rhtAAAByElEQVR4Xu2XXUrEMBSFT1VE8E0QdBduwr24Bx/chk9uzEdRUPEHUfxBrJwhFzKd3Nx0bqx56AfDFNKkpzfJOU3X9z1aZqNlcWQW6GXLO0CYBY7zE82IXPP/2/OMboJNwmVEoWvhWYNS/WMAVwAeATxEv1sAJ0Hc2jPlqeA2gC8ANwAOlfK8AzgA8BraR1fSU0FhJzN3HH/3v6ZYsJx+dNVialTwT5kFemm+gjl/ovhhQsTQZkrgGLw3Zdhm4uQEsjN9TkParF18b4wjJBMnZdQUzfxkQlwEH0uJ6IK/7QGLa41nwwf5rDMA52HGlrI7JbAkIWqjJk5uk+QSojZq4uQEWmurNsnEad5mWhKY1NKKQOrgRlnRkxIoa+EUwBuAT+NnQb/MjfERLIZ2tOKF1gcrLWdfOVewjS9wCSy8MAWFHQF4UpKEgjjGi/aWuSQRw75WOotfWvAocKcIJBKpycNVTiA7sLO2TnNtMZvGOEQ9+VmHmdzXMNtKvpbj+0ruX6KVXawyC/QyRQVdz3B1LkBNiFI8Aq3EySZEKVaSlDJMHDMhSqkhUA5WQ48TI1dNuIQaAiWuUow25iFWkpTiFqLh2SST0LzAX2CwjHiLPbkqAAAAAElFTkSuQmCC"], ["m_minus", "Minus", "−", "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAACgAAAAoCAYAAACM/rhtAAABBUlEQVR4Xu2WQQrCMBBFnyIiuBb0QJ7KhRfwAILg8VyLKIKIlQ+tWJrG6jSSxTwoBVvS75skk0FRFOTMMOdwwgNacYNW3KAVN2jFDVpxg1ZGkQFkV88fCXt2Nbbu91CWQUbHLQlR0Bohg/pN/2YJ7IEpkPLQqG+tgW1ZsZrJkMExcAMOwMI6hzpyBebAuXz/ZTK2iicdB+8D5VClGiWOBUxZ1hCNcH6i/pJgNXPpJMqhhdLIE9pmqrmwAjbl0k+J5voOOHbdZt7RljNr2+V7QMYuwKltrFgnqdpccHX1iELq+qnV/WuOtkqIHRZEansf+Zehn/GAVtygFTdoxQ1acYNWsjf4BMC0M98OZswdAAAAAElFTkSuQmCC"], ["m_wifi", "Wi-Fi", "≋", "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAACgAAAAoCAYAAACM/rhtAAAD00lEQVR4Xu2XT4iWVRTGf2MmZSJm0iCR4kKTcDdLhVpkRS2KEAIhXOomXOiyZeTGtaBgqbQy3EiEiQOzkIra1EJQQUjEVFT8b+aojzxv94x3Xu/7fe/7fSPMwgcuM99777n3ueec59x7RyQxmzFnNpMznhMcFs89OCxmvQfnDrFDby5vJTyCaa0zuhI0obC5nxZvC9u5dbIbaVmog5gnDywB1gNrgVXAKPAK4Mo/CfwDnAV+A34Czme284AHrTZogn3avKx/saRvJJ2Q9J/aY1LSGUm7JK3M5svnLvLoRW6uVDWPWSrpB0l323NqhDc2LmlNmntOts5TfJoIBjH372xB7GEac12q2m2p+tYL9uoBacqLRW+WctCJ7PxYARxJ+VXHQ+ASMA4cBk4CV4E7aeDLwKvAW8AHwPvAMuDFgqIuAx8DfyQRee0nqOVfeO7TBq/9K+mgpHWFvHWo7AW3PAKxhkO6W9KNglvtze1pzmm2OcHo2CjpUW0S//5Z0mhGbFGv3KltYGH2e4Gk/ZIeFIjuSOOmwp3XQRdVl5NTwA1gUfKzw7YF+D71LwRuAtehKjXvpnLzNvBasnG/55kAjgHn0nfb3gM2AXuBg6k8GS5hf6Y1zOV/NIR4uaRbki5L1f8e553H+PWSJpIY+uGepN+lKjJhHx511Fyy7kt6p1+IwzgvLa8no/np7xuSjhdSoA2cJiYT5SXmdDhXl8hVh0gh2f3NCR99kQ+f9PGYc+pOak76JthbJUGUhNWzUIcqTbQkHMM175CkDSkVXpKqZjF9KGmfpIsNTEMQHp87ZJrTmjwY323oNibpWraQ8+rrRCYfG6dPfcEva/Y+TT5Pcxc9FxHsR9D9MYHFYo9dyHLG4c/FU5/P3olc87i/pKqWFgVRSre2t5k4XRYDt1NJmA/cTcXgM2ADsBJ4Afgb+BH4NvXnY5cCF4qnRgkNIil9z8MWXnW5OdtDEFckbS4otGdYc05dCIa6Q9XbOpSbvdkJ0SiIkrO6vklc4X2Y2+54OnFy+KKaX2rjhPClwjbxBGiPDiEundsrknB84rgUxUXBoT/dVRAlLoMSzNW9JCnVNc+F2io9ktTti24+tvN6nQ1qu3QZ8bejBaGcqt9MBolW1xzMYVvfTMaA9wpJ5YfUFyknu74epzAsQeNNYKQh632jNgZeZ2DDTM2/Jk/W4eenn5sxdiAMQzA847fJV4U37h7gl3RiPLmAdkTbo64X4hj8CNgK1aP8APDdU7fjATATBI0gmcNE60W7M2aKYJAMtTqkQ5MzZpLgM8GwInnmmPUEHwP9G67sIPWL0AAAAABJRU5ErkJggg=="], ["m_speaker", "Głośnik", "◖", "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAACgAAAAoCAYAAACM/rhtAAADh0lEQVR4Xu2YPYwOURSGn12LzQbxl5AgCiGiJFREIUKCiAKVQkShQkeioBI/UYpCIdEoVBIidoMoWY1CQUNCiKjW3/5YR95xzpdrzOzsfjO7Ueyb3Mzdb+be+973nHvOudthZvzP6PyfyQnTBOuiaQU1X1ddUimanEzkfnlrDE0pOMuJbQbOOrtGNt8EQZEbBlYDvcCucRLUBio3UZdgkFsJPAW6gU/jsK+I/fQ2Jsk6BIPcGuAFMN+Jza4gGOSuANecpOYqRKXEJUjN+gyYl3w3VmoKcieBE0AHMOj9ePcXyhTU72VNZpTPrQL6c+SqEIIccHLCceBwqbmVi9toa81swIrR6/N15+btMrNOs+yp9jIZ/s3MVpjZLP+mxanIxDLXcg8beYXl2EuBO8DcKrkSaB6NFcKUm4APwBygB7gO7ICW+/xBskvtSn+fM7OhkjZoZqMlygXyCsa8j82s39fo8eehZK4RM1viv0vpjFuqUPQX+i50EPJNJ3QiJz/UugFsBTYAV4HvrtxN4E2i7Ol8DC1aLEzRBGL+BclkR4F1fnr1/nbybnd+0SKCOvpNQZuVinuBd4k6ZxKfvJXkb/n3Yo8SGbeJmKsdqHgIXEr6W3xtkX8O/PB3CmEK/C1MNkEhSD4ERn3l8PNwp6/+u/gsSvpTQjDQlm9PhYKRkTYCM5ztF/eziMOKg4LS5MBUmzgK2VPJwkqRMr1UXeuBWhgCXvl3mWtMtoJSSHlbsU+hJXzyYlIL7k+U/ezZJQrgQoJNko65VFgE7gFPvHaUSgeTd4/SAyIU5eJw5rKyaSJxUuppDeXY15Blon2eoXRyt+WUPe8ENS5DR8F/FpYB6wsuP+FLUuMyMDN15gR9wHZXSLVejNNBEFkRU7xTuvsILPGx8ksdpKg1SxV8D1kbC3JkVTRlJFNEHBShsJr62kiQk9WO+AbS4F7qg3GhKXpq9/fdVBOJbVJSYzXmrps3cMGvDWlZlqHoQMTxj0tN/imzaSEtohvcSIXagfTO/DYZI0soN/9l2hbaqKZjjKpf9feYZbVcoK+koo5xUR/eMbMH/m3M9Q+fOgQ1Nsr6nWY27AzvVhDUuCCpfqs4LRKrbsyTuWUa+aRqORUDKgSqEGVYKyCXod1rZwrFLPnkA+CYV81C1QGqep+hKA62i8J7bV00STBi3HjUGzeaJtg46h6SScc0wbr4DQbVp2+dzHxTAAAAAElFTkSuQmCC"], ["m_power", "Zasilanie", "⏻", "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAACgAAAAoCAYAAACM/rhtAAAD6UlEQVR4Xs1YO2hVQRA9iTHGDyIhBEFEQiwlREQsVCzEIFiIIIJoZWWvIIgiEtHS2sLCxk8KIdqIYiM2ImhAEE0TRPwlEi1iiFEzcp4zupm3d9/elyvkwJLc+3Znz87OzJ69LSKCxYzWCsm1ATV7bPy/ElRFkHZ+AphTVvy/EttVGKG3SOwsgGlt1/Tdgj3ZUkEM2rZOAVimHmRgbwLwUj1pni2NKjzIyb0dElxdmk0EVRAsQiXloRmCtqVl0dS4sgTbNfibiSmOYaONbJQhSMOzADZry/WI9WPS7FIb+SSZxRmtQ/scFZFZEXmvz+3B3xn5h18isk1/s7GjIrX3g25scv4y5M6LyFxA4nQwEYkWEeQcx4NxxE1HvpBHI4LmoTOOHDEtIqtEpFUkSbBNRMYdQeJ6jidTBGmYk+/VrQnBbb4gUtu+HILHRORbhOQJJcm5olxSBDkxB044w/ScxZcZTm2x9dkQscWw6NF5OF8dn6IstnIyCKArqAksvocBPAHQoQKhEay0vAGwU7PYwKPxstqJZ3aBa7kabp/33g3tv8KNS3nQPGPZfMrtCMNlvYZKnRdjBG1LBiJb26UJ4Q3lEORclnQfnG2SDn//yyu2xfbuiNu7pwA+J9RJaKsFwJKCvWe/YffbwaI4SZ0kW9yge0qOYjQENR/fjQcvqQtHI4sxUXvL2ehphmC3S477iXOYibAdwB0ADwAMqLeL8Nwly0oAnfpuntNSijf8jdn7tWA28yizdH/QhxN5UWHPMwB+BMKBIWFit257cvQcDSwt7PkHJGSlgqIipXhiQiPaPxWDXwJCJLgjIBIDJ6Bn2IrI2XwbtY4aOGZCb4PzxqYIvnYs9unzQi5CdjU9ANQWbfiki6rjEyNoKxhyBOlBO2GahcXlIWeAiRVH5CRhEWbrVsUS4mSuTIrYZZGm3d1OGVEj9mv/rJOExu1Yuh05TdbpRIUKpGDRdop8dDZHUrIrdRZzNTwjvzuDY6o+bCFRFRJ4xCQZ3z1ytiiA96QWnJJbtuJzER33TkT6Ak+RBPv7ZuQZLvSUx1Aj0ZqrqB9GjFOFXBWR3sSdZo2IXBSRqch43lFMcxbuQs6nD+o+1qnHepx5sCi/BWpi4pWWi14AW4HaGbs8kp5jAPqCmllc1DNudLZK9h2OeKIsnuldhvZS8VvjlkPQDFlM8oY2WZaVlqxLQfI0JFeGoC3ESPKZscWMZh0rArOU4vSKiHQGF6QscuyfE4Me9j3Q4obxxqOrH8Ba7TwJ4AWAuwBGAgP2dSIbzRA02LHnBayHqZxGCieKhRA0mHTyEooeDj8LN4UqCP5XpOTWosBvDwhA+hN6oVcAAAAASUVORK5CYII="], ["m_clock", "Zegar", "◷", "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAACgAAAAoCAYAAACM/rhtAAAEoklEQVR4Xs1Y34tWVRRdYzqJjkOkkCEWFiGBP5ACfbCHEAUJKaL+gHzprZeSGFB8MCQoUJjovQRBDYJUEBGfRJtGH4ZSIqxesppKadTy96xYX3t/7jmee8+9HyPMgsPcb+45e6/949yz9+kjiZmMWTOZnDB7mgjKUB+OSaA7ekZfjyEWGTfudkG75mlonki3Qi8E+wHcDcoGAawDsBLAUtP+B4BvAZwB8FdgpLUlg6ZCHmw4ZpGcbXPnktxJ8juSN1iN2yQvkhwm+aStjXKKuosTTGh/MOJjktdrSFXhJsn9ZMc4yfW/tRyaEHRyK0j+XEPsFsm/bYjMZMXcyyRfyRie5VIi6OTeqAjlryQ/IfkyyWUkH7exlOQ6krtJ/kjyXkJWv7c3IVlH0PPttYyCX0i+1TB3pWMLyQsZj+4okawiqETWeI7shCvicCCmPJKX3ZgXzJuSq/V6F3NtT2KsPPmqyXMZUzhVEfTQpjn3YRDmc1zwEMk7RuCzRKnmOFF5Pob8KslFZqSMKhJ0xSIT8ZUtnpcI8fljYfKVCq/4WuVmxJGqUOc8KGsHSP4TJFyq+TQ4wbNh/u81YXOScf5dkmssLaZ4MS0W/JR4F8A8+6Sr3Nlmz3VHVV84AuJzCp0k0rsVwD17+QiAITudxOE+knB5Pp0P3vitsNPcg+fCmvG6xA/5+E2SFr45u7xSD+qM1dn6TLDhUKvT/X/IgyoQ5I10CNIj3cNB9mMAVpkXu7wiQX9eC2BuWPilPUtoUyh0mv+vFQcKqw/BS7FTAO4Eo7bYc5dXrAf1Ty1cHVhI6E8NWcX8XAhgFOjklnJY7+YA+BrAO8GD4wAmACwyHc+XCApPBUI3TEATRK+LzIuZRTL+vIVWm1AejgSfSAnmSv64A936OrjnDpi3SlhQmhARQ+yK5HaHvCKBV2uEesJ/AOB7AB8BmJ+QlaHSdQHAp7ZBlD7aQANB9mV77qZLricZCwseBfA0gEs1BD3pJesLGyUocjJsCdDZvY6LKcEYYmc9kuyszWZxzpgIKfT+o+qvf4S9wVKeygmCvHwsJVj1oVYN59Cz5sWqulRHlt67rBNBz7VcwZBuEvfS0eCaZQA2WkhKXmwCyVC0FN6XwoLTpqP2qPOjRg2OSniHjj55Ja1kSp7KvXcZR4N8tQcbcsdjToC7f19SEu01Aap0eiEWDVRNGHsWncnZNMop8rZQlqrBcUigl/l690BxWUNcc71gXZ9U6YqUKncVKo0KVinyqmZjpkT3qtqrkqxgU6Z3cXO9TXZ65Yj36jZhndUu+P1EoKBic23iMe9BtC71xLMkj2VaUW8NKr8QpVzyhbsynZ2q4FELuwjE5kieW0LydZInM14TPm/y+SoRjIn7JsmJjDcFhe1Pu+bQVYdK/qorEXWJHtZsJxcj04RgrIAHyc7nQd1bW6iTGyE7TX3jD39TgnHj6Fn970Hb5VVXHILe6YQ4TnJT8EzjU6nt9ZtOHn3pb9oJoN8q01UJLwew2P5/BcAPAI5bkepXbqqOWt0TtiXoaHspKWIqJtq0DR30SjAi3ram1VG86OwJ00HwoSJX8s8o/AcqtMd2A9sqaQAAAABJRU5ErkJggg=="], ["m_pin", "Pinezka", "⌖", "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAACgAAAAoCAYAAACM/rhtAAADT0lEQVR4Xs2Yz4tPURjGPzNNQ4ok+T1psCQsWBEW1lJkZS8rW0p+FFn5C0zKrKysbVhgQawQKQshRsiPYSbNzNHz7bzTmds995xz71d56va9nXvPed/zvO/znvd+B5xz/M8Y6ujcIMyvMQPM+fVi48UY6MDgMPCnYlFjQt14dSwL2mkpjB0ZXAmcAZ4AX4AfwE/gG/AcuAJs9g4rWuX2xGDBNehc79Kcy865SZfGtHNuLLAxVGCvKMS2+yXAfWB7IfXvgP3Aa5+3ytkkSnLQBPXSh60NvgI7gPd+sokqitycUPJrx3c7OCesAO75XJTtpP3kCzDv3AlgT4I2FdUUKxuBq37DyTKXE2JtQkY/AGsiDv4CxoHbwCywG3obksrrMA2sBiaToU4oyhR7sEGsE865kcg6TxvmnfZzGlWdCrGF4HiECdXCvcBb6Klb7+uy+53A98jcw368McwpB+35toiRR8Ar79Bvn1cSk+5lWPc3I3NHkuHNUZHH0oiRx36NupqmMW3wTmTuomBulKjogwpiyow5HmJ5xMGsNirXwYmIkX1e4dYkhFjsnx2NzNW5rY0rFaKlKeWgTXwQMbIFOOnLhRySo7p0rxJywB9vdXjhB5t9yDy4R51zs5GSMeOcO1WzzhHn3FRDmTnk51gpq/Ulp1Bb3/fQF+AYVMjFtMSxC9gEDERe/giszWoaMhhUIdUutzrXY6sr5pxzx/yawyn7qRwUrFw8Ay5F+cvHLV8bJY5kl50TYoMSX2eo+rr1+f4sgAq4QqtfCTDVWGQxaLDFLrR0TrjhPwusAUmihEHBji81nOuSqy/EFLAqYC8LOTkYwt4/l7X6Qoz52tjYHFRRymD4RVeSi+oXVXbU8mflnqGUwXDx8wUsqpn95JuDpDBClDJosFzMYVGKVfesCpD1JVeXU6Uw5nMUfb1N7hnaMpiraLGnxtQ6l6LwCqU5WMf+2Qb6xZ6EkV33uqq4CvtefgNsqDwUezpxxJ5QzF5XBg0yfLGGRZ0a+hOpsSFNoUsOVhUdni6tTo06dMlBg60R5uK1LsoN0Q8Gw9PlM7DM/wPRWrkhis7FCOx0kaP6z2XUK9cE1An9YDCWOq1UW0U/cjCEhbsvzgn/isG+4S/mFeVtUjGCHgAAAABJRU5ErkJggg=="], ["m_eq", "Equalizer", "▂", "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAACgAAAAoCAYAAACM/rhtAAACvUlEQVR4Xu2YO4sVQRCFv7uuq4KBKLgmCiJmBkb+ASM1UFnBwMBQMRYMDMTISFMjEVGMRDMxMDQx2NBABPEBgigIvlhf23KGaunb0zPT8/IaeKC5d7pmqk/VVFdVz8Q5x7+M+b9Ebi5YZ7XNmmMT9MRCUlrzZy7JMQmKnIjpd4+R+gU8yyUnjEXQe2438BDYBvhgfwAcsbUbPRnGxpCQ4fLeUWAHsACss3EQ2GoebVy/8YaeSG0Iza3J1Ts2wSpk7+Q2MRjfK+O+53qiK9oQbAzoMZDzir0Rl4CXwAvgNXDLdmKOju5QqasZcybb7pxbdWUcMvl8pGPBrs8mnllxzi2a3Ouv5JBr/YYKF2zu7po85BJUkk11FaoMo6LNJpnUMJGe0FhdD7LD2xCsgoitRMJByA1Ri31DcBJYguKVa+4mcCfyaif09eBnKBqC6zAVAgesSegdo7mbpAo/gJ0ROf9mtphHeyH2YBzsqfgKIfm3CgaDVJ6YYBelfd9CLbxyT/Qi8N7GB+AxsLFNiz40wjOD/p+DInY0NgH7gFPAp6EXNqyHqVHatH5C/Zm63hSqytwQ+NqkJCd+spvLTKgiKf0odO4Dz4GnwBPgmOn4w6tvHuwCEVScX4EiX4a4Cty1BF84JseDY0ExHiM8qxTcZkkwVWVKHdMsCaa6o9LcLAlm4T/BvsjxYN0HRKWCujyZknl9Kb21m0RkU4RVYaoMWVtTgZRjU9XJb4SUrLSOn9CvOpkviVeic7AaU/V+IWStzsdvEwcqpZB3wJuEPt+evUrIPgZzhffDSiKCh4HzdpMsfATcsOsTwGkrU5LdA5ZNdgY4bgcl6bwGxWK3gV3A/qBvvGzPXLByt9eM17lGc1NhMRnxG7U/r/RC6oNQGBuyxp/QdG/scd/g1sniGJY+76U6WYExPTgIctLMTPEbCnT+hQdrhZUAAAAASUVORK5CYII="], ["m_bell", "Dzwonek", "△", "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAACgAAAAoCAYAAACM/rhtAAAC1ElEQVR4Xu2YPWtUQRSGn9UYYmxEDVaiGBTxByiKhZ1YWBn9DYpoIwS0srbRIn/AzkI7SxFEQRSENNoqoliJCiLxIznyLnPC3bt37tfMEoQ8cElI9s68e77mnBmYGZmYBv6GtfT7So51t+RYBIbr/AbWgKkgTj+TySFQa0jYIvAZ+ATcCdZMFykXJzxT4d0FM1uzUW6F/00nrM8gMQZng2ufAidL/vwAzBdc3osUF88EcUqMFxW7vwluVmzqs7326vOS4krvKUt3AVeA4xUCDwA3gP3hs4pTZXc3OsaHx9Osmd03sx+luKvil5k9MbP5sNdMlz27CPSEuGBmX1sIK7NiZotdE6etQLfcdTNb7SGuyFIXS7YR6OIuVZSSvtwNIt0rUR1NZcaT6AiwDGzrFuFRdL5eBB6EMuRH5BhNApV1KhMqGUcziXO+AAeBn4UzfIy6MqNyInHnJiBO7AauBXHR8lNnQbfeM+BUZus5H4F9dW6uEyjr6vkG7JiQwFXgEPAu7KViPkLMxd6hKO62T0ic2AqcCetXaokJ9DbpWN8ztAOefJWtWUygm1rdyqSp9VBdFots80ANY3FXpEnghrMpMJVNC6byX1tQhXOQaoEWyEg+54xRZUF/QT1atE/LSHGfMT3lP/gZrIlNTepcRiExdgKHY81CsZtxsXuA52FcdGtOEnU0er4DZ4HXRbFFCyoOdOxollULpH6w8gDPjDoa7SVv3Q5rrzewRYF+JurKYqPQxZNYP5/LDavH4L3QRTc1C8pyuUe3COWBSpu8b9lwaN+3wELhGm9I09DUhr0wtHp5rtCXOwG8bLNIjFiMtblD8YvK05E7F1n3fAh6v2iqw+97RogJ1DTXhNfIV8CfyMz8ONRSla1eNTXlqFOM6X0NPEsV3+YRDAXKCL3E5YpBF3AVuBwGoYfAzVjx7UKOJBFVVkqynJNLoFBieZkSbeK4kX9bPCbqvOBr/AAAAABJRU5ErkJggg=="], ["m_drop", "Kropla", "◔", "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAACgAAAAoCAYAAACM/rhtAAAC+0lEQVR4Xs2Yz4tPURjGPzOmMUn5ESELGyZJwhbFTor8A/4Cq1nNamQl+bFgY+d/UDYsLJCSlcRCExKJoSwNZo6eb+87fbvde+4599xbnvrWt9u5533Oc9/3Pc85EyEE/mdM9khOc+0A9kF/8070pOA08Bt4AOwB9sPasyL0QdC/gtT7YMROAM9Myb8lDPv4xFPAKnDVyAk37VkxShXUAvXbCnwE1hsjVd5J4DGMFtBZxVIFlXsKfmOMnDABXDeyRTH6UHAD8AXYWPmeK8BB4G1JLpasTuop9y7VkBPWAbdsTOc4XRX03JN6nxsICvr8R4A3pq4WlIWuK/PEX4iQEzTumqmo/9koUbAp96pQLh4AFruo2EVBz735FvUcykVXUe9moYuCCqKFqe9tT4z2C9hr1S4k52Kugt73LmaQE2aAK0YsS8VcBd0ULAHbEtVzLNs7UlMKJqmYo6BUkGO504GcoG3wvrUeT5N2yG4l/GZszN1Qjqc213QIYbItdgo5TaRxt8u5reHhGMkohzaCUzbRmRDCao8EhXmb22PUcmkrEs+V98DO9oTJgopF7vt7rIHHisQr9sIA5Lz1XG7bBmMKOsGXwKEsbdLxwzpCo6mNKSgnotYymx4vG1uAw9Z6ark0EdRzNdKjFafcNxTnlE1a63ZiBAV9Wtn3IaFztJCloEOfeGhE9+Y2BZXEQ9+N/Iwp0ETQj4nPUzf1Aryyd2uPprE244WiFW4qIBCDSO0GvjUNirUZr6onA5ET3hm5xvNKjKD7NR3Ah8pDHfgbK1hI2YvlAaXi8Z6V1EWTt5ja/EshKEj+zTAyDNXbg67QSe8Y8KLt1iHVUctxnAP+dGU0BqXLHIw6hOI3qjdCm6OteLazIYTlAl+4EkKYSzWro8vVRIIa5856NoSw2IHk1xDC6RxyuQT1wrj7XQghfEpw2kt2XHAxfKFJ4rRVcR1UNModVbeg6j5vtmmXPdMW+Rq4BzyysX7hFM+5CroQdPgVSFtAEdNYWfxs/AOKns2kfpFG3QAAAABJRU5ErkJggg=="], ["m_disc", "Płyta", "◎", "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAACgAAAAoCAYAAACM/rhtAAAEyUlEQVR4Xs1YT4hXVRT+Rk1HaRGJixAJEVuF6MKNlhlqiRCEGoK4SXDXIhCEoEVtClJq40YoSNr4Z6ObQEEXRWkrNUgUQUxHJk3NnCzHxvnke97z48yZe+97v6mFHzxm3u/de853zzn33u/eAZJ4mjHjP5CbBvT6jwO9R9A3ewR9H5uKr4EpRFCOZwJ4kHGo34WHmW+DiWRfRPshaBEz5y8BeAvABgCLAMxNxAWRuANgCMAxAEcBnEmkLWvdiCqCHZ4Zrs06kqdIPmB3/EvyZ5LvOjszO/hFF3KDydACkqdJjnfnlcVFksuTzVaSbQTNgEb+d4WYSI+lqCqyilhtIGr7cSKpAEwrRbNG0CK3u+LsV5JfkdxKchHZlIKeF0huJLmX5PlK/0NtkSwRtMjtKUTtAsn1XWootVFKVbc5HHGRnMQnR9AmhKIS06TUfeqIqa0irb8+Tfrfvvk6207yfoal2fSTseEWCcqwDM4n+U8wNOqiNicRaKth+y7H6qP3xSTvBNuPSL6SBjmBZHRgo43pUFG/lhyYo67kfDur6xdJ/hVIDiX7RYKWpjWZ1H7SkZwyUJyRodY2Z/zsiiT96Cx6Wus8LnUgp76RWG2Ns0geD76uuZVgQg3ayLVUqNY83siFvrAjaDFf6OqzFFH7XW018QyalLY6NKk2RzZahdjjSgs5i5oW3WGyKXY9mgT7Ut8SSfP5ffC536+NkeDJ0PjLyhplxax1rISzMWVhidL7+7WgRILaGTy2FSJoo/+oQs5wsLBbWPS17CjqBs3u3kDsH0uDn/qqDS0HahMngLW/2YGgavr5wq5jdkecHS1pmguNX2k8U7zSac84ofkIwHX33aA+UsgLkgZsg0TsqqAFvS3hvjMyAGBebGDo54DSz3FhVtsoAno8LIL6K4WryBimuwhZO4u23q8BGOngWJn4LpMJsyXoOODRs+sJipxkuie4skBA0ZP0P1D47vEDgOF0HPABMILzATzrOowCOG8D8gSFq66hamF1eo/pFDn99h6AcxWSNwBsSie8eAYxm28CTbYMf3ifPnXCieBsbcW5HTWXAjgINCM3iIzSugTALYtGsGUENQCPn9LLE25hnVuS2XqWpWUmJwL8LvEcybdJvpMUtV/CcrJOfbX8RFm3xXPK7am/hLVN4kHtbIOPzvSeEwY5AREVzdfB1+/JT89ebuvR7hEhJdxG0lR0VNdxQLZFKjN+BxE+j7tOSbDqaOihE53tKrVI5qIbs6SBSPTGXehuit6EUsqNTg1eTsdIDykU24LkoE2YettqawNT38shAJJZOgNNKpfciC0FH2ZSfS9NAl9LpVrzBydrv4Lkbxm7BwqConjstNEezhjTaI+lw0+Mkp2L4+lM5+RvMlkRzvR77IwS7GhBsTwk+SPJnRmysiF1vYPkt5VbCelFZaA4sWpF7evms8yM85BEkmRS+m6QTcF7KR+hLFhaq7O+RjBG8nWSVzvovzbcLk2InGbsQjDOrA/I5vTV7y2XFuEv3OxvvdkS4X4uMOPF43oAWwG8mgTm7LCnam/Wxn8awKG0XwvxIrSKfggaRFRO4jWvblmlhCU2/wRwISMOcv3+d4KRaLxAN8SL9Ny9dSumEsESonSL8mpKeAxdnep5E1fXsAAAAABJRU5ErkJggg=="], ["m_thermo", "Termometr", "‡", "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAACgAAAAoCAYAAACM/rhtAAACi0lEQVR4Xu2Yz4tOURjHPy9jhKSIDSUrP1ZioSQlSvIP2NhZ+INsZCGxsrMlC0UplNRMWWBh4UcGG2aIefS9nafOvN37vs+555LF+6mpmbnnPud7v+c55zznjMyM/5m5gcStgybWrxRPv69mf/dmNICDEicxbUx6FkIBanABu4H7wHdgGXgGHE7Cq/qocdA73gksAtvHvvQncCKJFV0uT6Tm6zzPrraIE/PAjSSsd67XOCgBcukTsKPDhhVohv8z9MvHGgedSTFGwMbaJK9l2kLaK/ciX1+KhGom3+47IdronbwZ7qDy7Ez6/wJwCKa6O5UhBOZo4ohpwx5maIGa1YMyxCz+q8wE1jJzsJaZg7X8Cwer+qh52Rf5tl1DVYzvKL/TeaUXfQVKnMp7vb+hpWcXrXZb0+HJt8Ei+ghURzq9HQPeA9tSj+6a8LgS/wK4CE3xWi5Sp7qCn7nU9rSZ/bC1LJnZvFnTZnHs2aqZXU7veoxQvyUOetu9wJ0WNzSsKhbkrvIuR+5eAY6n5+EiJdwwJboEXAO2tCSSTnU3gSXgQMvz9cB1YH+WAlOJHpr8/LsPeNkxMaKcBe6O3UR0Eh1ib3euUpy4kNSE+g41yobkZNSmCRwpiREV6GhNq2VTSYBSgR9KgnfwtSRGVKCfbe+VBO/gUUmMklksdFH0Gthc0kmGPvQo8Dx6FVLioNZMDfGtnuLEwyROW17oxiHqoOML+xtgT6HQb8BB4F0SFxIYddBRUB+mkgkjcaeAtylQSJzoI1B8TFcbjwMuvkp78JPo7rGGgkomb5tXJOfN7IFZU80sm9mKmX0xs6dmdimLX1TF+HulOZgj95WT+XXHLmiKAuVZnreeGsX8AcW4d3K0WAqFAAAAAElFTkSuQmCC"], ["m_mute", "Wyciszone", "⊘", "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAACgAAAAoCAYAAACM/rhtAAADTUlEQVR4Xu2YT4iNURjGfzMGE2PCQmqUIlKUskCy8qfIn0gWws6GncSaNdZSsrESCxHJWBArRJSVJiuUBSU0M8y8eq733Dnzzfmumfudq7uYp073fnO+e85z3j/P+57pMDPaGZ3tTE6YJlgVuS2o9bqqkoqRczGRG/WRDbksOMuJbQbOOrssh89BUOSGgRVAP7CrnQgGckuBZ0A38DmbfyvKTCC3EngDzHdis9uBYOzW50BvRCpraSoL5EaxKXKDwHLgRYFcGbSPMlwInzHi/cbNlxFMLRIgcqs85uaVUhpDsHYj8r+jSXGqP6cIyl1L/KRFS+qHi4Hb8E9y4bfK8MvAXs/0n5EllVQ68BVgO7AR+OS58ddI6mZ8dPnnOTMbKhmDZjZijdHv63SbWY+Z3YpeHzCr7aOhee190sxG/Z0vZrbP5zs1H1sofF8INbekhjJ0stopC0gb90TuWwY8cRfKcpo7D3T4OwuAoz5f825qszgeqkAHfAWckKOiheTGa8Aa4AYwI5p7Cxz2eq7QSBIMp6kKHVQkFX8XC4sdgZo8xZopgRd5Easn6WTd1Sy0mRLhNHCzsIj+HvAD2AR8H5cgU4inKlCsicxB4HFioSFgGzDgrh0XYq22YEDY52OCoAi9d3IT9Pd/EJT1pH3K1kMJgnO9lovLhIa31QRDWTwGnCqQG4meFwEvowpS59VKgtIxJYma2EuR1glPXU5il64G7sUaWJYkuUiLnLTuYeGeomTYClwHzhSsuhO46geT9RsKtcQ1NSYLWeerZ2eAnqV1Sowe10fpZMAvqIm1jFTL5o7Efxb6gHWJtihcitRmXQBmljCVxVT453hyCI+A9cBa4F0kJ6FZ0G82AFtcwMc6mqhZmMr3HWY2XNIzxM2CCn6t6JtZn3+GZ/0tzKtx6PX5WTGnVLyFVNcpUkOnvg/sj/u2EoQk0JofilUiuqYqXr/FNbgooDG0qPxfNkJluOs3OMVNI4S7cgiRFPROPe5iNJuxIqksewAcKFiyrNmYUCUKSM43S1AIjcAd7+uCJVVbs6EKQSFYUjG5G2rVQQ1vNlQlGFtS7j4OvHZ2WRrflA42i3G3sVzISVAIt8Qs1hNyE8yOHDHYUkwTrIo/ChO+dTj93PIAAAAASUVORK5CYII="], ["m_antenna", "Antena", "Ψ", "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAACgAAAAoCAYAAACM/rhtAAAEoElEQVR4XsVYTchWZRA9/mJhEiFKlmSLfhARC8IWYovIRBdG2MJo5aYgXBmJUEhRtJNWtVAXSQtXKoRB+IOCYGEkSJFWWhJlJWr4U/4fOR9zdLje9z7Pfb+ggcv3fvfOM3Oe88zMnbkgiR7X+KQ7keQbJA+SPE/yBm+Lfv9D8juS75Gc3lhX7bNakbwFTsA+IXkuASqJwH5GcloAlY0q32OkWCGTAFwCsAzARgBT05o/ARwEcATALwBkcAaAxwDMB/AggDGhfxHAmwA+Am7Z7JaKnXi3a0heD6p0hAdILk3MDrK1gOTnJK8lmjeF30kl/yWAjrnVKcYukHwlGZbOlLjuJkeuyfF/PspnSf7VArLzuLsAGtyyxNwfJB9OuxeY0ialY6Zk83ACqVPJ8X2HrRJAGT8TBsXczDCo+965Av+DyNhTJE+T/IHkx2kzAiaQ+juW5G9h8zLJx+Oe7lcD9I4/TTH3UspAG3s7SswguURyQyMcBGIeySux6MuuzG5jUM51PZKM7EvHaua2JVRKnmNRSnT/e5JX0/Ovw6bWOiwE3KL4FJY7WBwEUPcfInk0Cu6iWGzj65LxX0kuaTme+SS/TXpbGifwAMm/SR4n+VQfgE3QykjvTjucnZgVuFwqFpJc3AD7VQL5QiMplP2dSTa2o0rq2XgAF0JH/98AMDuK9nUAL8bv6QAOA9gDYAeAEwCeiHXPAyMF+jKAWcmf7J0LH4NxlHbQiAvHiP6qAOuv4krv3KYo++8LnUdT1uc4a83cjKkGYFPHSeT7OtZB8nojtoqAmoR1HfEg0THrmhgKkzvCxO9s62pdL6ltFtpEm9M1BcAxAPc2lK5FvOqZpDc4yTAMWuzwDIAVLQDeB/Bj+BgK3GgBWsykWyrLtPihSjC0jOaIJYqtKwC+SWXFcj56QZWp/4VBMSNwqotzA9XVqG2SewCsjPtOkt4ymhj02rUAxoXnXQDeTShWBXtDMzhMHcyvPb0GNTBJ1GUvj2ZAXYxETcRzUazzwFXtt1qxUUDd0byVKrSaWRfiL9L93bXtfZ9+sATcbJxIQN5JDp5OI4L6vvu7mtKu120JSNtzg1OL5Vn4Ismp6d2sdeoJLRuHZXEYgG6vchu1vaWhfTUBVOOgeO0dh30BeqaYkzpmJYJa+NxEWE/ziWVVg+Eq31VKKUacHJuT40MtM4X11ie9n0oT3H+RJO7/XFokK1qYMZsaG1xyFK+ePaqPug+DbaXlZDSibQ6tvzOxuLdvsvQB6Lj6OTnUPCwbbV8HXBM1PDnbNQdrWGp26gNx1AI0Q3or2Jm+WCkzu7pkA88jwYddc3AzDmsB2tH+xN7WiuPyutfSOmW27lfFYQ1AB7wGH38NUGnx0FRypOcCdDaBFGAnXCeGmm5GrZK6kdUAJkSnchTA/hgZ1dp3iXyoLdvS0uWUpXLs1AeifxMD+vwmBkrs5WTQ+1hJYvGA32mjxKCH9bsA/B7bPRVs6FmJPYknwJMADoQNrXuyTJ++15a/72Wdl6Pn070a9rzWJeoZcuQtpAJeVWr6zCRq8WsYqxWfTqf0ASjxhDYsUK33LFM1BtwE0lXIWBbjtKsAAAAASUVORK5CYII="], ["m_star", "Gwiazda", "★", "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAACgAAAAoCAYAAACM/rhtAAADHklEQVR4XuWYS2sUQRSFv4QYg0QNEXyCEUERVyKKIK4U3bj0AS7UhQtBEQz+AzeC/8F/4cZV3AbcKIgLNy4UH4hCDPhIzJHTVGnN0Omptloy4IGmZ6brnnvq1q1bt2dEEsOM0WEWZ/x3Aj3hTic91vESr3TM19lsPVFH7jZwP4gc70LsSEe7eAL4BrwEtgDTUAn8USqyi3wxh4XsAmaAKeBE+K04hboQGEXcAtYBI8CNsOTF/F0ssQUuA69DFI0FYHMQWbRxSmcYxZ0Gdib5tgm4BJW4omXuQqAxG5Y2xc3wpUhg6RJ7gpPAm3BP8R3YDXwo2cl1EYynQbw7Aunl8uFrQ/j9co04Yz1wJRkb7fr5+v31oDSCxgvgwCpRcl3cXxLBuvxwPdsYlsZlYx9USe+E92z3hIgthYLs56thL3Av4VoEXiVc3u2ehLm2Al9CuvyBT5JwjUkalXRG0ntJS5K+SlqW9DO5SpFymds+7Ms+7dsarKXSlQr05yjylKTPpUpawL7ss0ecBdbloJcxLuc8cKQkhzLwBDiW+Owp7HW7OBZX348CD4B/8V5gTnPbR+qzF0kO9n92uCfC89mQJ13BOWdO+7QP+6rV0iQwPosij0v62IFCc5grimvUkCPQY8YD4ZSkZwUibWuOlLNRQ5tC7ZPAXYvz5S2wPWMDpHgH7Ai11PU3q5lt0yxEQnfLbkrbwja2NbLEGW0EetaO3kWoWvy2sI1tW7VgbQUaZ9sqSxBts1uwNgKdf87DwwUCbRtzOQu5Aj3OAg8O2BxPgbkGz95Y5jBXlu+sQUnbfm4VYr9y3gUOASeBa1B1Lv2wP3OknM1oOEnSZ7EOPq+pgfOSZpLaFgv7tKS5mvHmyK6DOQJ9DPmalLSYOFyQdCeZYBTW7/yqpE+JnTnMFXmLT5IYvfPByYqkx1IVoaazND3LLf6hVNka5sqKYk4Eo8BHobm8kEQtPmvi8ZjYDNjWDaq5OhMYG9nrkrYNiFqT0JgC5jDX7665aR+0OYsj4sv636C1bRuB8agr+isj+c/GtXAg2ghcE+QW6jXD0Av8BaRmpJa0P8WJAAAAAElFTkSuQmCC"], ["m_heart", "Serce", "♥", "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAACgAAAAoCAYAAACM/rhtAAADCklEQVR4Xs2YyWoVQRSGv4QQgghKxIUjziCo6MIBFLNxI7oIblyoL+EbiBtBt+4En0BFIm7cigiC4M5h4YSi4BhjEIcc+Zs6TaXS9/ZwO7n3g0tD3xr+OnXOqVM9ZGYMMsODLE4MvMCRGhZU27j9HPAXsmcZjfsOlfigLKzBXUwRox2E9tI3p5tATRBb5zSwHxgHfgKPgRvAdBhNC5FF3XWa9p2PLFjwGwnv9LxmZtNmNmcLmTWz22a2MmrfS98FWorEDYfJ9pjZhwJRRWgBk9FCm/b1xeW6UoFqIIHbzexHRXHOHzObMLNxM5tp0PdEtAu5rtQHPSDeAOvKQrOA78BMw76zwGbgS/D9zIfjPOjReKnhBGJFD32XAddDoOXpLLagv3wPrG5gvTb4BewA3oXB5tyCniIOAKvamKkhY8CxsMWZwVygP/cNwPF3KF5cehYvb7jyNpEf56QCFYX95lORQD+iHgH/+qzwoQeInnEUe5p5C6ztk0jlwi3AZz/X0y2W6qt9EiemgI9xoBadJNruZyEfLSVfgfXA76gqKqyolX+Ui2TmpUIJ+iRkz3kFcLrFXiHLD3cDz5dAobb0IPAgKo5zOhWscbGqovTUIgl9AuwNY8cFb6lA4fcImf0FsK1lkd+ArZA9NZd8bwHdbnXabnVS5yOhjGoLjX08lFbSUChOdBMo3GHlJ5MVb3BVOA9ZQlZx4IdEMR3uJOn70dDuYs1KuYibYayxKnOXXTtjtFr5472QhprwFNgZLKdtLb1T1xEoXORrYGNNhboKbAi+LGGl4qr4YIpWLb89GqxZFRUgulcrYmPfLqUsSFK0avWRBc8BVT+NXQDuQl6QVKeKoxa0cQe/XCFo7tQJinSuuj4Yo1uYyqP7wOEOJpGlN0WWq+R3Mb0IFKohxStgTSJS4ndBdq5XDoqUuj6YoiSr30RyGkjQGeBl8Nnalstp6INxP0/iZyN/vBLG9f8az9PrFjueH2+FolOf6fxdT7QlUMQlWvptsTF1PgGXIT/z8boXADVo04KLwn++WeohrGDSzwAAAABJRU5ErkJggg=="], ["m_note", "Nuta", "♪", "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAACgAAAAoCAYAAACM/rhtAAACpklEQVR4Xu2YzYtOURzHP4/GmLBRk7KwQVL+ATvJQpEkIVtLKVsbLykLOxtZYqcopWZDTbKxtdCsLIgymZAkL2Pmp+90Th33Oeee5957npeFb92eus8953zu7+387umZGZOsdZMMJ0084FQhC2qecK4/sHZ1Vm+IMTjtIFe7UHa1oEJEAKeBY8A3YD1wH3jiwAT6uzWkLNjhmnFjX9i/WjGzOTObdf9Pm9lUm3VKJcmPioU072HgDXDJWVAxOdM0MUsBpubZBFwDXgMHgZ8uJOT2gVQKMKedLiYfA5udRQWZzYFRAfqaexRYBK4M6vZRAnrJ7Ved2/cHbo9qHIBecvs8MAdsSyXPOAG925Xtj1LJUwqw2hJ9zWVNRVtSz5cCDCXYU+5agD74mJL79jAApQ3AA2AvcAh4lmkeeqO0oKT9WTVONe8pcADYBTwEvqdgYhqWBSW5TTuHQFWU3wIngR3ADeDTIKDDBPQSqLoZraW9+CNwEZgFzgPv3YuM3IJVye2yqED9NncL2O5aNamvLcvuhYH0bNXiviltIoF6ED/+XWqCQQD9M7FS4BdqGyrh+GjnnQMMu2EFuErGHljbTxXkr4C70NcPNlX6s6Cmy1UXrP/PmtlipWMOtWxmv4Ibq2Z2xI1t1UWHTCkL6r7MfxO4kDFHzgudFIsdLah404dQDi6lYscVMUB/T616G2nb0pddEcUAfcBubbnCCvCl5dg+1VlwqeUid4DnbovrfLpQZ8HrLQC1U1x2cJ1OFLxigHprJco94HYDyGXgDPDBjSkCWFcHfQ07Z2ZLNXVQdW/BzPaVqn1hHcwdHvmSo98TwHFgN7AR+Ay8dOcwijnJP19MOUC/qNxV57IiJ1kxDQLoFetmJIF3ztaUmgCORbEsnij9B+yqv7gh/xdMkhtFAAAAAElFTkSuQmCC"], ["m_sun", "Słońce", "☀", "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAACgAAAAoCAYAAACM/rhtAAAEFUlEQVR4XsVYO2sWURA9iTEGi5hChBQSKxGJYEgTLBQbEUXxBwQi9tZCfkOKoBJBUQxaCT6wEhErJeIDTSH4IIiIjfiIIaLEmJGzzshk2fvY71vxwPJ9e/fu3DOPO3dmO0QEDaELQDeAFQBL+ts2Ohok+E/Q2YBUWo4YBTAD4BaAbTrWtnwT3g6MxGEAIyqIBF8AxTO6vGWkNOTzXCW+KwuLwRyk1k9O4GLLmSRtsQ6guFIw60YNENLAxvnymJLkDm0KlEvlh1V2EFUEOcarH8BjABcBTGrq6IkwzM1XlEGvTAF4AGBC16u2JNNM6erS+1FZjdM63l2ab/eXdfqKiBzROSbL1rC5lGXg/JHAfFQR5JgJPlkieapCUKeODYnIuIgcF5FNOmbPvEzK8DgjUszzc//yChHkuGlbFnhBFTCB/O2p8ATH/Bz+JxmPKoVXcYoR9CS9S76phaqIbXTWM9lGlG6kOw2hkKlFkJPNOudFZEFEdqllbHxApLDqnIh8EZGvIvJWRK6LFG43GQybCRH5KSJTbjxqpJQF7bnFZF9po3DBpZLbPH6JyDUNF3P3cGhDVIRJrWLBEivTxA8AdwHszUyMrwDs0HTCd7OPwFCirgITK5M1F2DuyiVHbAVwU9+lgtnnsy+3mChDhJlYDZsBvAawNtN6Biby/QDu6DqxI5QK/FGiyu+BMdsU05GYS2Emd3MYB1rQ4mE3gD0AFgGsUbWpNQ/+qwDeqVZzALbUtJ5hAcAAgHkAvVqerSu5nPdvADw1C5pl7kXUP6EaMc/Np8wUwbKIbFdZBzQDMDf6i3hu2SK31jPQ2jmlVAwW59xwoTjeYAJIkA0OMZ5wMed+Bgo30T2tgBngg744C+AsgPXcCqo4NwZJP9I5y61skhttuHg2UBEFebSSZoYAPIykpBiOApjWCp3WCoWYVfK10ow/l6+0YMVnda3H+XX6YktHDG7G7Us9IXLwEcBOAJ/0NGn8qPM9BMnxnq6+rQEeAzfDIID3Sq5P815eBsk4SSxPskRiqcQKhtWNFbTMZ/e1zOJz5rpFkcKlx5x8vsNSjSUbSzcfMkEeKYKxHqJcsLIUYxIeLBWtVJDk2Aaw2G2sYLUaMNVDcF6o5DcZVIb/WdhWlfzlRizZk1gTU6eH6BWRfdrRscrmIjlNExsz31QlS37TOreHsPkHNUZ5rp5LtKi+xyHY4laSDMUgF6X2OT2EETzkmiL2yL7p8utYOEyqr7mZ+kudYtLFXmCqh/AWtK7tUiIpW8yNuR68si9O5SI+f+Iq4KZguZTHnqGyDUj1JCzLc7M+KxL7PpPTc1jJH+WQsiCRsxjBI9AWi31k8vC9TiVyCOaCRxm/qpIcv1rVUS6IOsXCf0GTFjQ3E3RdbmhE8RtP4i/dvahFegAAAABJRU5ErkJggg=="], ["m_moon", "Księżyc", "☾", "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAACgAAAAoCAYAAACM/rhtAAADMklEQVR4Xs2Y34tNURTHP3dMY+JBaZjkVykPfkRCeZCESaFEKf+AFy/ePHuU5IGXKf4HpZQ3JYSUH6WYEhNqXhhTTIwxS9/TXjpznHP2OfecO/nU7t7b3Wft79l7rbXX3h0z43+mvwVxfZA0MduCvXk0Eahn1WZ6IczxN6/DQBCm2foRvu8FzgCr6xiqhHywRhtM9T1lZg/M7IuZzZnZczMbMrP+GvaiY0c7hMH6zJKm3yfNbMzmM2H2V7z3q2q7tF8VH1Qfd/5bwDGgk1qeX8C+1HK3GigxgfJRDTgMPAHW5fjNKDAGDAaRrdIpyYOePjTwW2BlzsjfgLWQfM6F1iplUexL+6hAnLgJfA2RLIGtUyRQqUT57TqwpWBUbUGXw3/q2xPyllgzp9nYDjxN7RJZNHMrerW0ZYlasyqB10rEifchgGKB1ojsEuu3lmsnsCdi+V34v5vdqDJZ4/I9cQ5YFLHyufIoDcgKdGc/0MBmq6QFuu+tCok5hpK36El6yQsSF7sr5LUYGxZaoKP0UoX1kPhsq3tvluwSC1+6GEtDpMtGz1JNXoqoekhRRXM++OCCCpyKTV2KQ5AstZY572Ubkzbq0fiihtXFwJUg0HNoq+QJfFYzdZwAjoZasHWR2WLBBU+EQqAq34FNwIcQ2a1VN3lbnZb6YVVlAUW0nhkKe/mSms8XkhXoOU2VTNVodtYAb0LqmQ5BoyVvFDx59aAXq6+AzV3MhF5She7Z1LM6NohsUvczT/F2mXOG1blWR8eRzNGyLlNmdsnMNjY5JxcdmnwWbwNHupjFND+BceBlaDqAyX2WAYeBu8DV1G3FPMpOdRKpqf9YY/uri6J9BLgffPWffb3MgSVOD+yHxOnb5jdwHLhXJE6UCfTt6zVwMJx920Izdxq4E62IKjiwXwYNhwuipnwys91h3IHY+FUEqk/6xuqCmU12oXLazEZTgqLikluP2Buk/lfqcaP6vGhm42Y2UyJ21iy5+bphZsuDLb1s5Su6siguwlOQsw3YAWwNF5gKrklIig4l+8eZhK1Lz8p0I9DxyiVWGHg/BV3xjlFAE4FOWcnvqapr2hDYU/4AfxyrlghnIzIAAAAASUVORK5CYII="], ["m_cloud", "Chmura", "☁", "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAACgAAAAoCAYAAACM/rhtAAACmklEQVR4Xu2YPYgTQRTHfzmO8ywEC0Vs/GjEysoPhBMFwUILazt7G+0FG8HKxlYQxEoLQbASREQQVOQ6BdHC6sAPOC08lfOe/Jd5cTImm92dvWyK+0FIyGZmfvM2783M9syMaWZmmuXEhmAuUx/B2dwZRmiy8YRX2+g7V1BC6kMya+EVMxe+ayzbyygzGvx3ZLMAHAjCb4Gn0fV54GejiEqwwWs2tNlvZvfN7LuZrdk/9HnFzB6b2UL4rbepNV6tH4eB5sP7FTP7FUmNYtXMboY2c3WDUVfQB7hVQSzlWZNI1hH0W3SpgZyjiWnMypGsmiRePrYDH4FNjf7woIVfyfQ8lCRlfilVC7VKiTq7miEnesD1IKfMHkvVCHpJ+QRFFHNQudkcOhhbJ6tE0Ge6D9iaYxZQf3eBM6FOqoiPXjBK0l5JMRNdP21mfzISJEV9LZnZhShx4vEKt1GCnrFqcNnMFs1suUW5lEdRCRqQHCboJeC4mX1ZR6kyyb5XKuiRO2dWrACT5mJaJ+Ms9oTZDbyBamWgZT4De6LkGchir3W3O5IT24CTYftWZLZHTe9K953AoZajUgcVcgn23WJBrRQnOoyesyOeUSwodtWZ7jrxY5igM3CxI14NE/RdxeKQc8UkWQEehNwozjF+i309fAl8naRRwkNgKazNRdDizYI+6xB0oyNB1cDzwal/GEu3W76tegEcnqDoMnAEeB/G7G9k0+2W3+qjwOsJCEpEf6u9wLtULr3Fwg/fEj8IXAO+ha16W2iMD8A94FSInCLoK9kAZTtqf2IgzgLHgC1BVhW/LhLTWeYJcCdqrL+VP5n4j3Fb/tLGGahfv2Olj0XGCTqKZvpwqCkSqvyspqpgZ1Q5NHXKhmAuUx/Bvw8Qx/Z8hsH7AAAAAElFTkSuQmCC"], ["m_home", "Dom", "⌂", "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAACgAAAAoCAYAAACM/rhtAAACkElEQVR4Xu2YPWgVQRDHf+8ZYrCwsFBBtFGwEUFUUHs/wEYrG3ttTG8naG2jlaWVYpvKRgsLwc7Gj0LBRqtgpdEkb2SOmedyubu9291HnuAfjiQvb2d/zN78Z+5GIsI8a1wYTuMVjVkymMaa2FUsbqlAiwa2Bzhgv+tn2SoBqCC/Dew98AE4Z58tZRNqkWRcS7b2uIisyl+ticgl+59/J2mfpEW1jS+IyM8AzrUpIsu5kKmAnpUbIrLeAOeaiMh9g1xMOakUQN/orkgF0EePA8jxENAhgBrYM/ewD1VNKwa2INIfctSzk7gBbwArwOXE6nwLnAy8UuN1qg/gAkwDvQFOxYJG9AU4AazC1KJaFfNBh9tr/pYLpzoEfAROm1d2GnpXBt2AD0KVuX2x1AzUD+Ai8AoqQ19rWt+WQYfTjvBuBnCqXcAL4LrB6d9b1VDyXqlXRKqOMGupod9uM/Q6oMPdEpGNWZPV9CCAnHplCOhwdwYYcGk9rXulF4nPck+AawNv9tJ6DZy1oGMvEi2Kl3MApzpjhanuUfmcSgGfAY+ATSv778A94FjpFNX0DVi2PbWz6OVD7yTWSZ4D52cMqKZ9tG0Pz2CYTZUbZ/5EHJcy6OXe66r6dAgYNm5PtT4EzVr63Kv7aT1sGR5ivXjbFWYwVZqBT1D9DKXZPwzsSA1cP+JU/QKOtCz+CuxPDVwKUG+T3TY6uXxMy8peKUA9Wh2V9Nm4Dpj94mfui+Q/YK7++Qzm3uS566MZ7JPhUccx9lnfqVgn0dFL1ZYJhfPvNMl7a9f69S7CNkD3tJs2D2q3aJKu17kx9ECVg121TtL2BmEn8NkC12NUis2D267YEfd9Kd6WoT7r/b12o+Y+g38AVGWzQK1TKpwAAAAASUVORK5CYII="], ["m_mic", "Mikrofon", "●", "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAACgAAAAoCAYAAACM/rhtAAADW0lEQVR4Xu2Yz4uOURTHPzPGNE2SJDVsjCILCSE7KUWj7DQrFspSUbZs5w+gRtmQxexkJU2ixEjKigURu4mFH2MY5tfR9+2e6c7D+z7Ped7BZr51e973Pvee873fe+59zr0dZsYSoBPoSkWYB6bTsy10LAFBEZttwqLVu0qQgXbQnZRaB5wF9iQVnwOXgDfpf7MBlEMK1ixdqd9ZM/tuv2PGzC6nNt427CvcITnsTs/zfyBWxLVCn5DPOjGoBaFF0A+8yhZGKxwFbteZbjmLwuP2QkVywsXkJBzzdQh6n32BkW2GRj8tlpDPUOMCegIEw8o52iGoOPzraIdgx19nF42H/4F2FPwnWCbYLpYVLCC8NbWj4PvA9H1N32+lZyGSVQnKsBfP7W4ECN5JbUVOXxW3VYq62Yx/V18CW0u8fAI2AZNR9apu1H3ALWAMuJmcuBKHgPEWBDW1A8BElvlcAR4B94EdqW/zmWyRTXemd/1mNp2y0Dkz6ytkyb1mNmJmE2aN9ypTZjZaaOv2vmUZ7UBZxl2W3XrmPJ6MzpvZKbOGM71zp25nu5ntKtSrjRe9n022JrMBFO0s8Coj2JNGeDcb9eNUJ+XU38nm547iALzt9czO6ypHgTKCPrIDZg31BD0Hk3ENIB+9K5Xb9UFKPQ8V4dxSEJQjn+an2ejl6EimoEhIQSeo36rzvlvM7EvWXyGjtqWnvTIF9V5GVLQ4vmZOFEtDZgvT18zWGbNFC0PH0YNVCVbdB/2GYC/wABal+x+Be8Ao8AKYAbYBB4HDwIZsG5oDTgAjlU94gUO7T8dOs4VVnUOx6duMx2sOqX+8StzlnCIE83hU/Fw1a2wVZVC83jKz9VFyal91inP4rq+vySrgNHAM2A2sTg1/As/StA/DQmIRv0wKTHHeVgr69uH1w5mUYwW7xe2ost+651VXUWfj3vR9XpvJrLo16VD2PdXLl+4MQ6hLUCmXp10/kkdlLY4p4HOISRNEY9AvjoaAwaTIirS1bMxiUKTfpa1EsboSeAicTKpWTlqjBAUlm1KoarKbYz/wJEIy6sQTVV27SQVtvHq2Kt7mA/A2Qk6IKuhTrKdut+S8bJAirzDQtbCyardRCVGCjpCTDOF+dVexVClT7k+ovDgcvwBAngpiL0eERwAAAABJRU5ErkJggg=="], ["m_headph", "Słuchawki", "∩", "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAACgAAAAoCAYAAACM/rhtAAADRUlEQVR4Xu1Yz4uNURh+7m1MQxIWJk1iUhaa2Aopm1mJDXays5GtslBWdjR/AEV2rMdGlCISNpQaJUZsRsZEmsbMPHpu572dOXPOd858d7puk6e++vrO+d73eX+d857TIIleRrOXyQk9T7BvFTwoIyUnNHYRaD3zneho1MxBIyXMZQj0u3ERFeEVoQ7BAQCznpYRAAcA7AKw3X2fAjAJ4DWA595c/SuDyonKg4VPH8mmm7uT5BjJryTnmMY8ySmSd0iOeHr6C3WilJwJ3EDyLsnZClIpiOwjksOOXBHJEoIm6ATJ6RrEQsi4C47kQM6TOYIm4CLJhQpyGpsh+ck938mWx6pw05FTVJI8qgia5y6RXIxo0rcJkpfJVk4qR02e3gdJnif5ssK4W7lwpwiasrMJciqOkxHL9Z9P1OQfJvku4c6rVSRjBFWp8t5QohgeesSUAppr1e3L0zeR9fPsRoSk0uOok7nMuBhBC+3TiLBxz9qiKvQUW65dj8iddMZkCdpadyQS2g9eUsc8lis4jRvJxxGSylfNWWJ4KNQGHwQCFIZ9qTDklgpv3NJnE8lfgY73Mfkx4RtJ/g5+FmHNza5bBWRNhnYiH1oV9rr/2xHyOxB7Pw5gvbd/qqMdc91KR52Jg/Zi6boWNBoNAOfcnHaX5RO0lulY0G78ADDuvq1G/2id0GcAHwNdhxz5tp7Qg+oyBoOfpgFsA7DZWdwpSUVBzhgC8CXQtWVZp+PFXBW8m+TPxFqlvLzSQaHYEnLG7enKuXCHUme0ZE301ym9v8nsnxI46hbm2I6RKhIlvZ4dmfZM+OaviRYuc/ueTLurRD7lwrCS44LmKn1UgOsyOrYC2O+OCs0wB0vOoAsZBTFYB12Sv+IQreJSyItdQ4lF/xT/CXaKNenBkkpPofw8nNhbSyrUbgrqoORfcWjzsBBr3VGXMVOg9YWbs5LOxjz3DMhG4A+ACdc0LIZbnQ5CVYfyJ6uwF99OHMQEHVV1ihSv1lYau5sZBnDa6wmVc/L0WwD32pbVg+TIm6MADjpvWji1Q90H8MoXHRJUqKtClxsvQU7GkvGYB/2rNR8d3/V5iN0nCsuu6Opcv3UVa3Kh7ip63oN/AZbnppeIPnfaAAAAAElFTkSuQmCC"]];
let CLM={},CLN={};async function clmLoad(){try{(await(await fetch('/api/colors')).json()).forEach(c=>{CLM[c.k]=c.v;CLN[c.k]=c.n})}catch(e){}}
const TR=v=>(v&&v[0]=='@')?(((CU.pal&&palM(CU.pal,CU.pages||2)[CP])||{})[v.slice(1)]||'#'+(CLM[v.slice(1)]||'ffffff')):v;
const CUD=()=>({on:false,bg:'#050c1e',ph:false,el:[],pages:1,tr:'none',enc:{}});let CP=1;
const CGL=Object.fromEntries(ICC.map(i=>[i[0],i[2]]).concat(ICM.map(i=>[i[0],i[2]])));const CMONO=new Set(ICM.map(i=>i[0]));
let CU=CUD(),CS=-1,CHI=[],CRE=[],CDR=null,cuHT=0,cuLoaded=false;
function cuPush(){CHI.push(JSON.stringify(CU));if(CHI.length>60)CHI.shift();CRE=[]}
function cuPushDeb(){if(!cuHT)cuPush();clearTimeout(cuHT);cuHT=setTimeout(()=>{cuHT=0},700)}
function cuUndo(){if(!CHI.length)return;CRE.push(JSON.stringify(CU));CU=JSON.parse(CHI.pop());if(CS>=CU.el.length)CS=CU.el.length-1;cuAll()}
function cuRedo(){if(!CRE.length)return;CHI.push(JSON.stringify(CU));CU=JSON.parse(CRE.pop());if(CS>=CU.el.length)CS=CU.el.length-1;cuAll()}
function cuAll(){CU.ph=false;CU.pph=[];if(CU.pages==CUWORK)CU.pages=CULIVE;if(!cuHas(CP))CP=1;if(CP==CUWORK&&(CU.pages||1)<2)CU.el.forEach(e=>{if(!e.pg)e.pg=1});$('#cuon').checked=!!CU.on;cuPages();cuOptFill();$('#cubg').value=(CU.pbg&&CU.pbg[CP])||CU.bg||'#000000';$('#cuph').checked=false;cuList();cuProp();cuDraw()}
function cuMeta(){CU.pages=Math.max(1,CU.pages||1,...CU.el.map(e=>e.pg==CUWORK?0:e.pg||0));if(CU.pages==CUWORK)CU.pages=CULIVE;CU.on=$('#cuon').checked;if(CP==1||((CU.pages||1)<2&&CP!=CUWORK)){CU.bg=$('#cubg').value;CU.ph=$('#cuph').checked}CU.pbg=CU.pbg||[];CU.pph=CU.pph||[];CU.pbg[CP]=$('#cubg').value;CU.pph[CP]=$('#cuph').checked?1:0;cuDraw()}function cuBgc(){return(CU.pbg&&CU.pbg[CP])||CU.bg||'#000'}function cuPhc(){return false}
const CUMAX=150,CUPICS=10,CULIVE=5,CUWORK=6;   // 10 zdjec w oknie; strony 1-5 w obiegu galka, strona 6 = kreator ukladow (zawsze dostepna, poza liczba stron CU.pages)
function cuHas(p){return p==CUWORK||(p>=1&&p<=(CU.pages||1))}
function cuPgL(n){return Array.from({length:n},(_,i)=>i+1).filter(p=>p!=CUWORK).concat(CUWORK)}   // przyciski stron: 1..n i na koncu kreator
function cuPgNm(p){return p==CUWORK?'🛠 Kreator':'Strona '+p}
function cuAtMax(){const n=CU.el.filter(cuVis).length;if(n>=CUMAX){toast('Ta strona ma już '+CUMAX+' elementów (limit). Usuń część albo dodaj nową stronę.');return true}return false}
function cuNew(t){if(cuAtMax())return;const E={rect:{t:'rect',x:40,y:40,w:120,h:60,r:10,f:'#102a43',b:'#19b8ff',bw:2},circle:{t:'rect',x:60,y:60,w:70,h:70,r:35,f:'#102a43',b:'#ff9f1a',bw:2},line:{t:'line',x:40,y:200,x2:240,y2:200,bw:2,c:'#19b8ff'},text:{t:'text',x:40,y:40,w:200,s:'Napis',fn:'18B',c:'#ffffff',al:0},data:{t:'data',x:40,y:40,w:200,d:'time',fn:'22B',c:'#ffffff',al:0},icon:{t:'icon',x:40,y:40,ic:'star',c:'#ff9f1a'},bar:{t:'bar',x:40,y:40,w:160,h:8,r:4,src:'vol',c:'#19b8ff'},wx:{t:'wx',s:48,x:40,y:40},slogo:{t:'slogo',x:40,y:40,w:70,h:70,r:12},cover:{t:'cover',x:40,y:40,w:100,h:100,r:10},seg:{t:'seg',x:40,y:40,h:60,c:'#19b8ff',al:0},img:{t:'img',x:40,y:40,ic:'sun',s:48,c:'#ff9f1a'},photo:{t:'photo',x:40,y:40,w:140,h:140,r:12},pic:{t:'pic',x:40,y:40,w:200,h:130,r:0,id:1+Math.floor(Math.random()*9000)},eq:{t:'eq',x:40,y:40,w:160,h:60,n:12,st:0,c:'#19b8ff',f:'#ffe14a',b:'#ff3b3b'},shape:{t:'shape',k:3,x:60,y:60,w:100,h:100,f:'#102a43',b:'#ff9f1a',bw:2},frame:{t:'frame',x:40,y:40,w:160,h:100,r:14,bw:4,md:0,gl:0,c:'#19b8ff',f:'#ff9f1a'},arc:{t:'arc',x:60,y:60,w:120,h:120,bw:10,a1:225,a2:135,c:'#19b8ff',f:'#ff9f1a'},vinyl:{t:'vinyl',x:40,y:40,w:140,h:140,c:'#101010',f:'#ff9f1a',b:'#5a6f90'},grad:{t:'grad',x:40,y:40,w:160,h:90,r:12,md:0,c:'#19b8ff',f:'#ff9f1a'},aclk:{t:'aclk',x:40,y:40,w:140,h:140,bw:4,sec:1,c:'#ffffff',f:'#ff3b3b',b:'#0a1428'}};cuPush();const ne=JSON.parse(JSON.stringify(E[t]));ne.pg=CP;CU.el.push(ne);CS=CU.el.length-1;cuAll();setTimeout(()=>{const o=$('#culist .cuit.on');if(o)o.scrollIntoView({block:'nearest'})},40)}
function cuShot(){window.CNOOV=true;try{cuDraw();$('#cuc').toBlob(b=>{const a=document.createElement('a');a.href=URL.createObjectURL(b);a.download='ekran_radia.png';document.body.appendChild(a);a.click();setTimeout(()=>{URL.revokeObjectURL(a.href);a.remove()},500)},'image/png')}finally{window.CNOOV=false;cuDraw()}}
function cuTestToggle(){CTEST=!CTEST;const b=$('#cutst');if(b){b.textContent=CTEST?'🧪 Test: włączony (wyłącz)':'🧪 Test ekranu';b.style.borderColor=CTEST?'var(--o)':''}CDIRTY=true;toast(CTEST?'Test ekranu: pola z danymi pokazują najdłuższe możliwe wartości. Czerwona ramka = nie mieści się.':'Test ekranu wyłączony');cuAll()}
function cuDemo2(){const mine=CU.el.filter(e=>(e.pg||1)==CP&&e.pg!==0);if(mine.length&&!confirm('Zastąpić elementy strony '+CP+' szablonem 2 (neon z okładką)?\n\nInne strony zostają bez zmian. Możesz to cofnąć przyciskiem „Cofnij”.'))return;cuPush();if(!CU.el.length){CU.bg='#050a18';CU.ph=false}
 const card=(x,c)=>({t:'rect',x,y:206,w:142,h:98,r:14,f:'#0c1a33',b:c,bw:1});
 CU.el=CU.el.filter(e=>!((e.pg||1)==CP&&e.pg!==0)).concat([
  {t:'rect',x:6,y:6,w:468,h:308,r:16,f:'#070f22',b:'@frame',bw:2},
  {t:'data',x:18,y:12,w:200,d:'time',fn:'P34',c:'@clock',al:0},
  {t:'data',x:222,y:24,w:242,d:'date',fn:'16B',c:'@date',al:2},
  {t:'line',x:18,y:56,x2:462,y2:56,bw:2,c:'#19b8ff'},
  {t:'cover',x:18,y:66,w:128,h:128,r:14},
  {t:'data',x:160,y:66,w:302,d:'station',fn:'P22',c:'@station',al:0,st:1},
  {t:'data',x:160,y:106,w:302,d:'artist',fn:'18B',c:'#ffe14a',al:0,st:1},
  {t:'data',x:160,y:132,w:302,d:'title',fn:'16R',c:'@title',al:0,st:1},
  {t:'eq',x:160,y:160,w:302,h:34,n:12,st:0,c:'#19b8ff',f:'#ffe14a',b:'#ff3b3b'},
  card(18,'#19b8ff'),card(169,'#ff9f1a'),card(320,'#19b8ff'),
  {t:'wx',s:40,x:28,y:214},
  {t:'data',x:76,y:216,w:78,d:'temp',fn:'22B',c:'@temp',al:0},
  {t:'data',x:28,y:262,w:122,d:'city',fn:'14R',c:'@city',al:0},
  {t:'data',x:28,y:282,w:122,d:'minmax',fn:'12R',c:'@date',al:0},
  {t:'data',x:179,y:214,w:122,d:'vol',fn:'22B',c:'@voltxt',al:1},
  {t:'bar',x:183,y:252,w:114,h:8,r:4,src:'vol',c:'#ff9f1a'},
  {t:'data',x:179,y:270,w:122,d:'buf',fn:'12R',c:'@kbps',al:1},
  {t:'data',x:330,y:214,w:122,d:'codec',fn:'16B',c:'@kbps',al:1},
  {t:'bar',x:334,y:252,w:114,h:8,r:4,src:'wifi',c:'#19b8ff'},
  {t:'data',x:330,y:270,w:122,d:'dbm',fn:'12R',c:'@kbps',al:1}
 ].map(e=>Object.assign(e,{pg:CP})));CS=-1;cuAll()}
function cuDemo(){const mine=CU.el.filter(e=>(e.pg||1)==CP&&e.pg!==0);if(mine.length&&!confirm('Zastąpić elementy strony '+CP+' szablonem ekranu radia?\n\nInne strony zostają bez zmian. Możesz to cofnąć przyciskiem „Cofnij”.'))return;cuPush();if(!CU.el.length){CU.bg='#050c1e';CU.ph=false}CU.el=CU.el.filter(e=>!((e.pg||1)==CP&&e.pg!==0)).concat([{t:'rect',x:8,y:8,w:464,h:304,r:14,f:'#0a1428',b:'@frame',bw:2},{t:'data',x:140,y:22,w:200,d:'time',fn:'34B',c:'@clock',al:1},{t:'data',x:60,y:68,w:360,d:'date',fn:'14R',c:'@date',al:1},{t:'line',x:40,y:100,x2:440,y2:100,bw:1,c:'@sep'},{t:'data',x:24,y:116,w:432,d:'station',fn:'22B',c:'@station',al:0},{t:'data',x:24,y:152,w:432,d:'nowplaying',fn:'16R',c:'@title',al:0},{t:'rect',x:24,y:210,w:200,h:84,r:12,f:'#0f1d38',b:'#19b8ff',bw:1},{t:'data',x:34,y:222,w:180,d:'temp',fn:'22B',c:'@temp',al:0},{t:'data',x:34,y:256,w:180,d:'city',fn:'14R',c:'@city',al:0},{t:'data',x:250,y:222,w:206,d:'codec',fn:'12R',c:'@kbps',al:2},{t:'data',x:250,y:250,w:206,d:'vol',fn:'18B',c:'@voltxt',al:2}].map(e=>Object.assign(e,{pg:CP})));CS=-1;cuAll()}
function cuBox(e){if(e.t=='seg')return[e.x,e.y,cuSegW(e),Math.max(16,Math.min(160,e.h||60))];if(e.t=='line')return[Math.min(e.x,e.x2),Math.min(e.y,e.y2),Math.abs(e.x2-e.x),Math.abs(e.y2-e.y)];if(e.t=='img')return[e.x,e.y,e.s||32,e.s||32];if(e.t=='icon')return[e.x,e.y,26,24];if(e.t=='wx')return[e.x,e.y,e.s||48,e.s||48];if(e.t=='vinyl'||e.t=='aclk'||e.t=='arc'||(e.t=='slogo'||e.t=='cover'))return[e.x,e.y,e.w,e.w];if(e.t=='rect'||e.t=='bar'||e.t=='photo'||e.t=='pic'||e.t=='eq'||e.t=='shape'||e.t=='frame'||e.t=='grad')return[e.x,e.y,e.w,e.h];const f=CFS[e.fn]||CFS['14R'];return[e.x,e.y,e.w,f.lh]}
function cuRR(x,X,Y,W,H,R){R=Math.max(0,Math.min(R,W/2,H/2));x.beginPath();x.moveTo(X+R,Y);x.arcTo(X+W,Y,X+W,Y+H,R);x.arcTo(X+W,Y+H,X,Y+H,R);x.arcTo(X,Y+H,X,Y,R);x.arcTo(X,Y,X+W,Y,R);x.closePath()}
function cuTxt(x,e,txt){const f=CFS[e.fn]||CFS['14R'];x.font=`${f.b?700:400} ${f.s}px ${f.ff||'Inter'},system-ui,sans-serif`;let t=String(txt);if(x.measureText(t).width>e.w){while(t.length>1&&x.measureText(t+'…').width>e.w)t=t.slice(0,-1);t+='…'}const w=x.measureText(t).width,px=e.al==1?e.x+(e.w-w)/2:e.al==2?e.x+e.w-w:e.x;if(e.gm&&e.g2){const g=x.createLinearGradient(px,0,px+Math.max(1,w),0);g.addColorStop(0,e.c||'#fff');g.addColorStop(1,e.g2);x.fillStyle=g}else x.fillStyle=e.c||'#fff';x.fillText(t,px,e.y+f.asc)}
function cuFG(x,e){if(!(e.gm>0&&e.g2))return e.f;return cuGMode(x,{x:e.x,y:e.y,w:e.w,h:e.h,c:e.f,f:e.g2},e.gm-1,false)}
function cuBC(e,t){const m=e.f||e.c||'#19b8ff',hi=e.g2||m;return t<.5?cuMix(e.c||'#19b8ff',m,t*2):cuMix(m,hi,(t-.5)*2)}
function cuBarDraw(x,e){const v=.6,st=e.bs||0,trk=e.b||'';x.save();
 if(st==0){if(trk){cuRR(x,e.x,e.y,e.w,e.h,e.r);x.fillStyle=trk;x.fill()}const fw=Math.max(e.r*2,e.w*v);x.save();cuRR(x,e.x,e.y,fw,e.h,e.r);x.clip();const g=x.createLinearGradient(e.x,0,e.x+e.w,0);g.addColorStop(0,cuBC(e,0));g.addColorStop(.5,cuBC(e,.5));g.addColorStop(1,cuBC(e,1));x.fillStyle=g;x.fillRect(e.x,e.y,fw,e.h);x.restore()}
 else if(st==1){const N=Math.max(6,Math.min(40,Math.floor(e.w/6))),sw=Math.max(3,Math.floor(e.w/N)),lit=Math.floor(v*N);for(let i=0;i<N;i++){if(i>=lit&&!trk)continue;x.fillStyle=i<lit?cuBC(e,i/Math.max(1,N-1)):trk;cuRR(x,e.x+i*sw,e.y,sw-2,e.h,1);x.fill()}}
 else if(st==2){const s=Math.min(e.w,e.h),R=s/2,cx=e.x+e.w/2,cy=e.y+e.h/2,th=e.bw>0?e.bw:Math.max(4,s/8),rc=R-th/2,n=54;x.lineWidth=th;for(let i=0;i<n;i++){const a0=(225+270*i/n-90)*Math.PI/180,a1=(225+270*(i+1)/n-90)*Math.PI/180+.02;if(i/n>v&&!trk)continue;x.strokeStyle=i/n<=v?cuBC(e,i/n):trk;x.beginPath();x.arc(cx,cy,rc,a0,a1);x.stroke()}}
 else if(st==3){const N=Math.max(4,Math.min(30,Math.floor(e.w/Math.max(6,e.h)))),dm=Math.max(3,Math.min(e.h,e.w/N-2)),lit=Math.floor(v*N);for(let i=0;i<N;i++){if(i>=lit&&!trk)continue;x.fillStyle=i<lit?cuBC(e,i/Math.max(1,N-1)):trk;x.beginPath();x.arc(e.x+i*(e.w/N)+dm/2+1,e.y+e.h/2,dm/2,0,7);x.fill()}}
 else if(st==4){const n=5,gp=3,bw=Math.max(3,(e.w-(n-1)*gp)/n);for(let i=0;i<n;i++){const hh=e.h*(i+1)/n;if(v*100<=i*20&&!trk)continue;x.fillStyle=v*100>i*20?cuBC(e,i/(n-1)):trk;cuRR(x,e.x+i*(bw+gp),e.y+e.h-hh,bw,hh,2);x.fill()}}
 else{const u=e.h/10,cy=e.y+e.h/2,cx=e.x+5.5*u;x.fillStyle=cuBC(e,0);cuRR(x,e.x+u,cy-1.2*u,2*u,2.4*u,1);x.fill();x.beginPath();x.moveTo(e.x+3*u,cy-1.2*u);x.lineTo(e.x+6*u,cy-3.4*u);x.lineTo(e.x+6*u,cy+3.4*u);x.lineTo(e.x+3*u,cy+1.2*u);x.closePath();x.fill();x.lineWidth=1.5*u;[10,40,70].forEach((t,i)=>{if(v*100<=t&&!trk)return;x.strokeStyle=v*100>t?cuBC(e,(i+1)/3):trk;x.beginPath();x.arc(cx,cy,3.4*u+i*2.1*u,-Math.PI/4,Math.PI/4);x.stroke()})}
 x.restore()}
const CMC=document.createElement('canvas').getContext('2d');
function cuIssues(){const out={},add=(i,m)=>(out[i]=out[i]||[]).push(m);
 CU.el.forEach((e,i)=>{if(!cuVis(e))return;const b=cuBox(e);
  if(e.t!='line'&&(b[0]<0||b[1]<0||b[0]+b[2]>480||b[1]+b[3]>320))add(i,'Wychodzi poza ekran');
  if(e.t=='eq'&&e.h>160)add(i,'Korektor wyższy niż 160 px');
  if(e.t=='aclk'&&e.w>240)add(i,'Zegar większy niż 240 px');
  if((e.t=='text'||e.t=='data')&&!e.mq&&!(FBX(e)&&e.fbm)){const f=CFS[e.fn]||CFS['14R']||{s:14};CMC.font=`${f.b?700:400} ${f.s}px ${f.ff||'Inter'},system-ui,sans-serif`;const tx=e.t=='data'?cuSmp(e):(e.s||'');if(CMC.measureText(String(tx)).width>e.w+1)add(i,'Tekst się nie mieści (poszerz pole albo włącz przewijanie)')}});
 const dyn=new Set(['data','eq','bar','wx','photo','aclk']),fill=e=>(e.t=='rect'&&e.f)||e.t=='grad'||(e.t=='shape'&&e.f)||e.t=='vinyl'||e.t=='pic';
 CU.el.forEach((a,i)=>{if(!cuVis(a)||!fill(a))return;const ba=cuBox(a);CU.el.forEach((c,j)=>{if(j>=i||!cuVis(c)||dyn.has(c.t))return;const bc=cuBox(c),w=Math.min(ba[0]+ba[2],bc[0]+bc[2])-Math.max(ba[0],bc[0]),h=Math.min(ba[1]+ba[3],bc[1]+bc[3])-Math.max(ba[1],bc[1]);if(w>0&&h>0&&w*h>=.6*Math.max(1,bc[2]*bc[3]))add(j,'Zasłania go element wyżej: '+cuLbl(a))})});
 return out}
const CIMG={},CCRP={};let CIMI=false;function cuImgInit(){if(CIMI)return;CIMI=true;ICC.forEach(i=>{if(i[3]){const im=new Image();im.onload=()=>{try{cuDraw()}catch(e){}};im.src=i[3];CIMG[i[0]]=im}})}
function cuCrop(key,cv){if(CCRP[key])return CCRP[key];const w=cv.width,h=cv.height,d=cv.getContext('2d').getImageData(0,0,w,h).data;let x0=w,y0=h,x1=-1,y1=-1;for(let y=0;y<h;y++)for(let q=0;q<w;q++)if(d[(y*w+q)*4+3]>12){if(q<x0)x0=q;if(q>x1)x1=q;if(y<y0)y0=y;if(y>y1)y1=y}return CCRP[key]=x1<x0?[0,0,w,h]:[x0,y0,x1-x0+1,y1-y0+1]}
const CGC={};function cuGlyphCv(name){if(CGC[name])return CGC[name];const c=document.createElement('canvas');c.width=c.height=170;const x=c.getContext('2d');x.font='120px "Noto Color Emoji","Segoe UI Emoji","Apple Color Emoji",system-ui,sans-serif';x.textBaseline='alphabetic';x.fillText(CGL[name]||'●',12,130);return CGC[name]=c}
function cuIconDraw(x,name,col,px,py,sz){cuImgInit();let src,bb;if(CIMG[name]){const im=CIMG[name];if(!im.complete||!im.naturalWidth)return;src=im;bb=[0,0,im.naturalWidth,im.naturalHeight]}else if(CMONO.has(name)){const mi=cuMask(name,col||'#fff');if(!mi)return;src=mi;bb=cuCrop('m'+name,mi)}else{src=cuGlyphCv(name);bb=cuCrop('g'+name,src)}
 const k=sz/Math.max(bb[2],bb[3]),dw=bb[2]*k,dh=bb[3]*k;x.drawImage(src,bb[0],bb[1],bb[2],bb[3],px+(sz-dw)/2,py+(sz-dh)/2,dw,dh)}
function cuMix(a,b,t){const p=s=>{s=(s||'#000000').replace('#','');if(s.length==3)s=s.split('').map(c=>c+c).join('');return[parseInt(s.slice(0,2),16)||0,parseInt(s.slice(2,4),16)||0,parseInt(s.slice(4,6),16)||0]},A=p(a),B=p(b||a);t=Math.max(0,Math.min(1,t));return'rgb('+A.map((v,i)=>Math.round(v+(B[i]-v)*t)).join(',')+')'}
function cuGMode(x,e,md,ring){const c1=e.c||'#19b8ff',c2=e.f||c1;let g;if(md==0||md==2)g=x.createLinearGradient(e.x,0,e.x+e.w,0);else if(md==1||md==3)g=x.createLinearGradient(0,e.y,0,e.y+e.h);else if(md==4)g=x.createLinearGradient(e.x,e.y,e.x+e.w,e.y+e.h);else if(ring&&x.createConicGradient){g=x.createConicGradient(0,e.x+e.w/2,e.y+e.h/2);g.addColorStop(0,c1);g.addColorStop(.5,c2);g.addColorStop(1,c1);return g}else g=x.createRadialGradient(e.x+e.w/2,e.y+e.h/2,0,e.x+e.w/2,e.y+e.h/2,Math.max(e.w,e.h)/2);if(md==2||md==3){g.addColorStop(0,c1);g.addColorStop(.499,c1);g.addColorStop(.501,c2);g.addColorStop(1,c2)}else{g.addColorStop(0,c1);g.addColorStop(1,c2)}return g}
function cuNewDraw(x,e){const t=e.t;if(t=='frame'||t=='grad'){const bw=Math.max(1,e.bw||1),r=Math.min(e.r||0,e.w/2,e.h/2),md=e.md||0;x.save();if(e.rot){const cx=e.x+e.w/2,cy=e.y+e.h/2;x.translate(cx,cy);x.rotate(e.rot*Math.PI/180);x.translate(-cx,-cy)}if(t=='frame'&&e.gl>0){x.shadowColor=e.c||'#19b8ff';x.shadowBlur=e.gl*2}x.fillStyle=cuGMode(x,e,md,t=='frame');cuRR(x,e.x,e.y,e.w,e.h,r);if(t=='frame'){cuRR2(x,e.x+bw,e.y+bw,e.w-2*bw,e.h-2*bw,Math.max(0,r-bw));x.fill('evenodd')}else x.fill();x.restore();return true}
 if(t=='arc'){const R=Math.min(e.w,e.h)/2,th=Math.max(1,e.bw||1),rc=R-th/2,cx=e.x+e.w/2,cy=e.y+e.h/2;let a1=(e.a1||0)+(e.rot||0),sp=(e.a2||0)-(e.a1||0);if(sp<=0)sp+=360;if(sp<=0)sp=360;const n=Math.max(2,Math.ceil(sp/2));x.save();x.lineWidth=th;x.lineCap='butt';for(let i=0;i<n;i++){const s0=a1+sp*i/n,s1=a1+sp*(i+1)/n+.6;x.strokeStyle=cuMix(e.c,e.f||e.c,(i+.5)/n);x.beginPath();x.arc(cx,cy,rc,(s0-90)*Math.PI/180,(s1-90)*Math.PI/180);x.stroke()}x.restore();return true}
 if(t=='vinyl'){const R=Math.min(e.w,e.h)/2,cx=e.x+e.w/2,cy=e.y+e.h/2,d=e.c||'#101010';x.save();x.fillStyle=d;x.beginPath();x.arc(cx,cy,R,0,7);x.fill();x.strokeStyle='rgba(255,255,255,.1)';x.lineWidth=1;for(let r=R*.4;r<R*.96;r+=3){x.beginPath();x.arc(cx,cy,r,0,7);x.stroke()}x.strokeStyle=cuMix(d,e.b||'#5a6f90',.35);x.lineWidth=R*.52;for(const a of[[300,340],[120,160]]){x.beginPath();x.arc(cx,cy,R*.68,a[0]*Math.PI/180,a[1]*Math.PI/180);x.stroke()}const lr=(e.lr||34)/100;x.fillStyle=e.f||'#ff9f1a';x.beginPath();x.arc(cx,cy,R*lr,0,7);x.fill();if(e.ic){const sz=R*lr*1.5;cuIconDraw(x,e.ic,e.g2||'#ffffff',cx-sz/2,cy-sz/2,sz)}else{x.fillStyle=cuBgc();x.beginPath();x.arc(cx,cy,Math.max(2,R*.045),0,7);x.fill()}x.restore();return true}
 if(t=='aclk'){const R=Math.min(e.w,e.h)/2,cx=e.x+R,cy=e.y+R,bw=e.bw||0,c=e.c||'#fff';x.save();if(e.b){x.fillStyle=e.b;x.beginPath();x.arc(cx,cy,R,0,7);x.fill()}if(bw>0){x.strokeStyle=c;x.lineWidth=bw;x.beginPath();x.arc(cx,cy,R-bw/2,0,7);x.stroke()}x.strokeStyle=c;x.lineCap='round';for(let i=0;i<12;i++){const a=i*Math.PI/6,big=i%3==0,r2=R-bw-3,r1=r2-R*(big?.16:.08);x.lineWidth=big?2.5:1.5;x.beginPath();x.moveTo(cx+Math.sin(a)*r1,cy-Math.cos(a)*r1);x.lineTo(cx+Math.sin(a)*r2,cy-Math.cos(a)*r2);x.stroke()}const d=new Date(),k=Math.max(1,R/70),ah=((d.getHours()%12)+d.getMinutes()/60)*Math.PI/6,am=(d.getMinutes()+d.getSeconds()/60)*Math.PI/30,as=d.getSeconds()*Math.PI/30,hand=(a,l,w,col)=>{x.strokeStyle=col;x.lineWidth=w;x.beginPath();x.moveTo(cx,cy);x.lineTo(cx+Math.sin(a)*R*l,cy-Math.cos(a)*R*l);x.stroke()};hand(ah,.5,4*k,c);hand(am,.75,3*k,c);const sc=e.f||c;if(e.sec!=0)hand(as,.85,1.5*k,sc);x.fillStyle=e.sec!=0?sc:c;x.beginPath();x.arc(cx,cy,3*k,0,7);x.fill();x.restore();return true}
 return false}
function cuRR2(x,X,Y,W,H,R){R=Math.max(0,Math.min(R,W/2,H/2));x.moveTo(X+R,Y);x.arcTo(X+W,Y,X+W,Y+H,R);x.arcTo(X+W,Y+H,X,Y+H,R);x.arcTo(X,Y+H,X,Y,R);x.arcTo(X,Y,X+W,Y,R);x.closePath()}
{const _l=cuLbl;cuLbl=function(e){const m={frame:'▢ Ramka z przejściem',grad:'▦ Gradient',arc:'◠ Łuk',vinyl:'💿 Winyl',aclk:'🕒 Zegar analogowy'}[e.t];return m?m+(e.pg?' · str.'+e.pg:''):_l(e)}}
function cuDraw(){const sv=CU.el;sv.forEach(cuKdSync);CU.el=sv.map((e,i)=>{const o=Object.assign({},e);['c','f','b','g2','fbc','fbg'].forEach(k=>{if(o[k]&&o[k][0]=='@')o[k]=TR(o[k])});if(FBX(e)&&(e.fbn||e.fbm))fbPrev(o,i==CS);return o});try{cuDraw0()}finally{CU.el=sv}cuKdHand();cuKdBoxDraw()}
function cuDraw0(){const c=$('#cuc'),x=c.getContext('2d');x.clearRect(0,0,480,320);x.fillStyle=cuBgc();x.fillRect(0,0,480,320);
 if(cuPhc()){const g=x.createLinearGradient(0,0,480,320);g.addColorStop(0,'#14203a');g.addColorStop(1,'#2a1a10');x.fillStyle=g;x.fillRect(0,0,480,320);x.fillStyle='rgba(255,255,255,.35)';x.font='11px system-ui';x.fillText('(tu będzie zdjęcie w tle)',8,314)}
 x.textBaseline='alphabetic';
 CU.el.forEach(e=>{if(e.pg&&e.pg!=CP)return;if(e.ta>0&&(e.t=='shape'||e.t=='grad')){x.globalAlpha=1-e.ta/100;const _r=cuNewDraw(x,e);x.globalAlpha=1;if(_r)return}else if(cuNewDraw(x,e))return;if(e.t=='rect'){const bw=e.b&&e.bw>0?e.bw:0;if(e.f){cuRR(x,e.x,e.y,e.w,e.h,e.r);x.globalAlpha=1-(e.ta||0)/100;x.fillStyle=cuFG(x,e);x.fill();x.globalAlpha=1}if(bw){cuRR(x,e.x+bw/2,e.y+bw/2,e.w-bw,e.h-bw,e.r-bw/2);x.lineWidth=bw;x.strokeStyle=e.b;x.stroke()}}
  else if(e.t=='seg'){x.save();cuSegDraw(x,e);x.restore()}
  else if((e.t=='slogo'||e.t=='cover')){const d=Math.max(8,e.w||70),r=Math.min(e.r||0,d/2);x.save();cuRR(x,e.x,e.y,d,d,r);x.fillStyle='rgba(25,184,255,.16)';x.fill();x.strokeStyle='#19b8ff';x.setLineDash([4,3]);x.lineWidth=1.5;x.stroke();x.setLineDash([]);x.fillStyle='#cfe9ff';x.textAlign='center';x.font='700 '+Math.max(9,Math.round(d/(e.t=='cover'?7:5)))+'px Inter,system-ui,sans-serif';x.fillText(e.t=='cover'?'OKŁADKA':'LOGO',e.x+d/2,e.y+d/2+Math.round(d/14));x.restore()}
  else if(e.t=='line'){x.beginPath();x.moveTo(e.x,e.y);x.lineTo(e.x2,e.y2);x.lineWidth=Math.max(1,e.bw);x.lineCap='round';if(e.f||e.g2){const g=x.createLinearGradient(e.x,e.y,e.x2,e.y2);g.addColorStop(0,cuBC(e,0));g.addColorStop(.5,cuBC(e,.5));g.addColorStop(1,cuBC(e,1));x.strokeStyle=g}else x.strokeStyle=e.c||'#fff';x.stroke()}
  else if(e.t=='text')cuTxt(x,e,e.s||'');else if(e.t=='icon'){x.fillStyle=e.c||'#fff';x.font='22px system-ui,sans-serif';x.fillText(CICG[e.ic]||'★',e.x,e.y+20)}else if(e.t=='bar')cuBarDraw(x,e);else if(e.t=='wx'){const z=e.s||48;x.font=Math.round(z*.83)+'px system-ui,sans-serif';x.fillStyle='#fff';x.fillText('⛅',e.x,e.y+z*.8)}else if(e.t=='img'){cuIconDraw(x,e.ic,e.c,e.x,e.y,e.s||32)}else if(e.t=='pic'){if(e.pk!=null){const P=shapePts(e.pk);x.beginPath();P.forEach((q,i)=>{const px=e.x+q[0]*(e.w-1),py=e.y+q[1]*(e.h-1);i?x.lineTo(px,py):x.moveTo(px,py)});x.closePath()}else cuRR(x,e.x,e.y,e.w,e.h,e.r);x.save();x.clip();const pid=cuPid(e),im=PICC[pid];if(im&&im.complete&&im.naturalWidth){const k=Math.max(e.w/im.naturalWidth,e.h/im.naturalHeight)*(e.zm||100)/100,dw=im.naturalWidth*k,dh=im.naturalHeight*k;x.drawImage(im,e.x+(e.w-dw)/2-(e.ox||0)/100*(dw-e.w)/2,e.y+(e.h-dh)/2-(e.oy||0)/100*(dh-e.h)/2,dw,dh);if(e.dm){x.fillStyle='rgba(0,0,0,'+e.dm/100+')';x.fillRect(e.x,e.y,e.w,e.h)}}else{x.fillStyle='#1a2a44';x.fillRect(e.x,e.y,e.w,e.h);x.fillStyle='rgba(255,255,255,.6)';x.font='13px system-ui';x.textAlign='center';x.fillText('🖼 wybierz zdjęcie',e.x+e.w/2,e.y+e.h/2);x.textAlign='left';if(!PICL[pid]){PICL[pid]=1;cuPicFetch(pid)}}x.restore()}else if(e.t=='photo'){cuRR(x,e.x,e.y,e.w,e.h,e.r);x.save();x.clip();const g=x.createLinearGradient(e.x,e.y,e.x+e.w,e.y+e.h);g.addColorStop(0,'#2b4a73');g.addColorStop(1,'#7a4a2a');x.fillStyle=g;x.fillRect(e.x,e.y,e.w,e.h);x.fillStyle='rgba(255,255,255,.55)';x.font=Math.max(14,Math.min(e.w,e.h)*.3)+'px system-ui,sans-serif';x.textAlign='center';x.fillText('📷',e.x+e.w/2,e.y+e.h/2+Math.min(e.w,e.h)*.1);x.textAlign='left';x.restore()}else if(e.t=='shape'){const P=shapePts(e.k||0);x.beginPath();P.forEach((p,i)=>{let px=e.x+p[0]*(e.w-1),py=e.y+p[1]*(e.h-1);if(e.rot){const a=e.rot*Math.PI/180,cx=e.x+(e.w-1)/2,cy=e.y+(e.h-1)/2,dx=px-cx,dy=py-cy;px=cx+dx*Math.cos(a)-dy*Math.sin(a);py=cy+dx*Math.sin(a)+dy*Math.cos(a)}i?x.lineTo(px,py):x.moveTo(px,py)});x.closePath();if(e.f){x.fillStyle=cuFG(x,e);x.fill()}if(e.b&&e.bw>0){x.lineWidth=e.bw;x.strokeStyle=e.b;x.lineJoin='round';x.stroke()}}
 if(e.t=='eq'){const nb=Math.max(4,Math.min(24,e.n||12)),st=e.st||0,gp=2,bw=Math.max(2,(e.w-(nb-1)*gp)/nb),hs=[.5,.8,.6,.95,.7,.4,.85,.55,.9,.65,.75,.45],G=t=>cuGrad(e,t);
  if(st<=1){for(let i=0;i<nb;i++){const hh=Math.round(e.h*hs[i%12]/5)*5;for(let j=0;j<hh/5;j++){x.fillStyle=G(j/Math.max(1,e.h/5-1));x.fillRect(e.x+i*(bw+gp),e.y+e.h-(j+1)*5+1,bw,4)}if(st==1){x.fillStyle=G(1);x.fillRect(e.x+i*(bw+gp),e.y+e.h-hh-8,bw,3)}}}
  else if(st==2){const mid=e.y+e.h/2;for(let i=0;i<nb;i++){const hh=Math.round(e.h/2*hs[i%12]/5)*5;for(let j=0;j<hh/5;j++){x.fillStyle=G(j/Math.max(1,e.h/10-1));x.fillRect(e.x+i*(bw+gp),mid-(j+1)*5,bw,4);x.fillRect(e.x+i*(bw+gp),mid+j*5+1,bw,4)}}}
  else if(st==3){const d=Math.max(3,Math.min(bw,6));for(let i=0;i<nb;i++){const hh=Math.round(e.h*hs[i%12]/5)*5;for(let j=0;j<hh/5;j++){x.fillStyle=G(j/Math.max(1,e.h/5-1));x.beginPath();x.arc(e.x+i*(bw+gp)+bw/2,e.y+e.h-(j+1)*5+1+d/2,d/2,0,7);x.fill()}}}
  else if(st==4){for(let i=0;i<nb;i++){const hp=Math.round(e.h*hs[i%12]),bx=e.x+(nb>1?i*(e.w-2)/(nb-1):0);const g=x.createLinearGradient(0,e.y+e.h,0,e.y+e.h-hp);g.addColorStop(0,G(0));g.addColorStop(1,G(hp/e.h));x.fillStyle=g;x.fillRect(bx,e.y+e.h-hp,2,hp)}}
  else if(st==5){for(let px=0;px<e.w;px++){const f=px*(nb-1)/Math.max(1,e.w-1),i0=Math.floor(f),i1=Math.min(nb-1,i0+1),fr=f-i0,l=hs[i0%12]*(1-fr)+hs[i1%12]*fr,hp=Math.round(l*e.h);const g=x.createLinearGradient(0,e.y+e.h,0,e.y+e.h-hp);g.addColorStop(0,G(0));g.addColorStop(1,G(hp/e.h));x.fillStyle=g;x.fillRect(e.x+px,e.y+e.h-hp,1,hp)}}
  else if(st==6){const cx=e.x+e.w/2,cy=e.y+e.h/2,rm=Math.min(e.w,e.h)/2-1,r0=rm*.33;x.lineWidth=3;x.lineCap='round';for(let i=0;i<nb;i++){const l=hs[i%12],a=Math.PI*2*i/nb-Math.PI/2,len=r0+(rm-r0)*l;x.strokeStyle=G(l);x.beginPath();x.moveTo(cx+Math.cos(a)*r0,cy+Math.sin(a)*r0);x.lineTo(cx+Math.cos(a)*len,cy+Math.sin(a)*len);x.stroke()}}
  else if(st==7){const cell=6,rows=Math.max(2,Math.floor(e.h/cell)),cw=Math.max(cell,e.w/nb);for(let i=0;i<nb;i++){const lit=Math.round(hs[i%12]*rows);for(let j=0;j<rows;j++){x.globalAlpha=j<lit?1:.14;x.fillStyle=G(j/Math.max(1,rows-1));cuRR(x,e.x+i*cw+(cw-cell+2)/2,e.y+e.h-(j+1)*cell+1,cell-2,cell-2,1.5);x.fill()}}x.globalAlpha=1}
  else if(st==8){for(let i=0;i<nb;i++){const hp=Math.round(e.h*hs[i%12]),bx=e.x+i*(bw+gp);if(hp<2)continue;const g=x.createLinearGradient(0,e.y+e.h,0,e.y+e.h-hp);g.addColorStop(0,G(0));g.addColorStop(1,G(hp/e.h));x.fillStyle=g;x.fillRect(bx,e.y+e.h-hp+bw/2,bw,hp-bw/2);x.fillStyle=G(hp/e.h);x.beginPath();x.arc(bx+bw/2,e.y+e.h-hp+bw/2,bw/2,0,7);x.fill()}}
  else if(st==9){const cx=e.x+e.w/2,cy=e.y+e.h/2,rm=Math.min(e.w,e.h)/2-2;x.lineWidth=2;for(let i=0;i<nb;i++){const l=hs[i%12];x.strokeStyle=G(l);x.beginPath();x.arc(cx,cy,Math.max(2,rm*(i+1)/nb*(.65+.35*l)),0,7);x.stroke()}}}});
 CU.el.forEach(e=>{if(e.t=='data'&&(!e.pg||e.pg==CP))cuTxt(x,e,cuSmp(e))});
 if(!window.CNOOV){const iss=cuIssues();x.save();x.setLineDash([3,3]);x.lineWidth=1.5;x.strokeStyle='#ff4d4d';for(const i in iss){const q=CU.el[i];if(!q||!cuVis(q))continue;const b=cuBox(q);if(q.t!='line')x.strokeRect(b[0]-1.5,b[1]-1.5,b[2]+3,b[3]+3)}x.strokeStyle='#19b8ff';CMS.forEach(j=>{const q=CU.el[j];if(q&&j!=CS&&cuVis(q)&&CMS.size>1){const b=cuBox(q);x.strokeRect(b[0]-.5,b[1]-.5,b[2]+1,b[3]+1)}});x.restore()}
 const e=window.CNOOV?null:CU.el[CS];if(e){const b=cuBox(e);x.save();x.setLineDash([4,3]);x.lineWidth=1;x.strokeStyle='#ff9f1a';if(e.t!='line')x.strokeRect(b[0]-.5,b[1]-.5,b[2]+1,b[3]+1);x.restore();x.fillStyle='#ff9f1a';const H=(px,py)=>x.fillRect(px-4,py-4,8,8);if(e.t=='line'){H(e.x,e.y);H(e.x2,e.y2)}else H(b[0]+b[2],b[1]+b[3])}}
const SHN=['▲ Trójkąt','◆ Romb','⬢ Sześciokąt','★ Gwiazda','♥ Serce','➤ Strzałka','⬭ Elipsa','◗ Półkole','▣ Ścięty prostokąt','⬟ Pięciokąt'];
const EQS=['Słupki','Słupki ze szczytami','Lustrzane','Kropki','Cienkie kreski','Fala','Okrągłe widmo','Matryca LED','Pełne zaokrąglone','Pierścienie'];
function shapePts(k){const P=[],PI2=Math.PI*2,A=(x,y)=>P.push([x,y]);
 if(k==0){A(.5,0);A(1,1);A(0,1)}else if(k==1){A(.5,0);A(1,.5);A(.5,1);A(0,.5)}else if(k==2){for(let i=0;i<6;i++){const a=PI2*i/6;A(Math.cos(a),Math.sin(a))}}
 else if(k==3){for(let i=0;i<10;i++){const a=PI2*i/10-Math.PI/2,r=(i&1)?.42:1;A(Math.cos(a)*r,Math.sin(a)*r)}}
 else if(k==4){for(let i=0;i<40;i++){const t=PI2*i/40,s=Math.sin(t);A(16*s*s*s,-(13*Math.cos(t)-5*Math.cos(2*t)-2*Math.cos(3*t)-Math.cos(4*t)))}}
 else if(k==5){A(0,.3);A(.6,.3);A(.6,0);A(1,.5);A(.6,1);A(.6,.7);A(0,.7)}else if(k==6){for(let i=0;i<48;i++){const a=PI2*i/48;A(Math.cos(a),Math.sin(a))}}
 else if(k==7){for(let i=0;i<=24;i++){const a=Math.PI+Math.PI*i/24;A(Math.cos(a),Math.sin(a))}}
 else if(k==8){A(.15,0);A(.85,0);A(1,.15);A(1,.85);A(.85,1);A(.15,1);A(0,.85);A(0,.15)}else{for(let i=0;i<5;i++){const a=PI2*i/5-Math.PI/2;A(Math.cos(a),Math.sin(a))}}
 const xs=P.map(p=>p[0]),ys=P.map(p=>p[1]),x0=Math.min(...xs),x1=Math.max(...xs),y0=Math.min(...ys),y1=Math.max(...ys),dx=Math.max(1e-6,x1-x0),dy=Math.max(1e-6,y1-y0);return P.map(p=>[(p[0]-x0)/dx,(p[1]-y0)/dy])}
function cuLbl(e){if(e.t=='slogo')return '🏷 Logo stacji';if(e.t=='cover')return '💿 Okładka albumu';if(e.t=='seg')return '🔢 Zegar cyfrowy';return e.t=='shape'?(SHN[e.k]||'⬟ Kształt'):e.t=='rect'?(e.w==e.h&&e.r>=e.w/2?'● Koło':'▭ Prostokąt'):e.t=='line'?'╱ Linia':e.t=='img'?'🖼 Ikona: '+((ICC.concat(ICM).find(i=>i[0]==e.ic)||[0,e.ic])[1])+(e.pg?' · str.'+e.pg:''):e.t=='pic'?(e.bgp?'🖼 Tło-zdjęcie tej strony':'🖼 Własne zdjęcie'+(e.ids&&e.ids.length>1?' ('+e.ids.length+')':'')):e.t=='photo'?'🏠 Zdjęcia strony głównej':e.t=='eq'?'📊 Korektor':e.t=='icon'?'★ Ikona: '+(CICO[e.ic]||e.ic):e.t=='bar'?'▬ Pasek: '+(CBR[e.src]||e.src):e.t=='wx'?'⛅ Ikona pogody':e.t=='text'?'T '+(e.s||'(pusty)'):'◈ '+((CD[e.d]||['?'])[0])}
const cuVis=e=>(!e.pg||e.pg==CP);
function cuList(){const ix=CU.el.map((e,i)=>i).filter(i=>cuVis(CU.el[i])),iss=cuIssues();{const c=$('#cucnt');if(c)c.textContent=ix.length}$('#culist').innerHTML=(ix.length?ix.map(i=>{const e=CU.el[i],is=iss[i]||[];return `<div class="cuit${i==CS?' on':''}${CMS.has(i)&&CMS.size>1?' ms':''}" draggable=true ondragstart="cuDS(event,${i})" ondragover="event.preventDefault();this.classList.add('dgo')" ondragleave="this.classList.remove('dgo')" ondrop="cuDD(event,${i})" onclick="cuClk(event,${i})"><span class=gr title="Chwyć i przeciągnij, żeby zmienić kolejność warstw">☰</span><i class="hd ${is.length?'bad':'ok'}" title="${esc(is.join('\n')||'W porządku')}"></i><b>${esc(cuLbl(e))}</b><small class=cxy>${e.x!=null?(e.x|0)+', '+(e.y|0):''}</small>${is.length?`<small class=hm>${esc(is.join(' • '))}</small>`:''}<span style="flex:1"></span><button title="Niżej na liście (bliżej wierzchu)" onclick="event.stopPropagation();cuZ(${i},1)">↓</button><button title="Wyżej na liście (bliżej spodu)" onclick="event.stopPropagation();cuZ(${i},-1)">↑</button></div>`}).join(''):'<small style="color:var(--m)">Ta strona jest pusta. Dodaj element przyciskami poniżej albo wstaw szablon ekranu radia.</small>')+`<div style="color:var(--m);font-size:12px;margin-top:6px">Na tej stronie: <b style="color:${ix.length>=140?'#ff6b6b':'var(--t)'}">${ix.length}</b>/${CUMAX} · razem na wszystkich stronach: <b>${CU.el.length}</b> (radio trzyma w pamięci tylko jedną stronę) · przeciągnij ☰, żeby zmienić warstwy · Ctrl/Shift + klik zaznacza kilka (poruszają się razem)</div>`}
function cuClk(ev,i){if(ev.ctrlKey||ev.shiftKey){if(CS>=0)CMS.add(CS);if(CMS.has(i)&&CMS.size>1)CMS.delete(i);else CMS.add(i);CS=i;cuList();cuProp();cuDraw();return}CMS=cuGrpSet(i);cuSel(i)}
function cuDS(ev,i){ev.dataTransfer.setData('text/plain',String(i));ev.dataTransfer.effectAllowed='move'}
function cuDD(ev,j){ev.preventDefault();const f=+ev.dataTransfer.getData('text/plain');if(isNaN(f)||f==j||!CU.el[f]||!CU.el[j])return;cuPush();const m=CU.el.splice(f,1)[0];CU.el.splice(j,0,m);CS=j;CMS=new Set([j]);cuAll()}
function cuSel(i){CS=i;cuList();cuProp();cuDraw()}
function cuZ(i,d){let j=i+d;while(j>=0&&j<CU.el.length&&!cuVis(CU.el[j]))j+=d;if(j<0||j>=CU.el.length)return;cuPush();[CU.el[i],CU.el[j]]=[CU.el[j],CU.el[i]];CS=j;cuAll()}
function cuDel(){if(CS<0)return;cuPush();CU.el.splice(CS,1);CS=-1;cuAll()}
function cuDup(){if(CS<0||cuAtMax())return;cuPush();const e=JSON.parse(JSON.stringify(CU.el[CS]));e.x+=12;e.y+=12;delete e.g;if(e.t=='line'){e.x2+=12;e.y2+=12}CU.el.push(e);CS=CU.el.length-1;cuAll()}
function cuSetMin(k){const e=CU.el[CS];if(!e)return;const L=cuLim(e,k);if(L&&e[k]<L[0]){e[k]=L[0];if(e.t=='pic')cuKdPut(e);cuDraw()}cuProp()}
function cuLim(e,k){const t=e.t;if(k=='x')return[-480,480];if(k=='y')return[-320,320];if(k=='w')return[1,Math.min((t=='aclk'||t=='slogo')?240:480,480-Math.max(0,e.x||0))];if(k=='gl')return[0,10];if(k=='a1'||k=='a2')return[0,360];if(k=='rot')return[0,359];if(k=='lr')return[15,70];if(k=='zm')return[100,400];if(k=='ox'||k=='oy')return[-100,100];if(k=='h')return[1,Math.min(t=='eq'?160:320,320-Math.max(0,e.y||0))];if(k=='s')return t=='wx'?[16,140]:t=='img'?[12,200]:null;if(k=='n')return[4,24];if(k=='bw')return[0,20];if(k=='r')return[0,240];return null}
// ---- 2.114: kadrowanie aktualnego zdjęcia (kadr osobny dla każdego zdjęcia okna: e.kd={id:[powiększenie,x,y]}) ----
let CROPT=0,CROPD=false;
function cuKdInit(e){if(e.kd||!e.ids||e.ids.length<2)return;const q=[+e.zm||100,+e.ox||0,+e.oy||0];e.kd={};e.ids.forEach(id=>e.kd[id]=q.slice())}
function cuKdPut(e){if(!e.kd)return;e.kd[cuPid(e)]=[+e.zm||100,+e.ox||0,+e.oy||0];if(e.ids)Object.keys(e.kd).forEach(k=>{if(!e.ids.includes(+k))delete e.kd[k]})}
function cuKdSync(e){if(e.t!='pic'||!e.kd)return;const q=e.kd[cuPid(e)]||[100,0,0];e.zm=q[0];e.ox=q[1];e.oy=q[2]}
function cuKdFree(e){const im=PICC[cuPid(e)];if(!im||!im.naturalWidth)return null;const k=Math.max(e.w/im.naturalWidth,e.h/im.naturalHeight)*(+e.zm||100)/100;return[im.naturalWidth*k-e.w,im.naturalHeight*k-e.h]}
function cuKdMove(e,o,dx,dy){const f=cuKdFree(e);if(!f)return;const g=(v,d,r)=>r<1?0:Math.max(-100,Math.min(100,Math.round(v-d*200/r)));e.ox=g(o[0],dx,f[0]);e.oy=g(o[1],dy,f[1]);cuKdPut(e);CROPT=Date.now();cuDraw();
 const t=$('#cukdt');if(t)t.textContent=(Math.abs(dx)>6&&f[0]<1||Math.abs(dy)>6&&f[1]<1)?'W tę stronę zdjęcie nie ma zapasu – powiększ je kółkiem.':'Radio dostanie nowy kadr, gdy skończysz.'}
function cuKdZoom(e,d){cuPushDeb();cuKdInit(e);e.zm=Math.max(100,Math.min(400,(+e.zm||100)+d));cuKdPut(e);CROPT=Date.now();cuDraw();cuKdVals(e)}
function cuKdVals(e){document.querySelectorAll('#cuprop input[type=number]').forEach(i=>{const m=/cuSet\('(zm|ox|oy)'/.exec(i.getAttribute('oninput')||'');if(m)i.value=e[m[1]]??0})}
function cuKdDrag(c,ev,k){const e=CU.el[CS];if(!e||e.t!='pic')return;ev.preventDefault();cuPush();cuKdInit(e);const o=[+e.ox||0,+e.oy||0],x=ev.clientX,y=ev.clientY,pd=c.onpointermove,pu=c.onpointerup,pc=c.onpointercancel;CROPD=true;try{c.setPointerCapture(ev.pointerId)}catch(q){}
 c.onpointermove=m=>cuKdMove(e,o,(m.clientX-x)*k,(m.clientY-y)*k);c.onpointerup=c.onpointercancel=()=>{c.onpointermove=pd;c.onpointerup=pu;c.onpointercancel=pc;CROPD=false;CROPT=Date.now();cuKdVals(e);cuDraw()}}
function cuKdCan(e){return e&&e.t=='pic'&&!e.lock&&e.w>=50&&e.h>=50&&!(CMS.size>1)&&(!e.pg||e.pg==CP)&&PICC[cuPid(e)]}
function cuKdHand(){const e=CU.el[CS],c=$('#cuc');if(!c||CROPD||!cuKdCan(e))return;const x=c.getContext('2d'),a=e.x+e.w/2,b=e.y+e.h/2;x.save();x.beginPath();x.arc(a,b,16,0,7);x.fillStyle='rgba(5,12,30,.72)';x.fill();x.lineWidth=2;x.strokeStyle='#ff9f1a';x.stroke();x.font='17px system-ui';x.textAlign='center';x.textBaseline='middle';x.fillStyle='#fff';x.fillText('✋',a,b+1);x.restore()}
function cuKdGrab(c,ev,p){const e=CU.el[CS];if(!cuKdCan(e)||ev.ctrlKey||ev.shiftKey||Math.hypot(p[0]-e.x-e.w/2,p[1]-e.y-e.h/2)>18)return false;cuKdDrag(c,ev,480/c.getBoundingClientRect().width);return true}
function cuKdHtml(e){const L=(e.ids&&e.ids.length)?e.ids.length:1,v=Math.min(e.pv||0,L-1);setTimeout(cuKdBoxDraw,0);return `<div class=fbx><b>✋ Kadr aktualnego zdjęcia${L>1?' ('+(v+1)+' z '+L+')':''}</b><canvas id=cukd onpointerdown="cuKdDrag(this,event,CU.el[CS].w/this.getBoundingClientRect().width)" onwheel="event.preventDefault();event.stopPropagation();cuKdZoom(CU.el[CS],event.deltaY<0?5:-5)"></canvas><div class="r sg">${L>1?`<button onclick="cuPPv(${(v+L-1)%L})">◀ Poprzednie</button>`:''}<button onclick="cuKdZoom(CU.el[CS],-10)">−</button><button onclick="cuKdZoom(CU.el[CS],10)">＋</button>${L>1?`<button onclick="cuPPv(${(v+1)%L})">Następne ▶</button>`:''}</div><small id=cukdt style="color:var(--m)">Złap zdjęcie i przesuń. Kółko myszy powiększa.${L>1?' Zmienia się tylko to zdjęcie.':''}</small></div>`}
function cuKdBoxDraw(){const c=$('#cukd'),e=CU.el[CS];if(!c||!e||e.t!='pic')return;const s=Math.min(300/e.w,220/e.h),W=Math.round(e.w*s),H=Math.round(e.h*s);if(c.width!=W||c.height!=H){c.width=W;c.height=H}const x=c.getContext('2d'),im=PICC[cuPid(e)];x.fillStyle='#000';x.fillRect(0,0,W,H);if(!im||!im.naturalWidth)return;
 x.save();x.scale(s,s);const k=Math.max(e.w/im.naturalWidth,e.h/im.naturalHeight)*(+e.zm||100)/100,dw=im.naturalWidth*k,dh=im.naturalHeight*k,ph=()=>{x.beginPath();if(e.pk!=null){shapePts(e.pk).forEach((q,i)=>{const a=q[0]*(e.w-1),b=q[1]*(e.h-1);i?x.lineTo(a,b):x.moveTo(a,b)});x.closePath()}else x.roundRect(0,0,e.w,e.h,Math.min(e.r||0,e.w/2,e.h/2))};
 const dr=()=>x.drawImage(im,(e.w-dw)/2-(e.ox||0)/100*(dw-e.w)/2,(e.h-dh)/2-(e.oy||0)/100*(dh-e.h)/2,dw,dh);x.globalAlpha=.35;dr();x.globalAlpha=1;ph();x.clip();dr();x.restore()}
function cuStep(k,d,ev){const e=CU.el[CS];if(!e)return;ev.preventDefault();const L=cuLim(e,k);let v=(+e[k]||0)+d*(ev.shiftKey?10:1);if(L)v=Math.max(L[0],Math.min(L[1],v));cuSet(k,v,1);cuProp()}
function cuRot(d){const e=CU.el[CS];if(!e)return;cuPush();e.rot=(((+e.rot||0)+d)%360+360)%360;cuDraw();cuProp()}
function cuGm(v){const e=CU.el[CS];if(!e)return;cuPush();e.gm=+v;if(e.gm&&!e.g2)e.g2='#ff9f1a';cuDraw();cuProp()}
function cuSet(k,v,num){const e=CU.el[CS];if(!e)return;cuPushDeb();const KD=e.t=='pic'&&(k=='zm'||k=='ox'||k=='oy');if(KD)cuKdInit(e);if((k=='d'||k=='s')&&e.t=='data'&&e.pre&&e.pre==fpDef(e.d,e.s)){const t=k=='d'?fpDef(v,v=='wclock'?'lon':''):fpDef(e.d,v);if(t&&v!='rem')e.pre=t;else delete e.pre}if(num){let x=+v||0;const L=cuLim(e,k);if(L&&x>L[1])x=L[1];if(L&&x<L[0]&&k!='w'&&k!='h')x=L[0];e[k]=x}else e[k]=v;if(KD){cuKdPut(e);CROPT=Date.now()}if(k=='d'&&v=='wxall'&&e.t=='data')e.mq=1;if(['x','y','w','h','s','x2','y2'].includes(k)){cuClamp(e)}if((e.t=='vinyl'||e.t=='aclk'||e.t=='arc'||(e.t=='slogo'||e.t=='cover'))&&(k=='w'||k=='h'))e.w=e.h=e[k];cuDraw();if(k=='s'||k=='d'||k=='ic'||k=='src')cuList();else cuLS()}
function cuTog(k,def){const e=CU.el[CS];cuPush();e[k]=e[k]?'':def;cuProp();cuDraw()}
function cuCircle(){const e=CU.el[CS];if(!e)return;cuPush();e.h=e.w;e.r=Math.round(e.w/2);cuAll()}
function cuThm(b,e){return;b.querySelectorAll('input[type=color][oninput^="cuSet("]').forEach(inp=>{const m=/cuSet\('(\w+)'/.exec(inp.getAttribute('oninput'));if(!m)return;const k=m[1],cur=e[k]||'';inp.value=TR(cur)||'#ffffff';const s=document.createElement('select');s.title='Kolor z motywu radia: zmienia się razem z kolorami w „Kolory radia”';s.style.cssText='max-width:120px;font-size:11px;padding:2px';let o='<option value="">stały</option>';CGR.forEach(g=>{o+='<optgroup label="'+g[0]+'">'+g[1].map(q=>'<option value="@'+q+'"'+(cur=='@'+q?' selected':'')+'>'+(CLN[q]||q)+'</option>').join('')+'</optgroup>'});s.innerHTML=o;s.onchange=()=>{if(s.value)cuSet(k,s.value);else cuSet(k,TR(e[k])||'#ffffff');cuProp()};inp.insertAdjacentElement('afterend',s)})}
const GMN=['brak (jeden kolor)','poziome','pionowe','pół na pół: lewo / prawo','pół na pół: góra / dół','ukośne','od środka'],BSN=['Pasek','Kreski','Łuk (zegar)','Kropki','Słupki rosnące','Głośnik z falami'];
function cuCo(e,k,l,def){return `<label class="pf pfc">${l}<span><input type=checkbox ${e[k]?'checked':''} onchange="cuTog('${k}','${def}')"> ${e[k]?`<input type=color value="${e[k]}" oninput="cuSet('${k}',this.value)">`:'brak'}</span></label>`}
function cuExtra(e,n,col){let h='';const t=e.t;
 if(t=='arc'||t=='shape'||t=='frame'||t=='grad')h+=n('rot','Obrót (°)')+`<label class=pf>Obróć<span class=stw><button onclick="cuRot(-15)" title="−15°">⟲ 15°</button><button onclick="cuRot(15)" title="+15°">⟳ 15°</button><button onclick="cuRot(-90)" title="−90°">⟲ 90°</button><button onclick="cuRot(90)" title="+90°">⟳ 90°</button></span></label>`;
 if((t=='rect'&&e.f)||(t=='shape'&&e.f)||t=='grad')h+=taRow(e);
 if((t=='rect'&&e.f)||(t=='shape'&&e.f))h+=`<label class=pf>Przejście wypełnienia<select onchange="cuGm(this.value)">${GMN.map((s,i)=>`<option value=${i}${(e.gm||0)==i?' selected':''}>${s}</option>`).join('')}</select></label>`+(e.gm?col('g2','Drugi kolor'):'');
 if(t=='vinyl'){h+=n('lr','Etykieta (%)')+`<label class=pf>Obrót płyty<select onchange="cuSet('sp',this.value,1)"><option value=0${e.sp?'':' selected'}>stoi</option><option value=1${e.sp?' selected':''}>kręci się</option></select></label><label class=pf>Ikona na etykiecie<select onchange="cuSet('ic',this.value);cuProp()"><option value="">brak (dziurka)</option>${ICC.concat(ICM).map(i=>`<option value="${i[0]}"${e.ic==i[0]?' selected':''}>${i[1]}</option>`).join('')}</select></label>`+(e.ic?col('g2','Kolor ikony'):'')}
 if(t=='bar')h+=`<label class=pf>Styl<select onchange="cuSet('bs',this.value,1)">${BSN.map((s,i)=>`<option value=${i}${(e.bs||0)==i?' selected':''}>${s}</option>`).join('')}</select></label>`+`<label class=pf>Pionowy<input type=checkbox ${e.vt?'checked':''} onchange="cuSet('vt',this.checked?1:0,1)"></label>`+cuCo(e,'f','Kolor 2 (środek)','#ffe14a')+cuCo(e,'g2','Kolor 3 (koniec)','#2ee86a')+cuCo(e,'b','Tło paska','#1c2a40')+(e.bs==2?n('bw','Grubość łuku'):'')+'<small style="color:var(--m);width:100%">Kolor płynnie przechodzi: początek → środek → koniec. Środek i koniec są opcjonalne. Tło paska domyślnie wyłączone (przezroczyste).</small>';
 if(t=='text'||t=='data')h+=txGrad(e,col);
 if(t=='text'||t=='data')h+=`<label class=pf>Za długi tekst<select onchange="cuSet('mq',this.value,1);cuList()"><option value=0${e.mq?'':' selected'}>przytnij „…”</option><option value=1${e.mq?' selected':''}>przewijaj</option></select></label>`;
 if(t=='pic')h+=n('zm','Przybliżenie (%)')+n('ox','Kadr ←→')+n('oy','Kadr ↑↓')+'<small style="color:var(--m);width:100%">Do radia trafia całe zdjęcie; kadr ustawiasz tu: przybliżenie 100–400 %, przesunięcie −100…100. Rozciągnij ramkę (np. panorama), żeby pokazać więcej zdjęcia.</small>'+cuKdHtml(e);
 return h}
function cuProp(){const b=$('#cuprop');const e=CU.el[CS];if(!e){b.innerHTML='<small style="color:var(--m)">Kliknij element na podglądzie albo na liście. Przeciągnij, żeby przesunąć; pomarańczowy kwadracik w rogu zmienia rozmiar (linia: oba końce). Strzałki na klawiaturze przesuwają o 1 px, Delete usuwa.</small><div style="color:var(--m);font-size:13px;margin-top:10px"><b>Jak układać warstwy</b><br>Elementy rysują się od góry listy do dołu: pierwszy na liście jest na spodzie, ostatni na wierzchu. Najpierw dodaj tło lub ramkę, potem napis na nią. Napis pod ramką: zaznacz go i kliknij „Na wierzch”. Tło na cały ekran: dodaj prostokąt, kliknij „Cały ekran” i „Na spód”. Pola z danymi, paski, korektor, zdjęcia i ikona pogody są na radiu zawsze na wierzchu. Podgląd w przeglądarce jest przybliżony (czcionki na radiu są inne).</div>';return}
 const n=(k,l,w)=>{const L=cuLim(e,k);return `<label class=pf>${({'X':'↔ X','Y':'↕ Y','X1':'↔ X1','Y1':'↕ Y1','X2':'↔ X2','Y2':'↕ Y2','Szer.':'⟷ Szerokość','Wys.':'⟺ Wysokość'})[l]||l}<span class=stw><button class=stp tabindex=-1 title="−1 (Shift: −10)" onclick="cuStep('${k}',-1,event)">‹</button><input type=number value="${e[k]??0}"${L?' min='+L[0]+' max='+L[1]:''} style="width:${w||50}px" oninput="cuSet('${k}',this.value,1)" onchange="cuSetMin('${k}')"><button class=stp tabindex=-1 title="+1 (Shift: +10)" onclick="cuStep('${k}',1,event)">›</button></span></label>`},
 col=(k,l)=>`<label class=pf>${l}<input type=color value="${e[k]||'#ffffff'}" oninput="cuSet('${k}',this.value)"></label>`,
 fnt=`<label class=pf>Czcionka<select onchange="cuSet('fn',this.value)">${Object.keys(CFS).map(k=>`<option value=${k}${e.fn==k?' selected':''}>${CFS[k].fam?CFS[k].fam+' '+CFS[k].s+' px':k.slice(0,-1)+' px '+(k.endsWith('B')?'pogrubiona':'zwykła')}</option>`).join('')}</select></label>`,
 al=`<label class=pf>Wyrównanie<select onchange="cuSet('al',this.value,1)"><option value=0${e.al==0?' selected':''}>do lewej</option><option value=1${e.al==1?' selected':''}>środek</option><option value=2${e.al==2?' selected':''}>do prawej</option></select></label>`;
 let h='<div class=f style="gap:0">';
 if(e.t=='rect')h+=n('x','X')+n('y','Y')+n('w','Szer.')+n('h','Wys.')+n('r','Zaokrąglenie')+n('bw','Ramka')+`<label class=pf>Wypełnienie<span><input type=checkbox ${e.f?'checked':''} onchange="cuTog('f','#102a43')"> ${e.f?`<input type=color value="${e.f}" oninput="cuSet('f',this.value)">`:'brak'}</span></label><label class=pf>Obrys<span><input type=checkbox ${e.b?'checked':''} onchange="cuTog('b','#19b8ff')"> ${e.b?`<input type=color value="${e.b}" oninput="cuSet('b',this.value)">`:'brak'}</span></label><button onclick=cuCircle()>● Zrób kołem</button>`;
 else if(e.t=='line')h+=n('x','X1')+n('y','Y1')+n('x2','X2')+n('y2','Y2')+n('bw','Grubość')+col('c','Kolor 1 (początek)')+cuCo(e,'f','Kolor 2 (środek)','#ffe14a')+cuCo(e,'g2','Kolor 3 (koniec)','#2ee86a');
 else if(e.t=='img')h+=n('x','X')+n('y','Y')+n('s','Rozmiar')+col('c','Kolor (ikony jednokolorowe)')+'<div style="width:100%;margin-top:4px"><small style="color:var(--m)">Ikony kolorowe</small><div class=icg>'+ICC.map(i=>`<button class="icb${e.ic==i[0]?' on':''}" title="${i[1]}" onclick="cuSet('ic','${i[0]}');cuProp()">${i[3]?`<img src="${i[3]}" style="width:26px;height:26px;object-fit:contain">`:i[2]}</button>`).join('')+'</div><small style="color:var(--m)">Ikony jednokolorowe (kolorujesz je sam)</small><div class=icg>'+ICM.map(i=>`<button class="icb${e.ic==i[0]?' on':''}" title="${i[1]}" onclick="cuSet('ic','${i[0]}');cuProp()"><i class=mk style="--m:url(${i[3]});background:${TR(e.c)||'#fff'}"></i></button>`).join('')+'</div></div>';
 else if(e.t=='photo')h+=n('x','X')+n('y','Y')+n('w','Szer.')+n('h','Wys.')+n('r','Zaokrąglenie')+'<div style="width:100%;margin-top:6px"><small style="color:var(--m)">Kształt</small><div class=f><button onclick="cuShape(0)">▢ Kwadrat</button><button onclick="cuShape(1)">▢ Zaokrąglony</button><button onclick="cuShape(2)">● Koło</button><button class="'+(e.alt?'pri':'')+'" onclick="cuShape(3)">🔁 Na przemian</button></div></div><div class=f style="width:100%;margin-top:6px"><button class=pri onclick="cuBack();subPick(\'ph\')" title="Przechodzi do zakładki Zdjęcia i tło – tam dodajesz i usuwasz te zdjęcia">🏠 Zarządzaj zdjęciami strony głównej</button></div><small style="color:var(--m);width:100%"><b>To są wspólne zdjęcia ekranu głównego</b> (te same na każdej stronie z tym elementem). Dla zdjęć tylko na jednej stronie użyj „🖼 Własne zdjęcie”. Pokazuje Twoje zdjęcia z „Zdjęcia i tło” (zmiana wg ustawionego czasu), dowolnej wielkości – zdjęcie samo dopasuje się do ramki (przytnie do jej proporcji). „Na przemian”: kwadrat i koło zmieniają się przy każdym zdjęciu. Uwaga: zdjęcia w radiu mają 160×160 px, więc na całym ekranie będą mniej ostre.</small>';
 else if(e.t=='pic')h+=n('x','X')+n('y','Y')+n('w','Szer.')+n('h','Wys.')+n('r','Zaokrąglenie')+'<div style="width:100%;margin-top:6px"><b style="font-size:12.5px">🖼 Własne zdjęcia tej strony</b> <small style="color:var(--m)">(osobny zestaw tylko dla tej strony, inne strony mają swoje; kliknij miniaturę, żeby ją zobaczyć w podglądzie)</small></div><div id=cupcnt style="width:100%;font-size:12.5px;color:var(--m)"></div><div id=cupset class=f style="gap:6px;flex-wrap:wrap;width:100%"></div><div id=cumem style="width:100%"></div><div class=f style="width:100%;gap:6px"><button class=pri onclick="cuPAdd(1)">➕ Dodaj zdjęcie</button><button onclick="cuPAdd(0)">🔄 Zamień wybrane</button><button onclick="cuPCopy()" title="Kopiuje zestaw zdjęć tego okna do okien ze zdjęciami na pozostałych stronach (zdjęcia nie zajmują więcej miejsca)">📋 Kopiuj zestaw na inne strony</button></div>'+(e.bgp?'<label class=pf style="width:100%">Przyciemnienie tapety <input type=range min=0 max=90 step=5 value="'+(e.dm||0)+'" oninput="cuDim(this.value)" style="width:100%"> <b id=cudmv>'+(e.dm||0)+'%</b></label>':'')+'<div class=f style="width:100%;gap:6px;font-size:12.5px">Zmiana zdjęcia co <select id=cupsec onchange="cuPSec(this.value)"><option value=0>nie zmieniaj (pierwsze)</option><option value=10>10 s</option><option value=30>30 s</option><option value=60>1 min</option><option value=120>2 min</option><option value=300>5 min</option><option value=900>15 min</option><option value=1800>30 min</option></select></div><input type=file id=cupf class=hide accept="image/*,.heic,.heif" onchange="cuPicUp(this.files[0],CPADD);this.value=\'\'"><div style="width:100%;margin-top:6px"><small style="color:var(--m)">Kształt</small><div class=f><button onclick="cuShape(0)">▢ Kwadrat</button><button onclick="cuShape(1)">▢ Zaokrąglony</button><button onclick="cuShape(2)">● Koło</button></div><label class=pf style="margin-top:4px">Wycinaj w kształcie<select onchange="cuPK(this.value)"><option value=-1'+(e.pk==null?' selected':'')+'>zwykła ramka</option>'+SHN.map((q,i)=>'<option value='+i+(e.pk===i?' selected':'')+'>'+q+'</option>').join('')+'</select></label></div><small style="color:var(--m);width:100%">Zdjęcie dowolnej wielkości trafia do radia w całości (do 480×320, w pełnej ostrości), a ramka je kadruje: przybliżenie i przesunięcie ustawiasz poniżej. Zdjęcia z galerii („Zdjęcie z galerii”) mają 160×160 px, dlatego na dużej powierzchni są mniej ostre; do dużych użyj „Własne zdjęcie”.</small>';
 else if(e.t=='shape')h+=n('x','X')+n('y','Y')+n('w','Szer.')+n('h','Wys.')+n('bw','Obrys')+`<label class=pf>Kształt<select onchange="cuSet('k',this.value,1);cuProp()">${SHN.map((s,i)=>`<option value=${i}${e.k==i?' selected':''}>${s}</option>`).join('')}</select></label><label class=pf>Wypełnienie<span><input type=checkbox ${e.f?'checked':''} onchange="cuTog('f','#102a43')"> ${e.f?`<input type=color value="${e.f}" oninput="cuSet('f',this.value)">`:'brak'}</span></label><label class=pf>Obrys<span><input type=checkbox ${e.b?'checked':''} onchange="cuTog('b','#ff9f1a')"> ${e.b?`<input type=color value="${e.b}" oninput="cuSet('b',this.value)">`:'brak'}</span></label>`;
 else if(e.t=='eq')h+=n('x','X')+n('y','Y')+n('w','Szer.')+n('h','Wys.')+n('n','Słupki')+`<label class=pf>Styl<select onchange="cuSet('st',this.value,1)">${EQS.map((s,i)=>`<option value=${i}${(e.st||0)==i?' selected':''}>${s}</option>`).join('')}</select></label>`+col('c','Kolor dołu')+`<label class=pf>Kolor środka<span><input type=checkbox ${e.f?'checked':''} onchange="cuTog('f','#ffe14a')"> ${e.f?`<input type=color value="${e.f}" oninput="cuSet('f',this.value)">`:'brak'}</span></label>`+col('b','Kolor góry')+'<small style="color:var(--m);width:100%">Kolory płynnie przechodzą od dołu do góry słupków (z kolorem środka: dół → środek → góra).</small>';

 else if(e.t=='frame'||e.t=='grad'){const MD=['Przejście poziome','Przejście pionowe','Pół na pół (lewo / prawo)','Pół na pół (góra / dół)','Przejście ukośne',e.t=='frame'?'Dookoła (kołowo)':'Od środka (kołowo)'];h+=n('x','X')+n('y','Y')+n('w','Szer.')+n('h','Wys.')+n('r','Zaokrąglenie')+(e.t=='frame'?n('bw','Grubość')+n('gl','Poświata'):'')+`<label class=pf>Przejście kolorów<select onchange="cuSet('md',this.value,1)">${MD.map((s,i)=>`<option value=${i}${(e.md||0)==i?' selected':''}>${s}</option>`).join('')}</select></label>`+col('c','Kolor 1')+col('f','Kolor 2')+'<small style="color:var(--m);width:100%">'+(e.t=='frame'?'Ramka dookoła zdjęcia, napisu albo czegokolwiek: ustaw ją na wierzchu i dopasuj rozmiar. „Pół na pół” daje ostrą granicę w połowie, pozostałe tryby – płynne przejście. Poświata (0–10 px) robi neonowy blask na zewnątrz.':'Wypełnienie z przejściem kolorów; użyj go jako tła panelu (wyślij „Na spód”).')+'</small>'}
 else if(e.t=='arc')h+=n('x','X')+n('y','Y')+n('w','Rozmiar')+n('bw','Grubość')+n('a1','Początek (°)')+n('a2','Koniec (°)')+col('c','Kolor 1')+col('f','Kolor 2')+'<small style="color:var(--m);width:100%">Kąty liczone od góry zgodnie z ruchem wskazówek (0° = góra, 90° = prawo, 180° = dół). Np. 225° → 135° to duży łuk jak zegar samochodowy, 270° → 90° to półokrąg od lewej do prawej górą. Kolor płynnie przechodzi wzdłuż łuku.</small>';
 else if(e.t=='vinyl')h+=n('x','X')+n('y','Y')+n('w','Rozmiar')+col('c','Płyta')+col('f','Etykieta')+col('b','Połysk');
 else if(e.t=='seg')h+=n('x','X')+n('y','Y')+n('h','Wysokość cyfr')+`<label class=pf>Sekundy<select onchange="cuSet('al',this.value,1)"><option value=0${e.al?'':' selected'}>ukryj (GG:MM)</option><option value=1${e.al?' selected':''}>pokazuj (GG:MM:SS)</option></select></label>`+col('c','Kolor cyfr')+cuCo(e,'b','Wygaszone segm.','#16212e')+'<small style="color:var(--m);width:100%">Zegar cyfrowy 24 h, tło przezroczyste. Wysokość cyfr 16–160 px; szerokość wylicza się sama. Czas bierze z radia (po synchronizacji).</small>';
 else if(e.t=='aclk')h+=n('x','X')+n('y','Y')+n('w','Rozmiar')+n('bw','Obwódka')+`<label class=pf>Sekundnik<select onchange="cuSet('sec',this.value,1)"><option value=1${e.sec!=0?' selected':''}>pokazuj</option><option value=0${e.sec==0?' selected':''}>ukryj</option></select></label>`+col('c','Wskazówki i podziałka')+col('f','Sekundnik')+cuCo(e,'b','Tło tarczy (opcjonalne)','#0b1a2b')+'<small style="color:var(--m);width:100%">Rozmiar do 240 px. Zegar bierze czas z radia (po synchronizacji).</small>';
 else if(e.t=='icon')h+=n('x','X')+n('y','Y')+`<label class=pf>Ikona<select onchange="cuSet('ic',this.value)">${Object.keys(CICO).map(k=>`<option value=${k}${e.ic==k?' selected':''}>${CICO[k]}</option>`).join('')}</select></label>`+col('c','Kolor');
 else if((e.t=='slogo'||e.t=='cover'))h+=n('x','X')+n('y','Y')+n('w','Rozmiar')+n('r','Zaokrąglenie')+'<div class=f style="width:100%;margin-top:4px"><button onclick="cuLR(0)">▢ Kwadrat</button><button onclick="cuLR(12)">▢ Zaokrąglony</button><button onclick="cuLR(-1)">● Koło</button></div><small style="color:var(--m);width:100%">'+(e.t=='cover'?'Pokazuje okładkę utworu, który teraz gra (szuka jej w internecie po wykonawcy i tytule, więc działa tylko gdy stacja podaje tytuły). Gdy okładki nie ma, pokazuje logo stacji. Tło jest przezroczyste. W podglądzie widać tylko ramkę.':'Pokazuje logo stacji, która teraz gra (zmienia się razem ze stacją). Tło jest przezroczyste. W podglądzie widać tylko ramkę „LOGO”; stacja bez logo = nic się nie rysuje. Logo wgrywasz w „Moje stacje”.')+'</small>';
 else if(e.t=='bar')h+=n('x','X')+n('y','Y')+n('w','Szer.')+n('h','Wys.')+n('r','Zaokrąglenie')+`<label class=pf>Pokazuje<select onchange="cuSet('src',this.value)">${Object.keys(CBR).map(k=>`<option value=${k}${e.src==k?' selected':''}>${CBR[k]}</option>`).join('')}</select></label>`+col('c','Kolor 1 (początek)');
 else if(e.t=='wx')h+=n('x','X')+n('y','Y')+n('s','Rozmiar')+`<label class=pf>Tło pod ikoną<select onchange="cuWxBg(this.value)"><option value=0>przezroczyste</option><option value=1${e.alt?' selected':''}>pełne, kolorowe</option></select></label>`+(e.alt?col('b','Kolor tła pod ikoną'):'')+'<small style="color:var(--m);width:100%">Ikona aktualnej pogody, rozmiar 16–140 px (przeciągnij pomarańczowy róg albo wpisz). Ustaw kolor tła taki jak tło pod nią.</small>';
 else if(e.t=='text')h+=`<label class=pf style="width:100%">Tekst<input value="${esc(e.s||'')}" style="width:100%" oninput="cuSet('s',this.value)"></label>`+n('x','X')+n('y','Y')+n('w','Szer.')+fnt+al+col('c','Kolor');
 else h+=`<label class=pf style="width:100%">Pole z danymi<select onchange="cuSet('d',this.value)">${cuDOpt(e)}</select></label>`+cuDEx(e)+cuPreBox(e)+n('x','X')+n('y','Y')+n('w','Szer.')+fnt+al+col('c','Kolor');
 h+=cuExtra(e,n,col);
 h+='</div><div class=f style="margin-top:8px"><button onclick=cuDup()>⧉ Duplikuj</button><button onclick=cuDel()>🗑 Usuń</button><button onclick=cuTop()>⤒ Na wierzch</button><button onclick=cuBot()>⤓ Na spód</button><button onclick=cuFull()>⛶ Cały ekran</button><button onclick=cuWide()>↔ Cała szerokość</button></div><div class=f style="margin-top:6px"><label style="margin:0;display:flex;gap:6px;align-items:center;color:var(--t)"><input type=checkbox '+(e.lock?'checked':'')+' onchange=cuLock()>🔒 zablokuj (nie przesuwa się)</label><label style="margin:0 0 0 14px;display:flex;gap:6px;align-items:center;color:var(--t)"><input type=checkbox '+(e.free?'checked':'')+' onchange=cuFree()>🔓 może wyjść poza ekran</label></div>'+cuPads(e);b.innerHTML=h;cuThm(b,e)}
(()=>{const c=$('#cuc');
 const P=ev=>{const r=c.getBoundingClientRect();return[(ev.clientX-r.left)*480/r.width,(ev.clientY-r.top)*320/r.height]};
 const hitH=(e,p)=>{if(e.t=='line'){if(Math.hypot(p[0]-e.x,p[1]-e.y)<10)return'p1';if(Math.hypot(p[0]-e.x2,p[1]-e.y2)<10)return'p2';return''}const b=cuBox(e);return Math.hypot(p[0]-(b[0]+b[2]),p[1]-(b[1]+b[3]))<10?'se':''};
 const hit=(e,p)=>{const b=cuBox(e);if(e.t=='line'){const dx=e.x2-e.x,dy=e.y2-e.y,l=dx*dx+dy*dy||1;let t=((p[0]-e.x)*dx+(p[1]-e.y)*dy)/l;t=Math.max(0,Math.min(1,t));return Math.hypot(p[0]-(e.x+t*dx),p[1]-(e.y+t*dy))<=Math.max(6,e.bw/2+3)}return p[0]>=b[0]&&p[0]<=b[0]+b[2]&&p[1]>=b[1]&&p[1]<=b[1]+b[3]};
 c.onpointerdown=ev=>{const p=P(ev);let m='';if(cuKdGrab(c,ev,p))return;if(CS>=0&&CU.el[CS]&&!CU.el[CS].lock&&(!CU.el[CS].pg||CU.el[CS].pg==CP))m=hitH(CU.el[CS],p);
  if(!m){let k=-1;for(let i=CU.el.length-1;i>=0;i--)if((!CU.el[i].pg||CU.el[i].pg==CP)&&hit(CU.el[i],p)){k=i;break}
   if(k>=0&&(ev.ctrlKey||ev.shiftKey)){if(CS>=0)CMS.add(CS);if(CMS.has(k)&&CMS.size>1)CMS.delete(k);else CMS.add(k);CS=k;cuList();cuProp();cuDraw();return}
   if(!(k>=0&&CMS.has(k)&&CMS.size>1))CMS=k>=0?cuGrpSet(k):new Set();
   CS=k;if(k>=0)m=CU.el[k].lock?'':'mv';cuList();cuProp();cuDraw();if(k<0){CDR={m:'box',p};CBOX=null;try{c.setPointerCapture(ev.pointerId)}catch(e){}document.activeElement&&document.activeElement.blur&&document.activeElement.blur();return}}
  if(m){CDR={m,p,o:JSON.stringify(CU.el[CS]),pushed:false};if(m=='mv'&&CMS.size>1&&CMS.has(CS)){CDR.os={};CMS.forEach(j=>{if(CU.el[j]&&!CU.el[j].lock)CDR.os[j]=JSON.stringify(CU.el[j])})}c.setPointerCapture(ev.pointerId)}};
 c.onpointermove=ev=>{if(!CDR)return;if(CDR.m=='box'){const q=P(ev);CBOX=[CDR.p[0],CDR.p[1],q[0],q[1]];cuDraw();return}const p=P(ev),dx=Math.round(p[0]-CDR.p[0]),dy=Math.round(p[1]-CDR.p[1]);if(!CDR.pushed){if(!dx&&!dy)return;CDR.pushed=true;CDIRTY=true;const cur=JSON.parse(JSON.stringify(CU));cur.el[CS]=JSON.parse(CDR.o);if(CDR.os)for(const j in CDR.os)cur.el[j]=JSON.parse(CDR.os[j]);CHI.push(JSON.stringify(cur));CRE=[]}
  const e=CU.el[CS],o=JSON.parse(CDR.o);
  if(CDR.m=='mv'){if(CDR.os){for(const j in CDR.os){const q=JSON.parse(CDR.os[j]),t=CU.el[j];t.x=q.x+dx;t.y=q.y+dy;if(t.t=='line'){t.x2=q.x2+dx;t.y2=q.y2+dy}}}else{e.x=o.x+dx;e.y=o.y+dy;if(e.t=='line'){e.x2=o.x2+dx;e.y2=o.y2+dy}}}
  else if(CDR.m=='se'){if(e.t=='seg'){e.h=Math.max(16,Math.min(160,(o.h||60)+dy))}else if(e.t=='img'){e.s=Math.max(12,Math.min(200,(o.s||32)+dx))}else if(e.t=='wx'){e.s=Math.max(16,Math.min(140,(o.s||48)+dx))}else if(e.t!='icon'){e.w=Math.max(4,Math.min(o.w+dx,480-Math.max(0,e.x)));if(e.t=='vinyl'||e.t=='aclk'||e.t=='arc'||(e.t=='slogo'||e.t=='cover')){if(e.t=='aclk'||(e.t=='slogo'||e.t=='cover'))e.w=Math.min(240,e.w);e.w=Math.min(e.w,320-Math.max(0,e.y));e.h=e.w}else if(e.t=='rect'||e.t=='bar'||e.t=='photo'||e.t=='pic'||e.t=='eq'||e.t=='shape'||e.t=='frame'||e.t=='grad')e.h=Math.max(4,Math.min(o.h+dy,(e.t=='eq'?160:320)-Math.max(0,e.y)))}}
  else if(CDR.m=='p1'){e.x=o.x+dx;e.y=o.y+dy}else if(CDR.m=='p2'){e.x2=o.x2+dx;e.y2=o.y2+dy}
  cuProp();cuDraw()};
 c.onpointerup=c.onpointercancel=()=>{if(CDR&&CDR.m=='box'&&CBOX){const x0=Math.min(CBOX[0],CBOX[2]),x1=Math.max(CBOX[0],CBOX[2]),y0=Math.min(CBOX[1],CBOX[3]),y1=Math.max(CBOX[1],CBOX[3]);if(x1-x0>4||y1-y0>4){const s=new Set();CU.el.forEach((e,i)=>{if(!cuVis(e))return;const b=cuBox(e);if(b[0]<x1&&b[0]+b[2]>x0&&b[1]<y1&&b[1]+b[3]>y0)cuGrpSet(i).forEach(j=>s.add(j))});CMS=s;CS=s.size?[...s][0]:-1;CBOX=null;CDR=null;cuList();cuProp();cuDraw();return}}CBOX=null;CDR=null}})();
document.addEventListener('keydown',ev=>{if(!$('#s3').classList.contains('cu')||/INPUT|SELECT|TEXTAREA/.test((document.activeElement||{}).tagName||''))return;const e=CU.el[CS];if(!e)return;
 if(ev.key=='Delete'||ev.key=='Backspace'){cuDel();ev.preventDefault();return}
 const d={ArrowLeft:[-1,0],ArrowRight:[1,0],ArrowUp:[0,-1],ArrowDown:[0,1]}[ev.key];if(!d)return;ev.preventDefault();cuPushDeb();(CMS.size>1&&CMS.has(CS)?[...CMS]:[CS]).forEach(j=>{const t=CU.el[j];if(!t||t.lock)return;t.x+=d[0];t.y+=d[1];if(t.t=='line'){t.x2+=d[0];t.y2+=d[1]}});cuProp();cuDraw()});

function cuTop(){if(CS<0)return;cuPush();const e=CU.el.splice(CS,1)[0];CU.el.push(e);CS=CU.el.length-1;cuAll()}
function cuBot(){if(CS<0)return;cuPush();const e=CU.el.splice(CS,1)[0];CU.el.unshift(e);CS=0;cuAll()}
function cuFull(){const e=CU.el[CS];if(!e)return;cuPush();e.x=0;if(e.t=='img'){e.y=0;e.s=200}else{e.y=0;if(e.t=='rect'||e.t=='photo'||e.t=='pic'||e.t=='eq'||e.t=='shape'){e.w=480;e.h=320}else if(e.w!==undefined)e.w=480}cuAll()}
function cuWide(){const e=CU.el[CS];if(!e)return;cuPush();e.x=0;if(e.t!='img'&&e.t!='icon'&&e.t!='wx'&&e.t!='line'&&e.w!==undefined)e.w=480;cuAll()}
function cuPg(v){const e=CU.el[CS];if(!e)return;cuPush();e.pg=+v||0;if(!cuHas(e.pg)&&e.pg)CU.pages=e.pg;cuAll()}
function cuLock(){const e=CU.el[CS];if(!e)return;cuPush();e.lock=!e.lock;cuProp()}
function cuPn(){const b=$('#lvpn');if(!b)return;const n=Math.max(SCRS.n||1,CU.pages||1),on=SCRS.on?SCRS.p:0;b.innerHTML=`<button class="${on==0?'on':''}" onclick="showScr(0)" title="Ekran główny (standardowy)">Główny</button>`+cuPgL(n).map(p=>`<button class="${on==p?'on':''}" onclick="showScr(${p})" title="${cuPgNm(p)}">${p==CUWORK?'🛠':p}</button>`).join('')}
function cuPages(){const b=$('#cupg');if(!b)return;const n=CU.pages||1;b.innerHTML='<span style="color:var(--m)">Strona ekranu:</span>'+cuPgL(n).filter(p=>p!=CUWORK).map(p=>`<button class="${CP==p?'pri':''}" onclick="cuPgSet(${p})">${cuPgNm(p)}</button>`).join('')+(n<CULIVE?'<button onclick=cuPgAdd() title="Dodaj stronę">＋ strona</button>':'')+(n>1?'<button onclick=cuPgDel() title="Usuń ostatnią stronę">− ostatnia</button>':'')+`<button class="${CP==CUWORK?'pri':''}" style="margin-left:10px" onclick="cuPgSet(CUWORK)" title="Kreator układów: budujesz nowy układ bez ruszania stron radia. Gałka go nie pokazuje">🛠 Kreator</button>`+'<span style="flex:1"></span><button class=pri onclick=cuSave()>💾 Zapisz i pokaż na radiu</button>';const x=$('#cupgx');if(x)x.innerHTML='<button class=pri style="font-size:13px!important;padding:5px 12px!important" onclick=cuPgExp() title="Zapisuje na komputerze tylko stronę, którą teraz edytujesz (elementy, tło, kolory)">💾 Zapisz układ – '+(CP==CUWORK?'kreator':'strona '+CP)+'</button><button style="font-size:13px!important;padding:5px 12px!important" onclick=cuPgLoad() title="Wczytuje zapisany układ strony z komputera (zapyta, na którą stronę)">📂 Wczytaj</button>';const k=$('#cupgk');if(k){const ds=CP==CUWORK?'':'none';if(k.style.display!=ds){k.style.display=ds;setTimeout(cuFit,0)}const has=CU.el.some(e=>e.pg==CUWORK);k.innerHTML='<b>🛠 Kreator układów</b> – gałka go nie pokazuje. <b style="margin-left:12px;color:var(--t,#fff)">Wstaw na stronę:</b> '+Array.from({length:Math.min(CULIVE,n+1)},(_,i)=>i+1).map(p=>{const q=p<=n?cuPgEls(p).length:0;return `<button style="font-size:13px!important;padding:3px 12px!important;margin-left:4px" onclick="cuPgIns(${p})" title="${p>n?'Dodaje nową stronę '+p:q?'Strona '+p+' jest zajęta ('+q+' elem.) – zapytam przed zastąpieniem':'Strona '+p+' jest pusta'}"${has?'':' disabled'}>${p>n?'＋ '+p+' (nowa)':p+(q?'':' (pusta)')}</button>`}).join('')}}
function cuPgSet(p){CP=p;CS=-1;cuAll();showScr(p)}
const CTH={time:'clock',times:'clock',date:'date',dates:'date',day:'date',station:'station',artist:'artist',title:'title',nowplaying:'title',temp:'temp',city:'city',minmax:'info',hum:'info',wind:'info',vol:'voltxt',dbm:'dbm',codec:'kbps',buf:'buf',ptime:'ptime',fav:'counter'};
function cuThemeAll(){if(!confirm('Kolory pól z danymi, linii i obramowań prostokątów zostaną połączone z „Kolory radia”. Od tej pory zmiana koloru w motywie zmieni też ten ekran.\n\nMożesz to cofnąć przyciskiem „Cofnij”. Kontynuować?'))return;cuPush();let n=0;CU.el.forEach(e=>{if(e.t=='data'&&CTH[e.d]){e.c='@'+CTH[e.d];n++}else if(e.t=='line'){e.c='@sep';n++}else if(e.t=='rect'&&e.b){e.b='@frame';n++}});cuAll();toast('Połączono z motywem: '+n+' elementów')}
function cuPgAdd(){const n0=CU.pages||1;if(n0>=CULIVE)return;cuPush();if(n0<2)CU.el.forEach(e=>{if(!e.pg)e.pg=1});CU.pages=n0+1;CP=CU.pages;CS=-1;cuAll()}
function cuPgIns(t){const L=CU.el.filter(e=>e.pg==CUWORK);if(!L.length){toast('Kreator jest pusty – dodaj najpierw elementy');return}const n=CU.pages||1,had=t<=n?cuPgEls(t).length:0;if(had&&!confirm('Strona '+t+' ma '+had+' elementów. Zastąpić ją układem z kreatora (elementy, tło, kolory)?\n\nInne strony zostają bez zmian. Możesz to cofnąć przyciskiem „Cofnij”.'))return;
 cuPush();if(n<2)CU.el.forEach(e=>{if(!e.pg)e.pg=1});CU.el=CU.el.filter(e=>e.pg!=t);L.forEach(e=>{const c=JSON.parse(JSON.stringify(e));c.pg=t;if(c.g)c.g+='s'+t;CU.el.push(c)});
 CU.pbg=CU.pbg||[];CU.ptr=Array.isArray(CU.ptr)?CU.ptr:[];while(CU.ptr.length<10)CU.ptr.push(0);CU.pbg[t]=CU.pbg[CUWORK]||CU.bg||'#050c1e';if(t==1)CU.bg=CU.pbg[t];CU.ptr[t]=CU.ptr[CUWORK]||0;palN();if(CU.pal[CUWORK])CU.pal[t]=Object.assign({},CU.pal[CUWORK]);else delete CU.pal[t];
 CU.pages=Math.max(n,t);CP=t;CS=-1;CMS=new Set();cuAll();toast('Układ wstawiony na stronę '+t+'. Kliknij „Zapisz i pokaż na radiu”, żeby zapamiętać.')}
function cuPgDel(){const n=CU.pages||1;if(n<2||!confirm('Usunąć stronę '+n+' razem z jej elementami?'))return;cuPush();CU.el=CU.el.filter(e=>e.pg!=n);CU.pages=n-1==CUWORK?CULIVE:n-1;if(!cuHas(CP))CP=CU.pages;CS=-1;cuAll()}
const GA=[['','domyślnie'],['none','Nic'],['volup','Głośność +'],['voldn','Głośność −'],['stnn','Następna stacja'],['stnp','Poprzednia stacja'],['pgn','Następna strona'],['pgp','Poprzednia strona'],['mute','Wyciszenie włącz/wyłącz'],['wx','Pogoda 7 dni'],['info','Informacje o radiu'],['eq','Korektor'],['custtog','Przełącz ekran: własny ↔ standardowy']],
GN=['Obrót w lewo','Obrót w prawo','Kliknięcie','Wielokrotne kliknięcie','Przytrzymanie','Długie przytrzymanie'],
GK=[['v','Gałka głośności',['Głośność −','Głośność +','Wyciszenie','Nic','Pogoda 7 dni','Nic']],['s','Gałka stacji',['Poprzednia stacja','Następna stacja','Korektor','Nic','Informacje o radiu','Przełączenie ekranu']]];
function taRow(e){return `<label class=pf>Przezroczystość tła <b>${e.ta||0}%</b><input type=range min=0 max=100 step=5 value=${e.ta||0} oninput="cuSet('ta',+this.value,1);this.previousElementSibling.textContent=this.value+'%'"></label>`}
function txGrad(e,col){return `<label class=pf>Gradient napisu<select onchange="cuGm(this.value)"><option value=0${e.gm?'':' selected'}>brak (jeden kolor)</option><option value=1${e.gm?' selected':''}>przejście kolorów wzdłuż napisu</option></select></label>`+(e.gm?col('g2','Drugi kolor'):'')}
function cuPgLoad(){$('#cupgf').click()}
function cuGestInit(){if(CU.gest&&typeof CU.gest=='object')return;const g={},en=CU.enc||{},mp={next:'pgn',prev:'pgp',home:'pg1',none:'none'};[['v','e1'],['s','e2']].forEach(([k,e])=>{if(en[e+'t']=='page'){g[k+'0']='pgp';g[k+'1']='pgn'}if(en[e+'s'])g[k+'2']=mp[en[e+'s']]||'';if(en[e+'l'])g[k+'4']=mp[en[e+'l']]||''});CU.gest=g}
function cuOptFill(){const b=$('#cuopt');if(!b)return;cuGestInit();const G=CU.gest,num=(id,v,mn,mx,st,u)=>`<input type=number id="${id}" value="${v}" min=${mn} max=${mx} step=${st} style="width:62px" onchange=cuOpt()> ${u}`;
 const col=k=>`<div class=cgk><b>${k[1]}</b>`+GN.map((n,i)=>{let ex='';if(i==3)ex=' ×'+num('cg_'+k[0]+'n',G[k[0]+'n']||2,2,5,1,'kl.');if(i==4)ex=num('cg_'+k[0]+'t1',G[k[0]+'t1']||0.7,0.3,9,0.1,'s');if(i==5)ex=num('cg_'+k[0]+'t2',G[k[0]+'t2']||5,1,20,0.5,'s');return `<label class=pf>${n}<span class=f style="gap:6px;flex-wrap:nowrap"><select id="cg_${k[0]}${i}" onchange=cuOpt()>${GA.map(o=>`<option value="${o[0]}"${(G[k[0]+i]||'')==o[0]?' selected':''}>${o[0]?o[1]:'domyślnie: '+k[2][i]}</option>`).join('')}</select>${ex?'<span style="white-space:nowrap;color:var(--m);font-size:13px">'+ex+'</span>':''}</span></label>`}).join('')+'</div>';
 b.innerHTML='<div style="max-width:1000px"><div class=f style="justify-content:space-between"><b style="font-size:17px">⚙️ Przejścia i gałki</b><span class=f style="gap:8px"><button class=pri onclick=cuSave() style="font-size:14px!important;padding:4px 14px!important" title="Zapisuje cały własny ekran razem z ustawieniami gałek i pokazuje go na radiu">💾 Zapisz i pokaż na radiu</button><button class="nb" onclick=cuOptToggle() style="font-size:14px!important;padding:4px 12px!important">Zamknij ✕</button></span></div><small style="color:var(--m)">Ustawienia gałek działają dopiero po zapisaniu: kliknij „Zapisz i pokaż na radiu”.</small><div class=f style="margin-top:6px"><label class=pf>Przejście między stronami<select id=cutr onchange=cuOpt()><option value=none>brak</option><option value=down>wysuwanie z góry</option><option value=up>wysuwanie z dołu</option></select></label><label class=pf>Szybkość przewijanych napisów <input type=range id=cumq min=0 max=12 step=1 title="Gdy na stronie jest kilka długich napisów, przewijają się po kolei, jeden naraz" value="'+Math.round((80-(SET.mqMs||30))/5)+'" oninput=mqSet(this.value) style="width:160px"> <b id=cumqv>'+Math.round(1000/(SET.mqMs||30))+' px/s</b></label></div><div class=cgw>'+GK.map(col).join('')+'</div><small style="color:var(--m)">„Wielokrotne kliknięcie”: wybierasz, ile razy trzeba kliknąć (2–5); gdy jest przypisane, zwykłe kliknięcie działa z lekkim opóźnieniem (0,4 s). „Przytrzymanie”: działa po puszczeniu gałki, jeśli trzymasz co najmniej tyle sekund. „Długie przytrzymanie”: działa od razu po upływie podanego czasu. Zawsze musi istnieć sposób powrotu do ekranu standardowego – gdy go nie przypiszesz, zostaje 5 s przytrzymania gałki stacji. Ustawienia obowiązują tylko przy włączonym własnym ekranie.</small></div>';$('#cutr').value=CU.tr||'none'}
function mqSet(v){const ms=80-5*(+v);$('#cumqv').textContent=Math.round(1000/ms)+' px/s';SET.mqMs=ms;clearTimeout(window.mqT);window.mqT=setTimeout(()=>{fetch('/api/settings',{method:'POST',body:JSON.stringify({mqMs:ms})}).catch(()=>{})},300)}   // szybkosc napisow: ms na piksel, zapis z opoznieniem
function cuOpt(){cuPush();CU.tr=$('#cutr').value;CU.sr=true;const g={};GK.forEach(k=>{for(let i=0;i<6;i++){const v=$('#cg_'+k[0]+i).value;if(v)g[k[0]+i]=v}[['n',2,5,2],['t1',.3,9,.7],['t2',1,20,5]].forEach(([n,mn,mx,df])=>{const e=$('#cg_'+k[0]+n);if(!e)return;let v=parseFloat(e.value);if(!(v>=mn))v=df;v=Math.min(mx,v);if(n=='t2'&&v<=(g[k[0]+'t1']||.7))v=(g[k[0]+'t1']||.7)+.5;if(v!=df)g[k[0]+n]=v})});CU.gest=g;delete CU.enc}
let cuLP=null;function cuLoadData(){return cuLP||(cuLP=(async()=>{cuLoaded=true;try{const r=await fetch('/api/scr');const d=r.ok?await r.json():{};if(d&&Array.isArray(d.el)){CU=Object.assign(CUD(),d)}else{const l=localStorage.getItem('dncu');if(l)CU=JSON.parse(l)}}catch(e){}})())}
async function cuOpen(){await cuLoadData();cuAll();if(SCRS.has&&T==3&&cuHas(CP))showScr(CP)}
async function cuSave(){cuMeta();try{localStorage.setItem('dncu',JSON.stringify(CU))}catch(e){}try{const r=await fetch('/api/scr',{method:'POST',body:JSON.stringify(Object.assign({},CU,{cp:CP}))});toast(r.ok?(CU.on?'Zapisano – radio rysuje własny ekran':'Zapisano (własny ekran jest wyłączony – zaznacz „Używaj własnego ekranu”)'):'Radio nie przyjęło zapisu (za duży układ?)')}catch(e){toast('Brak połączenia z radiem')}}
function cuPgEls(p){const one=(CU.pages||1)<2;return CU.el.filter(e=>e.pg==p||(!e.pg&&one&&p==1))}
async function cuPgExp(){cuMeta();const p=CP,els=cuPgEls(p).map(e=>Object.assign({},e));let nm=prompt('Zapisujesz układ STRONY '+p+' ('+els.length+' elem.) na komputerze.\nNazwa motywu (np. DarkNeon motyw 1):','DarkNeon motyw');if(nm===null)return;nm=(nm||'motyw').replace(/[^\p{L}\p{N} ._-]/gu,'').trim()||'motyw';
 const o={app:'DarkNeon V2 by Haczek',type:'page',v:2,name:nm,page:p,date:new Date().toISOString(),el:els,bg:(CU.pbg&&CU.pbg[p])||CU.bg||'#050c1e',ph:(CU.pph&&CU.pph[p])?1:0,ptr:(CU.ptr&&CU.ptr[p])||0,pal:(CU.pal&&CU.pal[p])||null};
 const fn=(nm.startsWith('DarkNeon')?nm:'DarkNeon '+nm)+' - strona '+p+'.json',bl=new Blob([JSON.stringify(o,null,1)],{type:'application/json'});
 if(window.showSaveFilePicker&&!DNF.h){try{const h=await showSaveFilePicker({suggestedName:fn,id:'darkneon-motywy',startIn:'downloads',types:[{description:'Motyw strony DarkNeon',accept:{'application/json':['.json']}}]});const w=await h.createWritable();await w.write(bl);await w.close();toast('Zapisano stronę '+p+' jako „'+h.name+'”');return}catch(e){if(e&&e.name==='AbortError')return}}
 const a=document.createElement('a');a.download=fn;a.href=URL.createObjectURL(bl);document.body.appendChild(a);a.click();a.remove();if(!DNF.h)toast('Zapisano stronę '+p+' jako „'+fn+'” (w folderze Pobrane)')}
async function cuPgImp(f){if(!f)return;let d;try{d=JSON.parse(await f.text())}catch(e){d=null}if(!d||d.type!=='page'||!Array.isArray(d.el)){toast('To nie jest plik motywu strony (zapisz stronę przyciskiem „Zapisz stronę”)');return}
 const mx=Math.max(CUWORK,CU.pages||1);let t=prompt('Motyw „'+(d.name||'')+'” pochodzi ze strony '+d.page+'.\nNa którą stronę go wczytać? (1–5, 6 = kreator)\nZastąpi tylko tę jedną stronę.',String(d.page>=1&&d.page<=CULIVE?d.page:CP));if(t===null)return;t=Math.round(+t);if(!(t>=1&&t<=mx)){toast('Podaj numer strony od 1 do 5 albo 6 (kreator)');return}
 if(d.el.length>CUMAX){toast('Motyw ma za dużo elementów (limit '+CUMAX+')');return}
 const had=cuPgEls(t).length;if(had&&!confirm('Strona '+t+' ma '+had+' elementów. Zastąpić ją motywem (elementy, tło, kolory)?'))return;
 cuPush();const one=(CU.pages||1)<2;CU.el=CU.el.filter(e=>!(e.pg==t||(!e.pg&&one&&t==1)));
 d.el.forEach(e=>{const c=Object.assign({},e);c.pg=t;delete c.g;CU.el.push(c)});
 CU.pbg=CU.pbg||[];CU.pph=CU.pph||[];CU.ptr=Array.isArray(CU.ptr)?CU.ptr:[];while(CU.ptr.length<10)CU.ptr.push(0);CU.pbg[t]=d.bg||'#050c1e';CU.pph[t]=d.ph?1:0;CU.ptr[t]=d.ptr||0;
 if(d.pal){CU.pal=CU.pal||{};CU.pal[t]=d.pal}
 if(t!=CUWORK)CU.pages=Math.max(CU.pages||1,t);CP=t;CS=-1;cuAll();toast('Wczytano motyw na stronę '+t+'. Kliknij „Zapisz i pokaż na radiu”, żeby zapamiętać.')}
function cuExp(){cuMeta();const a=document.createElement('a');a.download='darkneon_ekran.json';a.href=URL.createObjectURL(new Blob([JSON.stringify(CU,null,1)],{type:'application/json'}));a.click()}
async function cuImp(f){if(!f)return;try{const d=JSON.parse(await f.text());if(!Array.isArray(d.el))throw 0;cuPush();CU=Object.assign(CUD(),d);CS=-1;cuAll()}catch(e){toast('To nie jest plik układu ekranu')}}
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

// ---- v24: zdjecia w srodku ekranu ----
SUBN.ph=['🖼','Zdjęcia i tło'];
let PH={ids:[],mode:0,sec:30,rand:false,sel:0,max:20},PM=null,PC={};
const _spPh=subPick;subPick=function(k){_spPh(k);if(k=='ph')phLoad()};
async function phLoad(){try{const r=await fetch('/api/photos');if(!r.ok)throw 0;PH=await r.json()}catch(e){return}phUi()}
function phUi(){$('#phmode').value=PH.mode;const s=$('#phsec');if(![...s.options].some(o=>o.value==PH.sec)){const o=document.createElement('option');o.value=PH.sec;o.textContent='co '+PH.sec+' s';s.appendChild(o)}s.value=PH.sec;$('#phrand').checked=!!PH.rand;$('#phcnt').textContent=PH.ids.length+' / '+PH.max;phGrid()}
function phChg(){PH.mode=+$('#phmode').value;PH.sec=+$('#phsec').value;PH.rand=$('#phrand').checked}
function phDraw(cv,b){const x=cv.getContext('2d'),S=160,u=new Uint16Array(b),im=x.createImageData(S,S);for(let i=0;i<S*S;i++){const v=u[i];im.data[i*4]=((v>>11)&31)*255/31;im.data[i*4+1]=((v>>5)&63)*255/63;im.data[i*4+2]=(v&31)*255/31;im.data[i*4+3]=255}x.putImageData(im,0,0)}
async function phThumb(id,cv){try{if(!PC[id]){const r=await fetch('/api/photo?id='+id+'&t='+Date.now());if(!r.ok)return;PC[id]=await r.arrayBuffer()}if(PC[id].byteLength==51200)phDraw(cv,PC[id])}catch(e){}}
function phGrid(){const g=$('#phgrid');g.innerHTML='';PH.ids.forEach((id,i)=>{const e=document.createElement('div');e.className='ph'+(PH.sec==0&&PH.sel==id?' fx':'');
 e.innerHTML='<canvas width=160 height=160></canvas><div><button title="Wcześniej" onclick="phMove('+i+',-1)">◀</button><button title="Stałe zdjęcie" onclick="phFix('+id+')">★</button><button title="Później" onclick="phMove('+i+',1)">▶</button><button title="Usuń" onclick="phDel('+id+')">✕</button></div>';g.appendChild(e);phThumb(id,e.querySelector('canvas'))});
 if(!PH.ids.length)g.innerHTML='<small style="color:var(--m)">Brak zdjęć. Dodaj pierwsze przyciskiem powyżej.</small>'}
async function phSave(quiet){phChg();try{const r=await fetch('/api/photos',{method:'POST',body:JSON.stringify({mode:PH.mode,sec:PH.sec,rand:PH.rand,sel:PH.sel,ids:PH.ids})});if(!r.ok)throw 0;if(!quiet)toast('Zapisano ✓')}catch(e){toast('Błąd zapisu');return}phLoad()}
function phMove(i,d){const j=i+d;if(j<0||j>=PH.ids.length)return;[PH.ids[i],PH.ids[j]]=[PH.ids[j],PH.ids[i]];phGrid();phSave(1)}
function phFix(id){PH.sel=id;PH.sec=0;$('#phsec').value=0;phGrid();phSave(1);toast('Stałe zdjęcie ustawione')}
async function phDel(id){if(!confirm('Usunąć to zdjęcie z radia?'))return;try{const r=await fetch('/api/photo/del?id='+id,{method:'POST'});if(!r.ok)throw 0;delete PC[id];toast('Usunięto')}catch(e){toast('Błąd usuwania')}phLoad()}
async function heicFix(f){if(!f)return f;const n=(f.name||'').toLowerCase();if(!(/\.hei[cf]$/.test(n)||/image\/hei[cf]/.test(f.type||'')))return f;
 try{toast('Zamieniam zdjęcie HEIC na JPG…');if(!window.heic2any)await new Promise((ok,er)=>{const q=document.createElement('script');q.src='https://cdn.jsdelivr.net/npm/heic2any@0.0.4/dist/heic2any.min.js';q.onload=ok;q.onerror=er;document.head.appendChild(q)});
  let r=await window.heic2any({blob:f,toType:'image/jpeg',quality:.92});if(Array.isArray(r))r=r[0];return new File([r],n.replace(/\.hei[cf]$/,'')+'.jpg',{type:'image/jpeg'})}catch(e){toast('Nie udało się zamienić HEIC (potrzebny internet). Zapisz zdjęcie jako JPG i spróbuj ponownie.');return null}}
async function phPick(f){f=await heicFix(f);if(!f)return;if(PH.ids.length>=PH.max){toast('Limit '+PH.max+' zdjęć – usuń któreś');return}try{const img=await createImageBitmap(f);PM={img,sc:1,ox:0,oy:0};$('#pms').value=100;$('#pmsv').textContent='100%';$('#pm').classList.remove('hide');pmDraw()}catch(e){toast('Nie można odczytać obrazu')}}
function pmClose(){$('#pm').classList.add('hide');PM=null}
function pmRender(c,S){const x=c.getContext('2d');x.fillStyle='#000';x.fillRect(0,0,S,S);const im=PM.img,k=Math.max(S/im.width,S/im.height)*PM.sc*(S/c.width),w=im.width*k,h=im.height*k;x.drawImage(im,(S-w)/2+PM.ox*S/240,(S-h)/2+PM.oy*S/240,w,h)}
function pmDraw(){if(!PM)return;const c=$('#pmc');pmRender(c,240);const x=c.getContext('2d');x.save();x.strokeStyle='#ff8800';x.lineWidth=2;x.setLineDash([6,5]);x.beginPath();x.arc(120,120,99,0,7);x.stroke();x.restore()}
async function pmApply(){if(!PM)return;const S=160,c=document.createElement('canvas');c.width=c.height=S;pmRender(c,S);const d=c.getContext('2d').getImageData(0,0,S,S).data,o=new Uint16Array(S*S);for(let i=0;i<S*S;i++){o[i]=((d[i*4]&0xF8)<<8)|((d[i*4+1]&0xFC)<<3)|(d[i*4+2]>>3)}
 const fd=new FormData();fd.append('f',new Blob([o.buffer]),'photo.bin');try{const r=await fetch('/api/photo',{method:'POST',body:fd});if(!r.ok)throw new Error(await r.text());toast('Zdjęcie dodane');pmClose();phLoad()}catch(e){toast('Błąd wysyłania: '+(e.message||''))}}
(()=>{const c=$('#pmc');let d=null;c.onpointerdown=e=>{if(!PM)return;d={x:e.clientX,y:e.clientY,ox:PM.ox,oy:PM.oy};c.setPointerCapture(e.pointerId)};c.onpointermove=e=>{if(!d)return;const k=240/c.getBoundingClientRect().width;PM.ox=d.ox+(e.clientX-d.x)*k;PM.oy=d.oy+(e.clientY-d.y)*k;pmDraw()};c.onpointerup=c.onpointercancel=()=>{d=null}})();

// ---- v24: przezroczystosc paneli ----
const _fillPo=fill;fill=function(){_fillPo.apply(this,arguments);povShow()};
async function povSet(v){v=+v;if(SCRS.on&&(SCRS.p||1)>=1){const pg=SCRS.p||1;try{const d=await(await fetch('/api/scr')).json();d.ptr=Array.isArray(d.ptr)?d.ptr:[];while(d.ptr.length<10)d.ptr.push(0);d.ptr[pg]=v;d.cp=pg;const r=await fetch('/api/scr?q=1',{method:'POST',body:JSON.stringify(d)});if(!r.ok)throw 0;CU.ptr=d.ptr;toast('Przezroczystość strony '+pg+': '+v+'%');setTimeout(()=>{if(typeof lvGet=='function')lvGet()},900)}catch(e){toast('Błąd zapisu')}return}
 try{const r=await fetch('/api/settings',{method:'POST',body:JSON.stringify({panTr:v})});if(!r.ok)throw 0;SET.panTr=v;toast('Przezroczystość: '+v+'%');if(typeof lvGet=='function')setTimeout(lvGet,900)}catch(e){toast('Błąd zapisu')}}
function povShow(){const sl=$('#pov');if(!sl)return;const cp=SCRS.on&&(SCRS.p||1)>=1,v=cp?((CU.ptr&&CU.ptr[SCRS.p||1])||0):(SET.panTr||0);sl.value=v;$('#povl').textContent=v+'%';const t=$('#povt');if(t)t.textContent=cp?'strona '+(SCRS.p||1):'ekran standardowy'}

const GPN=[0,-1,-1,1,2,3,4,5],PNN=['Zegar','Panel pogody','Panel „Teraz gra”','Dolne lewe pole','Środek – NA ŻYWO','Dolne prawe pole'];
function pnArr(){if(!Array.isArray(SET.pn)||SET.pn.length<18)SET.pn=[1,1,-1,1,1,-1,1,1,-1,1,1,-1,1,1,-1,1,1,-1];return SET.pn}
function pnIdx(){if(!LOD)return -1;const g=LSEL[0]=='g'?+LSEL.slice(1):EPAR[+LSEL.slice(1)];return GPN[g]}
(function(){let h='<option value=-1>ogólna (z Kolory radia)</option>';for(let i=0;i<=100;i+=10)h+=`<option value=${i}>${i}%</option>`;const e=$('#pnt2');if(e)e.innerHTML=h})();
function pnUi(){const i=pnIdx(),c=$('#pnc');if(!c)return;c.classList.toggle('hide',i<0);if(i<0)return;const a=pnArr();
 $('#pnt').textContent='Wygląd panelu: '+PNN[i];$('#pnpill').style.display=i==4?'flex':'none';$('#pnpm').value=String(SET.pillMode||0);$('#pnps').value=String(SET.pillShape||0);$('#pnfld').style.display=(i==3||i==5)?'flex':'none';if(i==3||i==5){const k=i==3?'bl':'br';$('#pnfm').value=String(SET[k+'Mode']||0);$('#pnft').value=SET[k+'Txt']||'';$('#pnft').style.display=(SET[k+'Mode']==6)?'':'none';$('#pnfbm').value=String(SET[k+'Fb']||0);$('#pnfbt').value=SET[k+'Ft']||'';$('#pnfbt').style.display=(SET[k+'Fb']==6)?'':'none';$('#pnfb').style.display=(SET[k+'Mode']==8)?'flex':'none';pnFx(k)}else $('#pnfb').style.display='none';$('#pnf').checked=!!a[i*3];$('#pnb').checked=!!a[i*3+1];$('#pnt2').value=String(a[i*3+2])}
const _liPn=linfo;linfo=function(){_liPn.apply(this,arguments);pnUi()};
let PNTM=null;
function pnSend(){clearTimeout(PNTM);PNTM=setTimeout(async()=>{try{const r=await fetch('/api/settings',{method:'POST',body:JSON.stringify({pn:pnArr()})});if(!r.ok)throw 0;if(typeof lvGet=='function')setTimeout(lvGet,900)}catch(e){toast('Błąd zapisu')}},300)}
function pnSet(){const i=pnIdx();if(i<0)return;const a=pnArr();a[i*3]=$('#pnf').checked?1:0;a[i*3+1]=$('#pnb').checked?1:0;a[i*3+2]=+$('#pnt2').value;pnSend()}
function pnRst(){const i=pnIdx();if(i<0)return;const a=pnArr();a[i*3]=1;a[i*3+1]=1;a[i*3+2]=-1;pnUi();pnSend()}
async function pillSet(v){try{const r=await fetch('/api/settings',{method:'POST',body:JSON.stringify({pillMode:+v})});if(!r.ok)throw 0;SET.pillMode=+v;if(typeof lvGet=='function')setTimeout(lvGet,900)}catch(e){toast('Błąd zapisu')}}
async function pillShapeSet(v){try{const r=await fetch('/api/settings',{method:'POST',body:JSON.stringify({pillShape:+v})});if(!r.ok)throw 0;SET.pillShape=+v;if(typeof lvGet=='function')setTimeout(lvGet,900)}catch(e){toast('Błąd zapisu')}}
// ---- 2.111: "Gdy brak przypomnienia pokaż" (1-3 pozycje, pełna lista danych) i "Jak pokazywać" – wspólne dla kreatora i dolnych pól ----
const FPD={time:'Godzina:',times:'Godzina:',date:'Data:',dates:'Data:',day:'Dziś jest:',daynum:'Dzień:',month:'Miesiąc:',year:'Rok:',ptime:'Gra od:',station:'Stacja:',artist:'Wykonawca:',title:'Tytuł:',nowplaying:'Teraz gra:',vol:'Głośność:',dbm:'Wi-Fi:',codec:'Format:',buf:'Bufor:',fav:'Ulubione:',stn:'Stacja nr:',stc:'Liczba stacji:',stnc:'Stacja:',wxall:'Pogoda:',temp:'Na dworze:',city:'Miejsce:',minmax:'Min / maks:',tmin:'Min:',tmax:'Maks:',hum:'Wilgotność:',wind:'Wiatr:',press:'Ciśnienie:',uv:'Promieniowanie:',rain:'Opady dziś:',rainp:'Szansa opadów:',sunrise:'Wschód:',sunset:'Zachód:',daylen:'Dzień trwa:',moon:'Księżyc:',moonpct:'Księżyc:',moonname:'Księżyc:',aqi:'Powietrze:',aqitxt:'Powietrze:',pm25:'Pył PM2.5:',gbppln:'Funt:',eurpln:'Euro:',usdpln:'Dolar:',gbpeur:'Funt:'};
const fpDef=(d,a)=>d=='wclock'?(WCT[a||'lon']||WCT.lon)[0]+':':FPD[d]||'',q_=t=>esc(t).replace(/"/g,'&quot;');
const SONG=d=>d=='artist'||d=='title'||d=='nowplaying',FBX=e=>e.t=='data'&&(e.d=='rem'||SONG(e.d));
const FBDEF=['time','temp','gbppln','sunrise'];let FBV=0,FBVI=-1;
function fbOpt(v){const o=(k,n)=>`<option value=${k}${v==k?' selected':''}>${n}</option>`;return '<optgroup label="Podstawowe">'+o('txt','Własny napis')+o('hol','Najbliższe święto')+'</optgroup>'+CDG.map(g=>{const L=g[1].filter(k=>k!='rem'&&!k.startsWith('col'));return L.length?`<optgroup label="${g[0].replace(' i przypomnienia','')}">`+L.map(k=>o(k,CD[k][0].replace(' (przewijany)',''))).join('')+'</optgroup>':''}).join('')}
function fbBox(o,fn,cu){const n=+o.fbn||0,m=+o.fbm||0,col=o.fbc&&(o.fbc[0]=='@'?TR(o.fbc):o.fbc);let h=cu?'<div class=fbx>':'';
 const sg=cu&&SONG(o.d);if(cu)h+=sg?`<b>🎵 Gdy brak utworu pokaż</b>`:`<b>🔔 Gdy brak przypomnienia pokaż</b>`;if(sg&&n)h+='<small style="color:var(--m)">Pokaże się ok. 5 s po zniknięciu utworu. Nazwa radia wysłana zamiast tytułu też liczy się jako brak utworu.</small>';
 if(cu||+SET[fbSide()+'Fb']==10)h+=`<div class="r sg"><span>Ile pozycji:</span>${(cu?[0,1,2,3,4]:[1,2,3,4]).map(i=>`<button class="${n==i?'pri':''}" onclick="${fn}('fbn',${i})">${i||'nic'}</button>`).join('')}</div>`;
 if(cu||+SET[fbSide()+'Fb']==10){for(let i=1;i<=n;i++){const d=o['fb'+i]||FBDEF[i-1],a=o['fa'+i]||'';h+=`<div class=r><b>${i}.</b><select onchange="${fn}('fb${i}',this.value)">${fbOpt(d)}</select>${d=='txt'?`<input type=text maxlength=24 placeholder="Twój napis (do 24 znaków)" value="${esc(a).replace(/"/g,'&quot;')}" onchange="${fn}('fa${i}',this.value)">`:d=='wclock'?`<select onchange="${fn}('fa${i}',this.value)">${Object.keys(WCT).map(k=>`<option value=${k}${(a||'lon')==k?' selected':''}>${WCT[k][0]}</option>`).join('')}</select>`:''}</div>`;if(d!='txt'&&d!='hol')h+=`<div class="r np"><span>Napis przed:</span><input type=text maxlength=24 placeholder="bez napisu" value="${q_(o['fp'+i]||'')}" onchange="${fn}('fp${i}',this.value.trim())"></div>`}
  if(n>1)h+=`<div class=r><span>Zmieniaj co</span><select onchange="${fn}('fbs',+this.value)">${[[5,'5 s'],[10,'10 s'],[30,'30 s'],[60,'1 min']].map(x=>`<option value=${x[0]}${(+o.fbs||10)==x[0]?' selected':''}>${x[1]}</option>`).join('')}</select></div>`;
  if(n)h+=`<div class=r><label style="margin:0;display:flex;flex-direction:row;gap:6px;align-items:center"><input type=checkbox ${o.fbc?'checked':''} onchange="${fn}('fbc',this.checked?'#8fd3ff':'')"> inny kolor niż ${sg?'utwór':'przypomnienie'}</label>${o.fbc?`<input type=color value="${col}" onchange="${fn}('fbc',this.value)"><label style="margin:0;display:flex;flex-direction:row;gap:6px;align-items:center"><input type=checkbox ${o.fbg?'checked':''} onchange="${fn}('fbg',this.checked?'#ff9f1a':'')"> przejście w</label>${o.fbg?`<input type=color value="${o.fbg[0]=='@'?TR(o.fbg):o.fbg}" onchange="${fn}('fbg',this.value)">`:''}`:''}</div>`}
 h+=`<div class=r><span>Jak pokazywać:</span><select onchange="${fn}('fbm',+this.value)">${[cu?'jak dotąd (wg „Za długi tekst”)':'jak dotąd','zapala się (bez przewijania)','płynnie (rozjaśnia się i gaśnie)','przewija się'].map((t,i)=>`<option value=${i}${m==i?' selected':''}>${t}</option>`).join('')}</select></div>`;
 if(m==1||m==2)h+='<small style="color:var(--m)">Tekst pojawia się w całości. Za długi radio najpierw zmniejszy, a potem pokaże w częściach. '+(sg?'':'Kilka przypomnień pokazuje się po kolei.')+'</small>';
 if(cu&&n)h+=`<div class="r sg"><span>Na podglądzie:</span>${[sg?'utwór':'przypomnienie'].concat([1,2,3,4].slice(0,n)).map((t,i)=>`<button class="${(FBVI==CS?FBV:0)==i?'pri':''}" onclick="FBV=${i};FBVI=CS;cuDraw();cuProp()">${t}</button>`).join('')}</div>`;
 return h+(cu?'</div>':'')}
function fbFill(o,k,v){if(/^fa[1234]$/.test(k)&&o['fb'+k[2]]=='wclock'&&o['fp'+k[2]]==fpDef('wclock',o[k]))o['fp'+k[2]]=fpDef('wclock',v);if(v===''||v===0)delete o[k];else o[k]=v;if(k=='fbn'){for(let i=1;i<=4;i++){if(i<=v){if(!o['fb'+i]){o['fb'+i]=FBDEF[i-1];o['fp'+i]=fpDef(FBDEF[i-1])}}else{delete o['fb'+i];delete o['fp'+i];delete o['fa'+i]}}if(v&&o.fbm===undefined)o.fbm=SONG(o.d)?0:1;if(!v){delete o.fbs;delete o.fbc;delete o.fbg}}if(k=='fbc'&&!v)delete o.fbg;if(/^fb[1234]$/.test(k)){if(v=='wclock')o['fa'+k[2]]='lon';else delete o['fa'+k[2]];const t=fpDef(v,'lon');if(t)o['fp'+k[2]]=t;else delete o['fp'+k[2]]}if(k=='fbm'&&v===0)o.fbm=0;return o}
function cuFb(k,v){const e=CU.el[CS];if(!e)return;cuSet('d',e.d);fbFill(e,k,v);if(k=='fbn'&&FBV>v)FBV=0;if(/^f[abp][1234]$/.test(k)){FBV=+k[2];FBVI=CS}cuDraw();cuProp()}
function fbSmp(e,i){const p=e['fp'+i]||'',t=fbSmp0(e,i);return p&&t&&e['fb'+i]!='txt'&&e['fb'+i]!='hol'?p+' '+t:t}
function fbSmp0(e,i){const d=e['fb'+i]||FBDEF[i-1],a=e['fa'+i]||'';return d=='txt'?a||'Twój napis':d=='hol'?'Za 5 dni: Good Friday':d=='wclock'?cuSmpX({d,s:a||'lon'}):CD[d]?CD[d][1]:''}
function fbPrev(o,sel){const v=sel&&FBVI==CS&&FBV<=(+o.fbn||0)?FBV:0;if(v){o._fv=v;if(o.fbc){o.c=o.fbc;o.gm=o.fbg?1:0;if(o.fbg)o.g2=o.fbg}}if(o.fbm==1||o.fbm==2){const t=String(v?fbSmp(o,v):cuSmp(o)),m=/^([PAM]?)(\d+)([RB]?)$/.exec(o.fn||'14R');if(m){const L=m[1]?[34,22,16]:[34,22,18,16,14,12],z=+m[2];for(const s of L){if(s>z||s*100<55*z)continue;const fn=m[1]+s+m[3],f=CFS[fn];if(!f)continue;o.y=e0(o,z,s);o.fn=fn;CMC.font=`${f.b?700:400} ${f.s}px ${f.ff||'Inter'},system-ui,sans-serif`;if(CMC.measureText(t).width<=o.w)break}}}return o}
function e0(o,z,s){if(o._y===undefined)o._y=o.y;return o._y+Math.round((z-s)*.62)}
function fbSide(){return pnIdx()==3?'bl':'br'}
function pnX(k){try{return JSON.parse(SET[k+'X']||'{}')||{}}catch(e){return{}}}
function pnFx(k){const b=$('#pnfx');if(b)b.innerHTML=fbBox(pnX(k),'pnFs',0)}
async function pnFs(f,v){const k=fbSide(),o=fbFill(pnX(k),f,v),s=JSON.stringify(o);try{const r=await fetch('/api/settings',{method:'POST',body:JSON.stringify({[k+'X']:s})});if(!r.ok)throw 0;SET[k+'X']=s;pnFx(k);if(typeof lvGet=='function')setTimeout(lvGet,900)}catch(e){toast('Błąd zapisu')}}
async function fldSet(){const i=pnIdx();if(i!=3&&i!=5)return;const k=i==3?'bl':'br',m=+$('#pnfm').value,t=$('#pnft').value,fb=+$('#pnfbm').value,ft=$('#pnfbt').value;const o={};o[k+'Mode']=m;o[k+'Txt']=t;o[k+'Fb']=fb;o[k+'Ft']=ft;
 try{const r=await fetch('/api/settings',{method:'POST',body:JSON.stringify(o)});if(!r.ok)throw 0;SET[k+'Mode']=m;SET[k+'Txt']=t;SET[k+'Fb']=fb;SET[k+'Ft']=ft;if(fb==10&&!pnX(k).fbn){pnFs('fbn',1);}$('#pnft').style.display=m==6?'':'none';$('#pnfbt').style.display=fb==6?'':'none';$('#pnfb').style.display=m==8?'flex':'none';pnFx(k);if(typeof lvGet=='function')setTimeout(lvGet,900)}catch(e){toast('Błąd zapisu')}}

async function bkObj(){const g=async u=>await(await fetch(u)).json();const ca=await g('/api/colors');const colors={};ca.forEach(c=>colors[c.k]=c.v);
 return {app:'DarkNeon V2 by Haczek',v:2,colors,layout:await g('/api/layout'),profiles:await g('/api/profiles'),layprofiles:await g('/api/layprofiles'),webui:await g('/api/webui'),scr:await g('/api/scr'),settings:{bright:SET.bright,stList:SET.stList!==false,panTr:SET.panTr||0,pillMode:SET.pillMode||0,pillShape:SET.pillShape||0,blMode:SET.blMode||0,brMode:SET.brMode||0,blTxt:SET.blTxt||'',brTxt:SET.brTxt||'',blFb:SET.blFb||0,brFb:SET.brFb||0,blFt:SET.blFt||'',brFt:SET.brFt||'',blX:SET.blX||'',brX:SET.brX||'',remDays:SET.remDays||7,pn:(Array.isArray(SET.pn)&&SET.pn.length>=18)?SET.pn:undefined},rem:await g('/api/rem')}}
async function fullSave(parts){const g=async u=>await(await fetch(u)).json();parts=parts||['st','ph','lk','rm'];const nm={st:'stacje',ph:'zdjecia',lk:'wyglad',rm:'przypomnienia'};const _lp=parts.includes('lk')&&parts.includes('ph');try{toast('Przygotowuję plik…');
 const B=parts.includes('lk')?await bkObj():{app:'DarkNeon V2 by Haczek',v:2};if(parts.includes('rm'))B.rem=await g('/api/rem');else delete B.rem;B.type='full';B.parts=parts;B.date=new Date().toISOString();let ns=0,np=0;
 if(parts.includes('st')){const L=[];for(const s of ST){const c=Object.assign({},s);delete c.logoData;if(s.logo){try{const r=await fetch('/api/logo?id='+s.id);if(r.ok)c.logoData=b64(await r.arrayBuffer());else c.logo=false}catch(e){c.logo=false}}L.push(c)}B.stations=L;ns=L.length}
 if(parts.includes('ph')){
  try{const rb=await fetch('/api/bgphoto');if(rb.ok)B.bg={on:!!SET.bgOn,dim:SET.bgDim||0,data:b64(await rb.arrayBuffer())}}catch(e){}
  const ph=await(await fetch('/api/photos')).json();const data={};for(const id of ph.ids){try{const r=await fetch('/api/photo?id='+id);if(r.ok)data[id]=b64(await r.arrayBuffer())}catch(e){}}
  B.photos={mode:ph.mode,sec:ph.sec,rand:ph.rand,sel:ph.sel,ids:ph.ids.filter(i=>data[i]),data};np=B.photos.ids.length;
  B.cpics={};try{const sc=await(await fetch('/api/scr')).json();for(const e of (sc.el||[]))if(e.t=='pic'&&e.id&&!B.cpics[e.id]){const r=await fetch('/api/cpic?id='+e.id);if(r.ok)B.cpics[e.id]=b64(await r.arrayBuffer())}}catch(e){}}
 const tag=parts.length>=4?'pelna_kopia':_lp&&parts.length==2?'wyglad_i_zdjecia':parts.map(p=>nm[p]).join('_');
 const a=document.createElement('a');a.href=URL.createObjectURL(new Blob([JSON.stringify(B)],{type:'application/json'}));a.download='DarkNeon_'+tag+'_'+new Date().toISOString().slice(0,10)+'.json';document.body.appendChild(a);a.click();a.remove();
 toast('Zapisano na komputerze'+(ns?': '+ns+' stacji':'')+(np?', '+np+' zdjęć':''))}catch(e){toast('Nie udało się zapisać pliku')}}
async function fullLoad(inp){const f=inp.files[0];inp.value='';if(!f)return;let B;try{B=JSON.parse(await f.text())}catch(e){toast('To nie jest plik DarkNeon');return}
 if(!B||B.app!=='DarkNeon V2 by Haczek'){toast('To nie jest plik DarkNeon');return}
 const nst=(B.stations||[]).length,nph=B.photos&&B.photos.ids?B.photos.ids.length:0,lk=!!(B.colors||B.layout||B.scr),nrm=Array.isArray(B.rem)?B.rem.length:0;
 const what=[nst?'stacje ('+nst+')':'',nph?'zdjęcia ('+nph+')':'',lk?'wygląd (kolory, układ, własny ekran, ustawienia)':'',Array.isArray(B.rem)?'przypomnienia ('+nrm+')':''].filter(Boolean).join(', ');
 if(!what){toast('W pliku nie ma nic do wczytania');return}
 if(!confirm('Wczytać z pliku i zastąpić na radiu:\n'+what+'\n\nPozostałe dane zostają bez zmian. Hasło Wi-Fi zostaje.'))return;
 const P=(u,o)=>fetch(u,{method:'POST',body:JSON.stringify(o)});let ok=true,msg='';
 try{toast('Wczytuję… nie zamykaj strony');
  if(B.colors)ok=(await P('/api/colors',B.colors)).ok&&ok;if(B.layout)ok=(await P('/api/layout?save=1',B.layout)).ok&&ok;if(B.profiles)ok=(await P('/api/profiles',B.profiles)).ok&&ok;if(B.layprofiles)ok=(await P('/api/layprofiles',B.layprofiles)).ok&&ok;if(B.webui)ok=(await P('/api/webui',B.webui)).ok&&ok;if(B.scr&&B.scr.el)ok=(await P('/api/scr',B.scr)).ok&&ok;
  if(B.settings)ok=(await P('/api/settings',B.settings)).ok&&ok;
  if(Array.isArray(B.rem))ok=(await P('/api/rem',B.rem)).ok&&ok;
  if(nst){const nl=[];ST=B.stations.map(x=>{const c=Object.assign({},x);if(c.logoData){nl.push([c.id,c.logoData]);c.logo=true}else c.logo=false;delete c.logoData;return c});
   const s1=await saveSt();ok=s1&&ok;if(s1)for(const [id,d] of nl){try{await upLogo(id,new Blob([unb64(d)]));if(typeof LC!='undefined')delete LC[id]}catch(e){msg=' (część logo się nie wgrała)'}}}
  if(B.bg&&B.bg.data){const fd=new FormData();fd.append('f',new Blob([unb64(B.bg.data)]),'bg.bin');const rb=await fetch('/api/bgphoto',{method:'POST',body:fd});if(rb.ok)ok=(await P('/api/settings',{bgDim:B.bg.dim||0,bgOn:!!B.bg.on})).ok&&ok;else msg+=' (tło się nie wgrało)'}
  if(B.photos){const cur=await(await fetch('/api/photos')).json();for(const id of cur.ids)await fetch('/api/photo/del?id='+id,{method:'POST'});
   const mp={},nids=[];for(const id of (B.photos.ids||[])){const d=B.photos.data&&B.photos.data[id];if(!d)continue;const fd=new FormData();fd.append('f',new Blob([unb64(d)]),'photo.bin');const r=await fetch('/api/photo',{method:'POST',body:fd});if(r.ok){const j=await r.json();mp[id]=j.id;nids.push(j.id)}else msg+=' (część zdjęć się nie wgrała)'}
   ok=(await P('/api/photos',{mode:B.photos.mode,sec:B.photos.sec,rand:B.photos.rand,sel:mp[B.photos.sel]||0,ids:nids})).ok&&ok}
  if(B.cpics)for(const id in B.cpics){try{const fd=new FormData();fd.append('f',new Blob([unb64(B.cpics[id])]),'pic.bin');const r=await fetch('/api/cpic?id='+id,{method:'POST',body:fd});if(!r.ok)msg+=' (zdjęcie z kreatora się nie wgrało)'}catch(e){msg+=' (zdjęcie z kreatora się nie wgrało)'}}
 }catch(e){ok=false}
 toast(ok?'Wczytano'+msg:'Część danych nie została zapisana'+msg);setTimeout(()=>location.reload(),1500)}

let BM=null;
function bgUi(){if(!$('#bgon'))return;$('#bgon').checked=!!SET.bgOn;$('#bgd').value=SET.bgDim||0;$('#bgdv').textContent=(SET.bgDim||0)+'%';$('#bgdel').style.display=SET.bgHas?'':'none'}
const _fillBg=fill;fill=function(){_fillBg.apply(this,arguments);bgUi()};
async function bgPost(o){const r=await fetch('/api/settings',{method:'POST',body:JSON.stringify(o)});if(!r.ok)throw 0;Object.assign(SET,o);if(typeof lvGet=='function')setTimeout(lvGet,1200)}
async function bgOnSet(){try{if(!SET.bgHas&&$('#bgon').checked){toast('Najpierw wybierz zdjęcie');$('#bgon').checked=false;return}await bgPost({bgOn:$('#bgon').checked});toast($('#bgon').checked?'Własne tło włączone':'Tło domyślne')}catch(e){toast('Błąd zapisu')}}
async function bgDimSet(v){try{await bgPost({bgDim:+v})}catch(e){toast('Błąd zapisu')}}
async function bgDel(){if(!confirm('Usunąć własne tło z radia?'))return;try{const r=await fetch('/api/bgphoto/del',{method:'POST'});if(!r.ok)throw 0;SET.bgHas=false;SET.bgOn=false;bgUi();toast('Przywrócono tło domyślne');if(typeof lvGet=='function')setTimeout(lvGet,1200)}catch(e){toast('Błąd')}}
async function bgPick(f){f=await heicFix(f);if(!f)return;try{const img=await createImageBitmap(f);BM={img,sc:1,ox:0,oy:0,dim:SET.bgDim||0};$('#bms').value=100;$('#bmsv').textContent='100%';$('#bmd').value=BM.dim;$('#bmdv').textContent=BM.dim+'%';$('#bm').classList.remove('hide');bmDraw()}catch(e){toast('Nie można odczytać obrazu')}}
function bmClose(){$('#bm').classList.add('hide');BM=null}
function bmRender(c){const W=c.width,H=c.height,x=c.getContext('2d');x.fillStyle='#000';x.fillRect(0,0,W,H);const im=BM.img,k=Math.max(W/im.width,H/im.height)*BM.sc,w=im.width*k,h=im.height*k;x.drawImage(im,(W-w)/2+BM.ox,(H-h)/2+BM.oy,w,h)}
function bmDraw(){if(!BM)return;const c=$('#bmc');bmRender(c);if(BM.dim){const x=c.getContext('2d');x.fillStyle='rgba(0,0,0,'+BM.dim/100+')';x.fillRect(0,0,c.width,c.height)}}
(()=>{const c=$('#bmc');let d=null;c.onpointerdown=e=>{if(!BM)return;d={x:e.clientX,y:e.clientY,ox:BM.ox,oy:BM.oy};c.setPointerCapture(e.pointerId)};c.onpointermove=e=>{if(!d)return;const k=480/c.getBoundingClientRect().width;BM.ox=d.ox+(e.clientX-d.x)*k;BM.oy=d.oy+(e.clientY-d.y)*k;bmDraw()};c.onpointerup=c.onpointercancel=()=>{d=null}})();
async function bmApply(){if(!BM)return;const W=480,H=320,c=document.createElement('canvas');c.width=W;c.height=H;bmRender(c);const d=c.getContext('2d').getImageData(0,0,W,H).data,o=new Uint16Array(W*H);for(let i=0;i<W*H;i++){o[i]=((d[i*4]&0xF8)<<8)|((d[i*4+1]&0xFC)<<3)|(d[i*4+2]>>3)}
 const fd=new FormData();fd.append('f',new Blob([o.buffer]),'bg.bin');const dim=BM.dim;try{toast('Wysyłam tło…');const r=await fetch('/api/bgphoto',{method:'POST',body:fd});if(!r.ok)throw new Error(await r.text());SET.bgHas=true;SET.bgOn=true;await bgPost({bgDim:dim,bgOn:true});bmClose();bgUi();toast('Własne tło ustawione')}catch(e){toast('Błąd wysyłania: '+(e.message||''))}}

function mkLogo(img,sc,ox,oy,bg,shape){ox=ox||0;oy=oy||0;const S=84,c=document.createElement('canvas');c.width=c.height=S;const x=c.getContext('2d');lmPaint(x,S,img,sc,ox,oy,bg||'#000',shape||'sq',1);const d=x.getImageData(0,0,S,S).data,o=new Uint16Array(S*S);for(let i=0;i<S*S;i++){o[i]=((d[i*4]&0xF8)<<8)|((d[i*4+1]&0xFC)<<3)|(d[i*4+2]>>3)}return new Blob([o.buffer])}
function lmPaint(x,S,img,sc,ox,oy,bg,shape,f){x.save();x.fillStyle=bg;x.fillRect(0,0,S,S);if(shape=='ci'){x.beginPath();x.arc(S/2,S/2,S/2,0,7);x.clip();x.fillStyle=bg;x.fillRect(0,0,S,S)}
 const k=Math.min(S/img.width,S/img.height)*sc,w=img.width*k,h=img.height*k;x.drawImage(img,(S-w)/2+ox*f,(S-h)/2+oy*f,w,h);x.restore()}
function lmDraw(){const c=$('#lmc'),c2=$('#lmc2'),x=c.getContext('2d'),x2=c2.getContext('2d'),S=168,bg=LM?LM.bg:'#000';
 x.clearRect(0,0,S,S);x2.clearRect(0,0,S,S);x.fillStyle=bg;x.fillRect(0,0,S,S);x2.fillStyle=bg;x2.fillRect(0,0,S,S);
 if(!LM||!LM.img){for(const q of [x,x2]){q.fillStyle='#93a1bd';q.font='13px system-ui';q.textAlign='center';q.fillText('wybierz obraz',S/2,S/2+4)}return}
 lmPaint(x,S,LM.img,LM.sc,LM.ox,LM.oy,bg,LM.shape||'sq',2);
 lmPaint(x2,S,LM.img,LM.sc,LM.ox,LM.oy,bg,'ci',2);
 x.save();x.strokeStyle='rgba(255,159,26,.9)';x.lineWidth=1.5;x.setLineDash([5,4]);x.beginPath();x.arc(S/2,S/2,S/2-1,0,7);x.stroke();x.restore()}
async function lmApply(){if(!LM||!LM.img){toast('Najpierw wybierz obraz');return}const s=ST[LM.i],sh=LM.shape||'sq';try{await upLogo(s.id,mkLogo(LM.img,LM.sc,LM.ox,LM.oy,LM.bg,sh));s.logo=true;delete LC[s.id];lmClose();render();toast('Logo wgrane ('+(sh=='ci'?'koło':'kwadrat')+')')}catch(e){toast('Błąd wysyłania logo')}}
const _logoModal28=logoModal;logoModal=function(i){_logoModal28.apply(this,arguments);if(LM){LM.shape='sq';$('#lmsh').value='sq';lmDraw()}};

// ---- przypomnienia (2.29)
SUBN.rm=['🎂','Przypomnienia'];SUBN.fi=['🔌','Pierwsza instalacja'];
const REMN=['styczeń','luty','marzec','kwiecień','maj','czerwiec','lipiec','sierpień','wrzesień','październik','listopad','grudzień'];
const REMM=['stycznia','lutego','marca','kwietnia','maja','czerwca','lipca','sierpnia','września','października','listopada','grudnia'];
let REM=[];
const REMI=[['🎂','Urodziny'],['🤝','Spotkanie'],['🩺','Wizyta'],['💍','Rocznica'],['🎉','Święto'],['✅','Zadanie'],['🎁','Prezent'],['⭐','Inne']];
function remInit(){const d=$('#remd'),m=$('#remm');if(!d||d.options.length)return;for(let i=1;i<=31;i++)d.add(new Option(i,i));REMN.forEach((n,i)=>m.add(new Option(n,i+1)));
 REMI.forEach((x,i)=>$('#remic').add(new Option(x[0]+' '+x[1],i)));const y0=new Date().getFullYear();for(let i=-30;i<6;i++)$('#remy').add(new Option(y0+i,y0+i));$('#remy').value=y0;
 for(let i=0;i<60;i++)$('#remmi').add(new Option(String(i).padStart(2,'0'),i));$('#remh').add(new Option('po włączeniu radia',-1));for(let i=0;i<24;i++)$('#remh').add(new Option(String(i).padStart(2,'0')+':00',i));
 for(const v of [0,1,2,3,5,10,15,30,60])$('#rmin').add(new Option(v,v));
 $('#rkinds').innerHTML=REMI.map((x,i)=>`<label style="margin:0"><input type=checkbox class=rk data-i=${i} onchange=remSp()> ${x[0]} ${x[1]}</label>`).join('');remIcCh()}
function remIcCh(){const i=+$('#remic').value;$('#remyr').checked=(i==0||i==3);try{const v=localStorage.getItem('rl'+i);$('#reml').value=v==null?'-1':v}catch(e){}remYr()}
function remKdCh(){const k=+$('#remkd').value;$('#remic').classList.toggle('hide',k>0);$('#remawl').classList.toggle('hide',k!=1);if(k==2){$('#remyr').checked=false;remYr()}}
let REMOFF=0;
function remTog(i){const r=REM[i];if(!r)return;if(r.off)delete r.off;else r.off=1;remDraw();remSave()}
function remYr(){const c=$('#remyr').checked;$('#remy').classList.toggle('hide',c);$('#remyn').classList.toggle('hide',c&&false)}
function remIn(r){const n=new Date(),t0=new Date(n.getFullYear(),n.getMonth(),n.getDate());if(r.kd==2){const q=Math.round((t0-new Date(r.y,r.m-1,r.d))/864e5);return ['od '+q+(q==1?' dzień':' dni'),'var(--m)']}let d=r.y?new Date(r.y,r.m-1,r.d):new Date(n.getFullYear(),r.m-1,r.d);if(!r.y&&d<t0)d=new Date(n.getFullYear()+1,r.m-1,r.d);const k=Math.round((d-t0)/864e5);return k<0?['minęło','#ff8a8a']:k==0?['dziś','#35d07f']:k==1?['jutro','#35d07f']:['za '+k+(k==1?' dzień':' dni'),k<=7?'#ffb35c':'var(--m)']}
function remEdit(i){const r=REM[i];if(!r)return;REMOFF=r.off?1:0;$('#remkd').value=r.kd||0;$('#remaw').checked=!!r.aw;$('#remic').value=r.ic==null?7:r.ic;$('#remd').value=r.d;$('#remm').value=r.m;$('#remt').value=r.t;$('#remyr').checked=!r.y;if(r.y)$('#remy').value=r.y;$('#remh').value=r.h!=null&&r.h>=0?r.h:-1;$('#remmi').value=r.mi||0;$('#reml').value=r.l!=null?r.l:-1;remKdCh();if(r.kd==2){$('#remyr').checked=false;remYr()}REM.splice(i,1);remDraw();toast('Zmień dane i kliknij „＋ Dodaj”, potem „Zapisz”');$('#remt').focus()}
function remHols(k){const t=new Date(),t0=new Date(t.getFullYear(),t.getMonth(),t.getDate()),A=[];for(const y of [t.getFullYear(),t.getFullYear()+1])(k==1?holUK(y):holPL(y)).forEach(x=>{if(x[0]>=t0&&x[0]<hAdd(t0,366))A.push([{d:x[0].getDate(),m:x[0].getMonth()+1,y:x[0].getFullYear(),t:x[1],ic:4,hol:k},-1])});return A}
let RGO={ic0:1};function remGt(k){RGO[k]=!RGO[k];remDraw()}
function remRow(r,i){return `<div class=f style="justify-content:space-between;border-bottom:1px solid rgba(255,255,255,.08);padding:4px 0${r.off?';opacity:.45':''}"><span>${r.hol?(r.hol==1?'🇬🇧':'🇵🇱'):r.kd?(r.kd==1?'⏳':'📅'):REMI[r.ic==null?7:r.ic][0]} <small style="color:var(--m)">${r.kd?(r.kd==1?'Odliczanie':'Dni od daty'):REMI[r.ic==null?7:r.ic][1]}</small> <b>${r.d} ${REMM[r.m-1]}${r.y?' '+r.y:''}</b> <small style="color:var(--m)">${r.hol?'święto':r.y?'jednorazowo':'co roku'}${r.h!=null&&r.h>=0?' · czyta '+String(r.h).padStart(2,'0')+':'+String(r.mi||0).padStart(2,'0'):''}${r.l>0?' · od '+r.l+' dni':''}</small> – ${r.t.replace(/&/g,'&amp;').replace(/</g,'&lt;')}</span><span style="white-space:nowrap"><b style="color:${remIn(r)[1]};margin-right:8px">${remIn(r)[0]}</b>${r.hol?'':`<button onclick="remTog(${i})" title="${r.off?'Włącz':'Wyłącz'} – wyłączony wpis nie pokazuje się na ekranie radia">${r.off?'⚪':'🟢'}</button> <button onclick="remEdit(${i})" title="Edytuj">✏️</button> <button onclick="remDel(${i})" title="Usuń">🗑</button>`}</span></div>`}
function remDraw(){remInit();setTimeout(calDraw,0);const L=$('#remlist');if(!L)return;REM.sort((a,b)=>(a.y||0)-(b.y||0)||a.m-b.m||a.d-b.d);
 const HN=new Set(holUK(2026).concat(holPL(2026)).map(x=>x[1])),G={},O=[];
 REM.forEach((r,i)=>{const k=r.kd?'kd'+r.kd:'ic'+(r.ic==null?7:r.ic);if(!G[k]){G[k]=[];O.push(k)}G[k].push([r,i])});
 const nm=k=>k=='kd1'?'⏳ Odliczanie do daty':k=='kd2'?'📅 Dni od daty':REMI[+k.slice(2)][0]+' '+REMI[+k.slice(2)][1];
 const ord=k=>k=='ic0'?0:k.startsWith('kd')?50:+k.slice(2)+1;O.sort((a,b)=>ord(a)-ord(b));
 const GL=O.map(k=>[k,nm(k),G[k]]);if(SET.holUK!==0)GL.push(['hu','🇬🇧 Święta UK (Wielka Brytania)',remHols(1)]);if(SET.holPL!==0)GL.push(['hp','🇵🇱 Święta PL (Polska)',remHols(2)]);
 if(!GL.length){L.innerHTML='<span style="color:var(--m)">Brak wpisów. Dodaj poniżej albo wczytaj plik.</span>'}else L.innerHTML=GL.map(([k,tt,ar])=>{const o=!!RGO[k];return `<div style="margin:4px 0"><button onclick="remGt('${k}')" title="Kliknij, żeby ${o?'zwinąć':'rozwinąć'} tę grupę" style="display:flex;width:100%;justify-content:space-between;align-items:center;text-align:left;padding:8px 12px;font-weight:700"><span>${tt} <b style="color:var(--o)">(${ar.length})</b></span><span>${o?'▲':'▼'}</span></button>${o?'<div style="margin:2px 0 6px 8px;padding-left:8px;border-left:2px solid rgba(255,255,255,.12)">'+ar.map(x=>remRow(x[0],x[1])).join('')+'</div>':''}</div>`}).join('');
 const q=$('#remq');if(q){q.href='/dodaj';q.textContent=location.host+'/dodaj'}}
function remSpFill(){if(!$('#rsp'))return;remInit();$('#rsp').checked=!!SET.remSpeak;$('#rmin').value=SET.remMin==null?1:SET.remMin;const m=SET.remSp==null?255:SET.remSp;document.querySelectorAll('.rk').forEach(c=>c.checked=!!((m>>c.dataset.i)&1))}
async function remSp(){let m=0;document.querySelectorAll('.rk').forEach(c=>{if(c.checked)m|=1<<c.dataset.i});const o={remSpeak:$('#rsp').checked,remMin:+$('#rmin').value,remSp:m};try{const r=await fetch('/api/settings',{method:'POST',body:JSON.stringify(o)});if(!r.ok)throw 0;Object.assign(SET,o);toast('Zapisano')}catch(e){toast('Błąd zapisu')}}
async function remTest(){try{const r=await fetch('/api/remspeak',{method:'POST'});toast(r.ok?'Radio zaraz przeczyta dzisiejsze przypomnienia (albo zdanie próbne)':'Błąd')}catch(e){toast('Brak połączenia z radiem')}}
async function remGet(){try{REM=await(await fetch('/api/rem')).json();if(!Array.isArray(REM))REM=[]}catch(e){REM=[]}$('#remdays').value=SET.remDays||7;remDraw();remSpFill()}
function remMon(v){v=String(v).trim().toLowerCase();if(/^\d+$/.test(v))return +v;const k=v.normalize('NFD').replace(/[\u0300-\u036f]/g,'').replace(/ł/g,'l').slice(0,3);const i=['sty','lut','mar','kwi','maj','cze','lip','sie','wrz','paz','lis','gru'].indexOf(k);return i<0?NaN:i+1}
function remOk(d,m){if(!(d>=1&&d<=31&&m>=1&&m<=12))return false;return d<=[31,29,31,30,31,30,31,31,30,31,30,31][m-1]}
function remAdd(){const d=+$('#remd').value,m=+$('#remm').value,t=$('#remt').value.trim();if(!t){toast('Wpisz tekst przypomnienia');return}if(!remOk(d,m)){toast('Taka data nie istnieje');return}if(REM.length>=30){toast('Maksymalnie 30 wpisów');return}const kd=+$('#remkd').value,o={d,m,t:t.slice(0,24),ic:kd?7:+$('#remic').value};if(kd){o.kd=kd;if(kd==1&&$('#remaw').checked)o.aw=1}if(kd==2&&$('#remyr').checked){toast('„Dni od daty” wymaga daty z rokiem – odznacz „co roku” i wybierz rok');return}if(!$('#remyr').checked){o.y=+$('#remy').value;const nw=new Date();if(kd==2){if(new Date(o.y,m-1,d)>nw){toast('Data musi być z przeszłości');return}}else if(new Date(o.y,m-1,d,23,59)<nw){toast('Ta data już minęła');return}}if(!kd){const hh=+$('#remh').value;if(hh>=0){o.h=hh;const mi=+$('#remmi').value;if(mi>0)o.mi=mi}const ll=+$('#reml').value;if(ll>=0)o.l=ll;try{localStorage.setItem('rl'+o.ic,ll)}catch(e){}}if(REMOFF){o.off=1;REMOFF=0}REM.push(o);$('#remt').value='';remDraw()}
function remDel(i){REM.splice(i,1);remDraw()}
const calList=()=>typeof REM=='undefined'?[]:REM;function calPicked(y,m,d){$('#remd').value=d;$('#remm').value=m;const o=[...$('#remy').options].find(x=>x.value==y);if(o)$('#remy').value=y}
const CALM=['Styczeń','Luty','Marzec','Kwiecień','Maj','Czerwiec','Lipiec','Sierpień','Wrzesień','Październik','Listopad','Grudzień'];
function easter(y){const a=y%19,b=Math.floor(y/100),c=y%100,d=Math.floor(b/4),e=b%4,f=Math.floor((b+8)/25),g=Math.floor((b-f+1)/3),h=(19*a+b-d-g+15)%30,i=Math.floor(c/4),k=c%4,l=(32+2*e+2*i-h-k)%7,m=Math.floor((a+11*h+22*l)/451),mo=Math.floor((h+l-7*m+114)/31),da=(h+l-7*m+114)%31+1;return new Date(y,mo-1,da)}
function hAdd(t,n){return new Date(t.getFullYear(),t.getMonth(),t.getDate()+n)}
function hNth(y,m,wd,n){if(n>0){const f=new Date(y,m,1);return new Date(y,m,1+((wd-f.getDay()+7)%7)+7*(n-1))}const l=new Date(y,m+1,0);return new Date(y,m+1,0-((l.getDay()-wd+7)%7))}
function holUK(y){const e=easter(y);let ny=new Date(y,0,1);if(ny.getDay()==6)ny=new Date(y,0,3);else if(ny.getDay()==0)ny=new Date(y,0,2);
 let xm=new Date(y,11,25),bx=new Date(y,11,26);if(xm.getDay()==6||xm.getDay()==0)xm=new Date(y,11,27);if(bx.getDay()==6||bx.getDay()==0)bx=new Date(y,11,28);
 return[[ny,"New Year's Day"],[hAdd(e,-2),'Good Friday'],[hAdd(e,1),'Easter Monday'],[hNth(y,4,1,1),'Early May Bank Holiday'],[hNth(y,4,1,-1),'Spring Bank Holiday'],[hNth(y,7,1,-1),'Summer Bank Holiday'],[xm,'Christmas Day'],[bx,'Boxing Day']]}
function holPL(y){const e=easter(y);return[[new Date(y,0,1),'Nowy Rok'],[new Date(y,0,6),'Trzech Króli'],[e,'Wielkanoc'],[hAdd(e,1),'Poniedziałek Wielkanocny'],[new Date(y,4,1),'Święto Pracy'],[new Date(y,4,3),'Święto 3 Maja'],[hAdd(e,49),'Zielone Świątki'],[hAdd(e,60),'Boże Ciało'],[new Date(y,7,15),'Wniebowzięcie NMP'],[new Date(y,10,1),'Wszystkich Świętych'],[new Date(y,10,11),'Święto Niepodległości'],[new Date(y,11,24),'Wigilia'],[new Date(y,11,25),'Boże Narodzenie'],[new Date(y,11,26),'Drugi dzień Świąt']]}
let CAL={y:new Date().getFullYear(),m:new Date().getMonth(),s:null};
function leadV(){return SET.holLead==null?3:SET.holLead}function calOn(k){return k=='calUK'?SET.holUK!==0:SET.holPL!==0}
async function hsPost(o){try{await fetch('/api/settings',{method:'POST',body:JSON.stringify(o)})}catch(e){toast('Błąd zapisu')}}
async function calSet(k,v){const f=k=='calUK'?'holUK':'holPL';SET[f]=v?1:0;await hsPost({[f]:SET[f]});calDraw();remDraw()}
async function calLead(v){SET.holLead=+v;await hsPost({holLead:SET.holLead})}
let HC={};function calHols(y){const M={};HC={};const add=(L,t)=>L.forEach(x=>{const k=x[0].getMonth()+'-'+x[0].getDate();(M[k]=M[k]||[]).push(x[1]);if((HC[k]||'').indexOf(t)<0)HC[k]=(HC[k]||'')+t});if(calOn('calUK'))add(holUK(y),'u');if(calOn('calPL'))add(holPL(y),'p');return M}
const KC=['#ffd23f','#35d07f','#ff6fb5','#b07cff','#ff9f1a','#19d3c5','#ff8a5c','#cfe0ff'];function calCol(code,own){return code=='up'||code=='pu'?'background:linear-gradient(135deg,#2f6fff 50%,#e0314b 50%);color:#fff;font-weight:700':code=='u'?'background:#2f6fff;color:#fff;font-weight:700':code=='p'?'background:#e0314b;color:#fff;font-weight:700':own?'background:'+own+';color:#000;font-weight:700':''}
function calDraw(){const b=document.getElementById('cal');if(!b)return;const y=CAL.y,m=CAL.m,H=calHols(y),L=calList(),f=new Date(y,m,1),off=(f.getDay()+6)%7,dim=new Date(y,m+1,0).getDate(),td=new Date();
 let h='<div class=calh><button onclick="calGo(-1)">‹</button><select onchange="CAL.m=+this.value;calDraw()">'+CALM.map((n,i)=>`<option value=${i}${i==m?' selected':''}>${n}</option>`).join('')+'</select><select onchange="CAL.y=+this.value;calDraw()">'+[...Array(12).keys()].map(i=>td.getFullYear()-1+i).map(v=>`<option${v==y?' selected':''}>${v}</option>`).join('')+'</select><button onclick="calGo(1)">›</button></div><div class=calg>'+['Pn','Wt','Śr','Cz','Pt','So','Nd'].map(d=>`<b>${d}</b>`).join('');
 for(let i=0;i<off;i++)h+='<i></i>';
 const HNM=new Set(holUK(2026).concat(holPL(2026)).map(x=>x[1]));for(let d=1;d<=dim;d++){const hn=H[m+'-'+d],has=L.some(r=>r.d==d&&r.m==m+1&&(!r.y||r.y==y)),oe=L.find(r=>r.d==d&&r.m==m+1&&(!r.y||r.y==y)&&!(r.ic==4&&HNM.has(r.t))),own=oe?KC[oe.kd?7:(oe.ic==null?7:oe.ic)]:'',cst=calCol(HC[m+'-'+d]||'',own),sel=CAL.s&&CAL.s[0]==y&&CAL.s[1]==m&&CAL.s[2]==d,tdy=td.getFullYear()==y&&td.getMonth()==m&&td.getDate()==d;
  h+=`<button class="calc${sel?' sel':''}${tdy?' td':''}${hn?' hol':''}" ${cst&&!sel?'style="'+cst+'"':''} ${hn?'title="'+hn.join(', ')+'"':''} onclick="calPick(${d})">${d}${has?'<u style="background:'+(own||'#35d07f')+'"></u>':''}</button>`}
 h+='</div><div class=calt style="color:#9fb3d6"><span><i style="display:inline-block;width:10px;height:10px;border-radius:3px;background:#ffd23f"></i> urodziny</span><span><i style="display:inline-block;width:10px;height:10px;border-radius:3px;background:#35d07f"></i> spotkania</span><span><i style="display:inline-block;width:10px;height:10px;border-radius:3px;background:#ff6fb5"></i> wizyty</span><span><i style="display:inline-block;width:10px;height:10px;border-radius:3px;background:#b07cff"></i> rocznice</span><span><i style="display:inline-block;width:10px;height:10px;border-radius:3px;background:#ff9f1a"></i> święta własne</span><span><i style="display:inline-block;width:10px;height:10px;border-radius:3px;background:#19d3c5"></i> zadania</span><span><i style="display:inline-block;width:10px;height:10px;border-radius:3px;background:#ff8a5c"></i> prezenty</span><span><i style="display:inline-block;width:10px;height:10px;border-radius:3px;background:#cfe0ff"></i> inne</span><span>🟦 święta UK</span><span>🟥 święta PL</span></div>';const ks=Object.keys(H).filter(k=>k.split('-')[0]==m).sort((a,c)=>a.split('-')[1]-c.split('-')[1]);
 if(ks.length)h+='<div class=calt>'+ks.map(k=>'<span><b>'+k.split('-')[1]+'</b> '+H[k].join(', ')+'</span>').join('')+'</div>';
 h+=`<div class=calo><label><input type=checkbox ${calOn('calUK')?'checked':''} onchange="calSet('calUK',this.checked)"> 🇬🇧 Święta UK (bank holidays)</label><label><input type=checkbox ${calOn('calPL')?'checked':''} onchange="calSet('calPL',this.checked)"> 🇵🇱 Święta polskie</label></div><div class=calo><span>Przypominaj o świętach na ekranie radia</span><select onchange="calLead(this.value)">${[[0,'tylko w dniu'],[1,'1 dzień wcześniej'],[2,'2 dni wcześniej'],[3,'3 dni wcześniej'],[7,'7 dni wcześniej'],[14,'14 dni wcześniej']].map(x=>`<option value=${x[0]}${x[0]==leadV()?' selected':''}>${x[1]}</option>`).join('')}</select></div><div class=calt style="color:#9fb3d6">Święta radio liczy samo – nie trzeba ich dodawać ani usuwać. Włącz lub wyłącz całą grupę.</div>`;
 b.innerHTML=h}
function calGo(n){CAL.m+=n;if(CAL.m<0){CAL.m=11;CAL.y--}if(CAL.m>11){CAL.m=0;CAL.y++}calDraw()}
function calPick(d){CAL.s=[CAL.y,CAL.m,d];calDraw();calPicked(CAL.y,CAL.m+1,d)}


async function remSave(){try{const r=await fetch('/api/rem',{method:'POST',body:JSON.stringify(REM)});if(!r.ok)throw 0;$('#remmsg').textContent='Zapisano ✓';toast('Przypomnienia zapisane w radiu');if(typeof lvGet=='function')setTimeout(lvGet,900)}catch(e){$('#remmsg').textContent='';toast('Błąd zapisu')}}
async function remOpt(){let v=Math.max(1,Math.min(14,+$('#remdays').value||7));$('#remdays').value=v;try{const r=await fetch('/api/settings',{method:'POST',body:JSON.stringify({remDays:v})});if(!r.ok)throw 0;SET.remDays=v;toast('Zapisano')}catch(e){toast('Błąd zapisu')}}
function remDl(name,txt){const a=document.createElement('a');a.href=URL.createObjectURL(new Blob(['\ufeff'+txt],{type:'text/csv;charset=utf-8'}));a.download=name;a.click();setTimeout(()=>URL.revokeObjectURL(a.href),2000)}
function remTpl(){remDl('przypomnienia_szablon.csv','# DarkNeon V2 by Haczek - przypomnienia (urodziny, spotkania, wizyty...). Jeden wiersz = jedno przypomnienie.\r\n# Kolumny: dzien;miesiac;tekst  (dzien 1-31, miesiac liczba 1-12 albo nazwa np. marzec, tekst do 24 znakow, polskie znaki dozwolone).\r\n# Wiersze zaczynajace sie od # sa pomijane. Zapisz plik jako CSV UTF-8 i wczytaj w panelu radia.\r\ndzien;miesiac;tekst\r\n11;listopad;urodziny Ani\r\n5;marzec;spotkanie z Tomkiem\r\n22;3;wizyta u lekarza\r\n')}
function remExp(){if(!REM.length){toast('Lista jest pusta');return}remDl('przypomnienia.csv','dzien;miesiac;tekst\r\n'+REM.map(r=>r.d+';'+r.m+';'+r.t.replace(/;/g,',')).join('\r\n')+'\r\n')}
async function remFile(inp){const f=inp.files[0];inp.value='';if(!f)return;let t=(await f.text()).replace(/^\ufeff/,'');const out=[],bad=[];t.split(/\r?\n/).forEach((ln,i)=>{ln=ln.trim();if(!ln||ln[0]=='#')return;const p=ln.split(/[;\t]/).length>2?ln.split(/[;\t]/):ln.split(',');if(p.length<3)return;const d=parseInt(p[0],10),m=remMon(p[1]);if(isNaN(d)||isNaN(m)){if(i>0&&!/dzie/i.test(p[0]))bad.push(i+1);return}const tx=p.slice(2).join(',').trim().replace(/^"|"$/g,'').slice(0,24);if(!remOk(d,m)||!tx){bad.push(i+1);return}out.push({d,m,t:tx})});
 if(!out.length){toast('W pliku nie ma poprawnych wierszy'+(bad.length?' (błędy w wierszach: '+bad.join(', ')+')':''));return}
 REM=out.slice(0,30);remDraw();$('#remmsg').textContent='Wczytano '+REM.length+' wpisów – kliknij „Zapisz w radiu”.'+(bad.length?' Pominięto błędne wiersze: '+bad.join(', '):'')}
{const _fl=fill;let _f1=0;fill=function(){const r=_fl.apply(this,arguments);if(!_f1){_f1=1;remGet()}return r}}

const ZT={kol:['🎨','Kolory ekranu','Kolory'],uk:['🧩','Układ elementów','Układ'],wl:['🛠','Własny ekran','Własny ekran'],all:['📺','Cały wyświetlacz','Cały wyświetlacz']};
const zsClean=s=>(s||'').replace(/[^\p{L}\p{N} ._-]/gu,'').replace(/\s+/g,' ').trim().slice(0,40);
async function zsGather(t){const g=async u=>await(await fetch(u)).json();
 if(t=='kol'){const ca=await g('/api/colors');const c={};ca.forEach(x=>c[x.k]=x.v);return {colors:c}}
 if(t=='uk')return {layout:await g('/api/layout'),layprofiles:await g('/api/layprofiles')};
 if(t=='wl')return {scr:await g('/api/scr')};
 const B=await bkObj();delete B.rem;delete B.app;delete B.v;return B}
async function zsApply(t,d){const P=(u,o)=>fetch(u,{method:'POST',body:JSON.stringify(o)});let ok=true;
 if(d.colors)ok=(await P('/api/colors',d.colors)).ok&&ok;
 if(d.layout)ok=(await P('/api/layout?save=1',d.layout)).ok&&ok;
 if(d.layprofiles)ok=(await P('/api/layprofiles',d.layprofiles)).ok&&ok;
 if(t=='all'){if(d.profiles)ok=(await P('/api/profiles',d.profiles)).ok&&ok;if(d.webui)ok=(await P('/api/webui',d.webui)).ok&&ok;if(d.settings)ok=(await P('/api/settings',d.settings)).ok&&ok}
 if(d.scr&&d.scr.el)ok=(await P('/api/scr',d.scr)).ok&&ok;
 return ok}
async function zsSave(){const t=$('#zst').value,n=zsClean($('#zsn').value);if(!n){toast('Wpisz nazwę zestawu');return}
 try{const o={app:'DarkNeon V2 by Haczek',zestaw:t,nazwa:n,date:new Date().toISOString(),data:await zsGather(t)};
  const fn=t+'__'+n;const ex=(window.ZL||[]).some(x=>x.n==fn);if(ex&&!confirm('Zestaw „'+n+'” (' +ZT[t][1]+') już istnieje. Zastąpić go?'))return;
  const r=await fetch('/api/lib/save?n='+encodeURIComponent(fn),{method:'POST',body:JSON.stringify(o)});
  if(!r.ok){toast('Brak miejsca w pamięci radia – usuń jakiś zestaw');return}
  toast('Zapisano zestaw: '+n);$('#zsn').value='';zsList()}catch(e){toast('Nie udało się zapisać zestawu')}}
async function zsList(){const box=$('#zsl');if(!box)return;let L=[];try{L=await(await fetch('/api/lib')).json()}catch(e){}
 window.ZL=L;if(!L.length){box.innerHTML='<div style="color:var(--m);padding:14px;border:1px dashed var(--l);border-radius:10px">Jeszcze nie masz zapisanych zestawów. Ustaw wygląd radia, wpisz nazwę wyżej i kliknij „Zapisz bieżący wygląd jako zestaw”.</div>';return}
 const grp=['all','kol','uk','wl'];let h='';
 grp.forEach(t=>{const it=L.filter(x=>x.n.startsWith(t+'__'));if(!it.length)return;
  h+='<div style="margin:12px 0 4px;font-weight:700">'+ZT[t][0]+' '+ZT[t][1]+'</div>';
  it.forEach(x=>{const nm=x.n.slice(t.length+2);const e=encodeURIComponent(x.n);
   h+='<div class=f style="justify-content:space-between;gap:8px;padding:8px 10px;border:1px solid var(--l);border-radius:10px;margin:4px 0"><span><b>'+esc(nm)+'</b> <small style="color:var(--m)">'+Math.max(1,Math.round(x.s/1024))+' KB</small></span><span class=f style="gap:6px"><button class=pri onclick="zsLoad(\''+e+'\')">▶ Wczytaj na radio</button><button onclick="zsDl(\''+e+'\')">⬇ Pobierz plik</button><button onclick="zsDel(\''+e+'\')">🗑 Usuń</button></span></div>'})});
 box.innerHTML=h}
async function zsGet(e){const r=await fetch('/api/lib/get?n='+e);if(!r.ok)throw 0;return await r.json()}
async function zsLoad(e){try{const o=await zsGet(e);if(!confirm('Wczytać zestaw „'+o.nazwa+'” ('+ZT[o.zestaw][1]+')?\n\nZastąpi obecne ustawienia tego rodzaju. Wcześniej możesz zapisać bieżący wygląd jako osobny zestaw.'))return;
  toast('Wczytuję…');const ok=await zsApply(o.zestaw,o.data);toast(ok?'Wczytano zestaw: '+o.nazwa:'Część ustawień się nie wczytała');if(ok)setTimeout(()=>location.reload(),1100)}catch(x){toast('Nie udało się wczytać zestawu')}}
async function zsDl(e){try{const o=await zsGet(e);const a=document.createElement('a');a.href=URL.createObjectURL(new Blob([JSON.stringify(o)],{type:'application/json'}));a.download='DarkNeon - '+ZT[o.zestaw][2]+' - '+o.nazwa+'.json';document.body.appendChild(a);a.click();a.remove()}catch(x){toast('Nie udało się pobrać')}}
async function zsDel(e){const n=decodeURIComponent(e).split('__').slice(1).join('__');if(!confirm('Usunąć zestaw „'+n+'” z radia? Tego nie da się cofnąć.'))return;await fetch('/api/lib/del?n='+e,{method:'POST'});zsList()}
async function zsFile(inp){const f=inp.files[0];inp.value='';if(!f)return;let o;try{o=JSON.parse(await f.text())}catch(x){toast('To nie jest plik zestawu');return}
 if(!o||o.app!=='DarkNeon V2 by Haczek'||!ZT[o.zestaw]||!o.data){toast('To nie jest plik zestawu DarkNeon');return}
 const n=zsClean(o.nazwa)||'Z pliku';o.nazwa=n;const r=await fetch('/api/lib/save?n='+encodeURIComponent(o.zestaw+'__'+n),{method:'POST',body:JSON.stringify(o)});toast(r.ok?'Dodano do zestawów: '+n:'Brak miejsca w pamięci radia');zsList()}
{const _s=subPick;subPick=function(k){_s(k);if(k=='zs')zsList()}}

let CDIRTY=false,cuLT=0,CMS=new Set();
function cuLiveQ(){clearTimeout(cuLT);cuLT=setTimeout(async()=>{if(CROPD){cuLiveQ();return}const c=$('#cuc');if(!CDIRTY||!c||!c.offsetParent)return;try{await fetch('/api/scr/preview',{method:'POST',body:JSON.stringify(Object.assign({},CU,{cp:CP,test:CTEST?1:0}))})}catch(e){}},Date.now()-CROPT<1500?1500:450)}
{const _cd=cuDraw;cuDraw=function(){_cd();if(CDIRTY)cuLiveQ()}}
{const _p=cuPush,_d=cuPushDeb;cuPush=function(){CDIRTY=true;return _p()};cuPushDeb=function(){CDIRTY=true;return _d()}}
{const _s=cuSave;cuSave=async function(){await _s();CDIRTY=false};}
window.addEventListener('beforeunload',e=>{if(CDIRTY&&document.body.classList.contains('cuf')){e.preventDefault();e.returnValue=''}});
function cuExit(){if(CDIRTY){fetch('/api/scr/revert',{method:'POST'}).then(()=>setTimeout(scrPoll,300)).catch(()=>{})}CDIRTY=false;document.body.classList.remove('cuf');const x=$('#cuxit');if(x)x.remove();subPick('col');window.scrollTo(0,0)}
function cuBack(){if(!CDIRTY){cuExit();return}
 const d=document.createElement('div');d.id='cuxit';d.innerHTML='<div><b style="font-size:17px">Masz niezapisane zmiany</b><div style="color:var(--m);margin:8px 0 14px">Co zrobić z ekranem, który edytujesz?</div><div class=f style="gap:8px;flex-wrap:wrap"><button class=pri id=cux1>💾 Zapisz i wyjdź</button><button id=cux2>Wyjdź bez zapisu</button><button id=cux3>Zostań</button></div></div>';document.body.appendChild(d);
 $('#cux1').onclick=async()=>{const bx=d.firstChild;bx.innerHTML='<b style="font-size:17px">⏳ Zapisuję na radiu…</b><div style="color:var(--m);margin:8px 0 14px">To może potrwać kilka sekund. Możesz wyjść od razu – zapis dokończy się w tle.</div><div class=f style="gap:8px"><button id=cux4>Wyjdź teraz</button></div>';let go=false;$('#cux4').onclick=()=>{go=true;CDIRTY=false;cuExit()};try{await cuSave()}catch(e){}if(!go)cuExit()};$('#cux2').onclick=cuExit;$('#cux3').onclick=()=>d.remove()}
// kreator: pelny ekran, bez przewijania strony po kliknieciach
{const _s=subPick;subPick=function(k){const on=(k=='cu'&&T==3);document.body.classList.toggle('cuf',on);_s(k);if(on)window.scrollTo(0,0)}}
function cuKeep(fn){return function(){const c=document.querySelector('#cuw .cur'),st=c?c.scrollTop:0,sl=c?c.scrollLeft:0,wy=window.scrollY,wx=window.scrollX;const r=fn.apply(this,arguments);if(c){c.scrollTop=st;c.scrollLeft=sl}window.scrollTo(wx,wy);return r}}
{const _m=cuMeta;cuMeta=function(){CDIRTY=true;return _m()}}
cuAll=cuKeep(cuAll);cuList=cuKeep(cuList);cuProp=cuKeep(cuProp);cuSel=cuKeep(cuSel);
// wyrzucenie elementu poza ekran = usuniecie
(()=>{const c=$('#cuc');const out=ev=>{const r=c.getBoundingClientRect();return ev.clientX<r.left-8||ev.clientX>r.right+8||ev.clientY<r.top-8||ev.clientY>r.bottom+8};
 c.addEventListener('pointermove',ev=>{c.classList.toggle('out',!!CDR&&CDR.m=='mv'&&CDR.pushed&&out(ev))});
 c.addEventListener('pointerup',ev=>{c.classList.remove('out');if(CDR&&CDR.m=='mv'&&CDR.pushed&&out(ev)){const k=CS;CDR=null;if(k>=0){CU.el.splice(k,1);CS=-1;CDIRTY=true;cuAll();toast('Usunięto element (cofniesz przyciskiem ↶)')}}},true)})();

function cuShape(k){const e=CU.el[CS];if(!e)return;cuPush();e.alt=false;if(k==0)e.r=0;else if(k==1)e.r=14;else if(k==2){const m=Math.min(e.w,e.h);e.w=e.h=m;e.r=Math.round(m/2)}else if(k==3){const m=Math.min(e.w,e.h);e.w=e.h=m;e.r=0;e.alt=true}cuAll()}

const PICC={},PICL={};
function cuMix(a,b,t){const p=s=>[1,3,5].map(i=>parseInt(s.slice(i,i+2),16)),A=p(a),B=p(b);return '#'+A.map((v,i)=>Math.round(v+(B[i]-v)*t).toString(16).padStart(2,'0')).join('')}
function cuGrad(e,t){t=Math.max(0,Math.min(1,t));const c=e.c||'#19b8ff',b=e.b||c;if(e.f)return t<.5?cuMix(c,e.f,t*2):cuMix(e.f,b,(t-.5)*2);return cuMix(c,b,t)}
function cuPicFetch(id){fetch('/api/cpic?id='+id+'&t='+Date.now()).then(r=>r.ok?r.arrayBuffer():null).then(b=>{if(!b||b.byteLength<8)return;{const u8=new Uint8Array(b,0,2);if(u8[0]==0xFF&&u8[1]==0xD8){const I=new Image();I.onload=()=>{PICC[id]=I;cuDraw();try{cuPSetFill()}catch(e){}};I.src=URL.createObjectURL(new Blob([b],{type:'image/jpeg'}));return}}const h=new Uint16Array(b.slice(0,4)),W=h[0],H=h[1],u=new Uint16Array(b.slice(4)),c=document.createElement('canvas');c.width=W;c.height=H;const x=c.getContext('2d'),im=x.createImageData(W,H);for(let i=0;i<W*H;i++){const v=u[i];im.data[i*4]=((v>>11)&31)*255/31;im.data[i*4+1]=((v>>5)&63)*255/63;im.data[i*4+2]=(v&31)*255/31;im.data[i*4+3]=255}x.putImageData(im,0,0);const I=new Image();I.onload=()=>{PICC[id]=I;cuDraw()};I.src=c.toDataURL()}).catch(()=>{})}
let CPADD=0;

function cuDOpt(e){const used=new Set(),op=k=>{used.add(k);return CD[k]?`<option value=${k}${e.d==k?' selected':''}>${CD[k][0]}</option>`:''};let o=CDG.map(g=>`<optgroup label="${g[0]}">${g[1].map(op).join('')}</optgroup>`).join('');const rest=Object.keys(CD).filter(k=>!used.has(k));if(rest.length)o+='<optgroup label="Inne">'+rest.map(op).join('')+'</optgroup>';return o}
function cuPre(v){const e=CU.el[CS];if(!e)return;cuSet('pre',String(v).trim());if(!e.pre)delete e.pre;cuDraw();cuProp()}
function cuPreBox(e){if(e.d=='rem')return '';const p=e.pre||'',t=fpDef(e.d,e.s);return `<div class=fbx><b>🏷 Napis przed wartością</b><div class="r np"><input type=text maxlength=24 placeholder="bez napisu, np. ${q_(t)}" value="${q_(p)}" onchange="cuPre(this.value)">${t&&p!=t?`<button onclick="cuPre('${q_(t)}')">＋ ${esc(t)}</button>`:''}${p?'<button onclick="cuPre(\'\')" title="Usuń napis">✕</button>':''}</div></div>`}
function cuDEx(e){if(e.d=='wclock')return `<label class=pf style="width:100%">Miasto<select onchange="cuSet('s',this.value)">${Object.keys(WCT).map(k=>`<option value=${k}${(e.s||'lon')==k?' selected':''}>${WCT[k][0]}</option>`).join('')}</select></label><small style="color:var(--m);width:100%">Godzina w tym mieście (format 24 h, czas letni liczy się sam). Opis miasta dodaj osobnym napisem.</small>`;if(FBX(e))return fbBox(e,'cuFb',1);return ''}
function cuSegW(e){const H=Math.max(16,Math.min(160,e.h||60)),th=Math.max(2,H/9),dw=H*.52,g=th*.9,cw=th*1.9,nd=e.al?6:4,nc=e.al?2:1;return Math.round(nd*dw+nc*cw+(nd+nc-1)*g)}
function cuSegDraw(x,e){const H=Math.max(16,Math.min(160,e.h||60)),th=Math.max(2,H/9),dw=H*.52,g=th*.9,cw=th*1.9,now=new Date(),dg=[now.getHours(),now.getMinutes(),now.getSeconds()].flatMap(v=>[Math.floor(v/10),v%10]),M=[63,6,91,79,102,109,125,7,127,111],on=e.c||'#19b8ff',off=e.b||null,hh=H/2,vh=hh-th*.9,vy=th*.6,vy2=hh+th*.3;const rr=(a,b,w,h,c)=>{x.fillStyle=c;x.beginPath();if(x.roundRect)x.roundRect(e.x+a,e.y+b,w,h,th*.3);else x.rect(e.x+a,e.y+b,w,h);x.fill()};let ox=0;for(let p=0;p<(e.al?3:2);p++){if(p){const cx=ox+(cw-th)/2;rr(cx,H*.3-th/2,th,th,on);rr(cx,H*.7-th/2,th,th,on);ox+=cw+g}for(let k=0;k<2;k++){const m=M[dg[p*2+k]],S=[[th*.5,0,dw-th,th],[dw-th,vy,th,vh],[dw-th,vy2,th,vh],[th*.5,H-th,dw-th,th],[0,vy2,th,vh],[0,vy,th,vh],[th*.5,hh-th/2,dw-th,th]];S.forEach((q,i)=>{if((m>>i)&1)rr(ox+q[0],q[1],q[2],q[3],on);else if(off)rr(ox+q[0],q[1],q[2],q[3],off)});ox+=dw+g}}}
function cuLR(v){const e=CU.el[CS];if(!e)return;cuPush();e.r=v<0?Math.floor((e.w||70)/2):v;CDIRTY=true;cuProp();cuDraw()}
function cuPid(e){return (e.ids&&e.ids.length)?e.ids[Math.min(e.pv||0,e.ids.length-1)]:e.id}
function cuPAdd(add){const e=CU.el[CS];if(!e||e.t!='pic')return;if(add&&(e.ids?e.ids.length:1)>=CUPICS){toast('Maksymalnie '+CUPICS+' zdjęć w jednym oknie');return}CPADD=add;$('#cupf').click()}
async function cuPicUp(f,add){const e=CU.el[CS];if(!f||!e||e.t!='pic')return;f=await heicFix(f);if(!f)return;
 const url=URL.createObjectURL(f),im=new Image();im.onload=async()=>{
  const kk0=Math.min(1,480/im.naturalWidth,320/im.naturalHeight),kc=Math.max(Math.max(8,e.w||160)/im.naturalWidth,Math.max(8,e.h||160)/im.naturalHeight),kr=Math.min(kk0,kc),RAWOK=(Math.max(8,Math.round(im.naturalWidth*kr))*Math.max(8,Math.round(im.naturalHeight*kr))*2+4)<=160*1024,kk=RAWOK?kr:kk0,W=Math.max(8,Math.round(im.naturalWidth*kk)),H=Math.max(8,Math.round(im.naturalHeight*kk)),c=document.createElement('canvas');c.width=W;c.height=H;const x=c.getContext('2d');   // RAWOK: zdjecie gotowe w rozmiarze okna (surowe, bez rozpakowywania na radiu)
  let sc=im,sw=im.naturalWidth,sh=im.naturalHeight;while(sw/2>=W&&sh/2>=H){const t=document.createElement('canvas');t.width=Math.ceil(sw/2);t.height=Math.ceil(sh/2);const tx=t.getContext('2d');tx.imageSmoothingEnabled=true;tx.imageSmoothingQuality='high';tx.drawImage(sc,0,0,t.width,t.height);sc=t;sw=t.width;sh=t.height}   // zmniejszanie schodkowe = ostre i gladkie zdjecie
  x.fillStyle='#000';x.fillRect(0,0,W,H);x.imageSmoothingEnabled=true;x.imageSmoothingQuality='high';x.drawImage(sc,0,0,W,H);
  let jb=null;const lim=85*1024;if(!RAWOK)for(let q=.8;q>=.38;q-=.06){jb=await new Promise(r=>c.toBlob(r,'image/jpeg',q));if(!jb||jb.size<=lim)break}   // duze okno: JPEG; reszta: surowe piksele
  const fd=new FormData();
  if(jb&&jb.size>100)fd.append('f',jb,'pic.bin');
  else{const d=x.getImageData(0,0,W,H).data,o=new Uint16Array(2+W*H),by=[0,8,2,10,12,4,14,6,3,11,1,9,15,7,13,5];o[0]=W;o[1]=H;for(let yy=0;yy<H;yy++)for(let xx=0;xx<W;xx++){const i=yy*W+xx,t=(by[((yy&3)<<2)|(xx&3)]+.5)/16,r5=Math.min(31,(d[i*4]/8+t)|0),g6=Math.min(63,(d[i*4+1]/4+t)|0),b5=Math.min(31,(d[i*4+2]/8+t)|0);o[2+i]=(r5<<11)|(g6<<5)|b5}fd.append('f',new Blob([o.buffer]),'pic.bin')}
  if(add&&!e.ids&&!PICC[e.id])add=0;let tid=cuPid(e);if(add){const used=new Set(e.ids||[e.id]);do{tid=1+Math.floor(Math.random()*9000)}while(used.has(tid))}
  try{const r=await fetch('/api/cpic?id='+tid,{method:'POST',body:fd});if(!r.ok)throw new Error(await r.text());
   if(add){e.ids=(e.ids&&e.ids.length?e.ids:[e.id]).concat(tid);e.pv=e.ids.length-1}
   if(e.ids&&e.ids.length)e.id=e.ids[0];
   PICC[tid]=im;PICL[tid]=1;CDIRTY=true;toast('Zdjęcie wgrane do radia ('+W+'×'+H+(jb&&jb.size>100?', '+Math.round(jb.size/1024)+' KB':'')+')');cuDraw();cuPSetFill()}catch(er){toast((er&&er.message)?('Nie udało się wgrać zdjęcia: '+er.message):'Nie udało się wgrać zdjęcia')}};
 im.onerror=()=>toast('To nie jest obraz');im.src=url}
function cuPSetFill(){const b=$('#cupset'),e=CU.el[CS];if(!b||!e||e.t!='pic')return;const L=(e.ids&&e.ids.length)?e.ids:[e.id],pv=Math.min(e.pv||0,L.length-1),many=L.length>1;{const c=$('#cupcnt');if(c)c.textContent='Zdjęcia: '+L.length+' / '+CUPICS+(L.length>CUPICS?' – radio pokazuje pierwsze '+CUPICS+', resztę usuń (✕)':'')}
 b.innerHTML=L.map((id,i)=>{const im=PICC[id];if(!im&&!PICL[id]){PICL[id]=1;cuPicFetch(id)}const fav=e.fv==id;return `<div class="pth${i==pv?' on':''}${fav?' fav':''}"><div class=pti onclick="cuPPv(${i})" title="Pokaż w podglądzie">${im&&im.src?`<img src="${im.src}">`:'<small style="color:var(--m)">…</small>'}${fav?'<i class=pin>⭐</i>':''}</div>${many?`<div class=ptb><button title="Przesuń w lewo (kolejność zdjęć)" onclick="cuPMv(${i},-1)"${i==0?' disabled':''}>◀</button><button class="${fav?'on':''}" title="${fav?'Odepnij – zdjęcia znowu zmieniają się wg ustawień':'Przypnij – tylko to zdjęcie będzie się wyświetlać'}" onclick="cuPFav(${i})">★</button><button title="Przesuń w prawo" onclick="cuPMv(${i},1)"${i==L.length-1?' disabled':''}>▶</button><button title="Usuń to zdjęcie" onclick="cuPDel(${i})">✕</button></div>`:''}</div>`}).join('');
 if(e.ps>0&&e.ps<10){e.ps=10;CDIRTY=true}   // najkrotszy czas zmiany zdjec: 10 s
 const sl=$('#cupsec');if(sl)sl.value=String(e.ps||0);cuMem()}
function cuPMv(i,d){const e=CU.el[CS];if(!e||!e.ids)return;const j=i+d;if(j<0||j>=e.ids.length)return;cuPush();[e.ids[i],e.ids[j]]=[e.ids[j],e.ids[i]];if((e.pv||0)==i)e.pv=j;else if((e.pv||0)==j)e.pv=i;e.id=e.ids[0];CDIRTY=true;cuDraw();cuPSetFill()}
function cuPFav(i){const e=CU.el[CS];if(!e)return;const L=(e.ids&&e.ids.length)?e.ids:[e.id],id=L[i];cuPush();if(e.fv==id){delete e.fv;toast('Odpięte – zdjęcia zmieniają się wg ustawienia „Zmiana zdjęcia co”')}else{e.fv=id;e.pv=i;toast('Przypięte ⭐ – to zdjęcie wyświetla się cały czas')}CDIRTY=true;cuDraw();cuPSetFill()}
function cuPPv(i){const e=CU.el[CS];if(!e)return;e.pv=i;cuDraw();cuProp();cuPSetFill()}
function cuPDel(i){const e=CU.el[CS];if(!e||!e.ids||e.ids.length<2)return;cuPush();if(e.fv==e.ids[i])delete e.fv;e.ids.splice(i,1);e.pv=0;e.id=e.ids[0];CDIRTY=true;cuDraw();cuPSetFill()}
function cuDim(v){const e=CU.el[CS];if(!e)return;e.dm=+v;const b=$('#cudmv');if(b)b.textContent=v+'%';CDIRTY=true;cuDraw()}
function cuPK(v){const e=CU.el[CS];if(!e)return;if(+v<0)delete e.pk;else e.pk=+v;CDIRTY=true;cuDraw()}
function cuPCopy(){const e=CU.el[CS];if(!e||e.t!='pic')return;const L=(e.ids&&e.ids.length)?e.ids.slice():[e.id];let n=0;cuPush();CU.el.forEach(q=>{if(q===e||q.t!='pic'||q.bgp||(q.pg||1)==(e.pg||1))return;q.ids=L.slice(0,CUPICS);q.id=L[0];q.pv=0;q.ps=e.ps||0;if(e.fv)q.fv=e.fv;else delete q.fv;n++});CDIRTY=true;cuDraw();toast(n?'Zestaw skopiowany do '+n+' okien na innych stronach':'Na innych stronach nie ma okien ze zdjęciami – najpierw dodaj tam „Własne zdjęcie”')}
async function cuMem(){const b=$('#cumem');if(!b)return;try{const d=await(await fetch('/api/fsinfo')).json();if(!d.total)return;const fr=d.total-d.used,pc=Math.round(d.used*100/d.total);b.innerHTML=`<div style="font-size:12px;color:var(--m);margin:4px 0 2px">Pamięć radia na zdjęcia i pliki: wolne <b style="color:${fr<300000?'#ff5b5b':'var(--t)'}">${(fr/1048576).toFixed(2)} MB</b> z ${(d.total/1048576).toFixed(1)} MB${fr<300000?' – prawie pełna!':''}</div><div style="height:8px;border-radius:6px;background:#10203a;overflow:hidden"><div style="height:100%;width:${pc}%;background:linear-gradient(90deg,#19b8ff,${pc>85?'#ff5b5b':'#ff9f1a'})"></div></div>`}catch(e){}}
function cuWxBg(v){const e=CU.el[CS];if(!e)return;e.alt=v=='1';if(e.alt&&!e.b)e.b='#050c1e';CDIRTY=true;cuAll()}
function cuPSec(v){const e=CU.el[CS];if(!e)return;e.ps=+v;CDIRTY=true}
{const _cp=cuProp;cuProp=function(){_cp();cuPSetFill()}}
function cuBgPic(){let i=CU.el.findIndex(e=>e.t=='pic'&&e.bgp&&(e.pg||1)==CP);cuPush();if(i<0){CU.el.unshift({t:'pic',x:0,y:0,w:480,h:320,r:0,id:1+Math.floor(Math.random()*9000),bgp:1,pg:CP});i=0}CS=i;cuAll();CPADD=0;setTimeout(()=>$('#cupf')&&$('#cupf').click(),50)}
function cuBgDel(){const i=CU.el.findIndex(e=>e.t=='pic'&&e.bgp&&(e.pg||1)==CP);if(i<0){toast('Ta strona nie ma zdjęcia w tle');return}cuPush();CU.el.splice(i,1);CS=-1;CDIRTY=true;cuAll()}

async function cleanGo(){const o=$('#cleanres');o.textContent='Czyszczę…';try{const r=await fetch('/api/clean',{method:'POST'});if(!r.ok)throw 0;const j=await r.json();o.textContent=j.n?('Usunięto '+j.n+' plików, odzyskano '+Math.round(j.bytes/1024)+' KB. Wolne miejsce: '+(j.free/1048576).toFixed(1)+' MB.'):('Nic do usunięcia. Wolne miejsce: '+(j.free/1048576).toFixed(1)+' MB.')}catch(e){o.textContent='Nie udało się wyczyścić'}}

const MIM={};
function cuMask(n,c){const k=n+c;if(MIM[k])return MIM[k].ok?MIM[k].c:null;const it=ICM.find(i=>i[0]==n);if(!it)return null;const im=new Image(),o={ok:false,c:document.createElement('canvas')};MIM[k]=o;o.c.width=o.c.height=40;im.onload=()=>{const x=o.c.getContext('2d');x.fillStyle=c;x.fillRect(0,0,40,40);x.globalCompositeOperation='destination-in';x.drawImage(im,0,0);o.ok=true;cuDraw()};im.src=it[3];return null}

function cuOptToggle(){$('#cuopt').classList.toggle('hide')}

function cuHome(){showScr(0)}
function cuFree(){const e=CU.el[CS];if(!e)return;cuPush();e.free=!e.free;if(!e.free)cuClamp(e);cuProp();cuDraw();cuLS()}
function cuClamp(e){if(!e||e.free||!$('#cuedge')||!$('#cuedge').checked)return;const b=cuBox(e);let dx=0,dy=0;if(b[2]>480||b[0]<0)dx=-b[0];else if(b[0]+b[2]>480)dx=480-b[0]-b[2];if(b[3]>320||b[1]<0)dy=-b[1];else if(b[1]+b[3]>320)dy=320-b[1]-b[3];if(!dx&&!dy)return;e.x+=dx;e.y+=dy;if(e.t=='line'){e.x2+=dx;e.y2+=dy}}
function cuClampG(ids){const L=ids.map(i=>CU.el[i]).filter(e=>e&&!e.free);if(!L.length||!$('#cuedge').checked)return;if(L.length==1){cuClamp(L[0]);return}let x0=1e9,y0=1e9,x1=-1e9,y1=-1e9;L.forEach(e=>{const b=cuBox(e);x0=Math.min(x0,b[0]);y0=Math.min(y0,b[1]);x1=Math.max(x1,b[0]+b[2]);y1=Math.max(y1,b[1]+b[3])});let dx=0,dy=0;if(x0<0)dx=-x0;else if(x1>480)dx=480-x1;if(y0<0)dy=-y0;else if(y1>320)dy=320-y1;if(!dx&&!dy)return;L.forEach(e=>{e.x+=dx;e.y+=dy;if(e.t=='line'){e.x2+=dx;e.y2+=dy}})}
let cuLT2=0;function cuLS(){if(cuLT2)return;cuLT2=setTimeout(()=>{cuLT2=0;cuList()},120)}
function cuPads(e){return `<div class=f style="margin-top:10px"><button onclick="cuGroup()" title="Zaznacz kilka elementów (Ctrl/Shift + klik albo ramka na pustym miejscu), potem Grupuj: będą się ruszać razem">🔗 Grupuj</button><button onclick="cuUngroup()">⛓ Rozgrupuj</button><small style="color:var(--m);width:100%">Zaznacz kilka elementów (Ctrl/Shift + klik albo ramka na pustym miejscu), potem Grupuj.</small></div>`}
async function cuShotRadio(){try{const r=await fetch('/api/screen?full=1',{cache:'no-store'});if(!r.ok)throw 0;const u=new Uint16Array(await r.arrayBuffer()),W=480,H=320;if(u.length<W*H)throw 0;const c=document.createElement('canvas');c.width=W;c.height=H;const x=c.getContext('2d'),im=x.createImageData(W,H);for(let i=0;i<W*H;i++){const v=u[i];im.data[i*4]=((v>>11)&31)*255/31;im.data[i*4+1]=((v>>5)&63)*255/63;im.data[i*4+2]=(v&31)*255/31;im.data[i*4+3]=255}x.putImageData(im,0,0);const a=document.createElement('a');a.download='ekran_z_radia.png';a.href=c.toDataURL('image/png');a.click();toast('Zapisano obraz z radia')}catch(e){toast('Nie udało się pobrać obrazu z radia')}}
(()=>{const _p=cuProp;cuProp=function(){_p();const b=$('#cuprop');if(!b)return;const f=b.querySelector('.f');if(!f||f.dataset.grp)return;f.dataset.grp=1;const L=[...f.children].filter(c=>c.classList&&c.classList.contains('pf'));if(!L.length)return;const G={p:[],w:[],c:[]};L.forEach(l=>{const t=l.textContent.trim();if(/^([↔↕⟷⟺]|Pozycja|Początek|Koniec|Szerokość|Wysokość)/.test(t))G.p.push(l);else if(l.classList.contains('pfc')||l.querySelector('input[type=color]'))G.c.push(l);else G.w.push(l)});const mk=(n,a)=>{if(!a.length)return null;const d=document.createElement('div');d.className='cg'+(n[0]=='P'?' cgp':n[0]=='W'?' cgw':'');d.innerHTML='<h4>'+n+'</h4><div class=cgg></div>';const g=d.lastChild;a.forEach(x=>g.appendChild(x));return d};[mk('Położenie i rozmiar',G.p),mk('Właściwości',G.w),mk('Kolory',G.c)].filter(Boolean).reverse().forEach(d=>f.insertBefore(d,f.firstChild))}})();
{const _bd=cuBarDraw;cuBarDraw=function(x,e){if(!e.vt)return _bd(x,e);const t=Object.assign({},e,{x:-e.h/2,y:-e.w/2,w:e.h,h:e.w});x.save();x.translate(e.x+e.w/2,e.y+e.h/2);x.rotate(-Math.PI/2);_bd(x,t);x.restore()}}
function cuNudge(dx,dy,sz,ev){const ids=(CMS.size>1&&CMS.has(CS)?[...CMS]:[CS]).filter(i=>CU.el[i]&&!CU.el[i].lock);if(!ids.length)return;cuPush();const st=ev&&ev.shiftKey?10:(CGRID.snap?CGRID.n:1);ids.forEach(i=>{const e=CU.el[i];if(!sz){e.x+=dx*st;e.y+=dy*st;if(e.t=='line'){e.x2+=dx*st;e.y2+=dy*st}}else if(e.t=='line'){}else if(e.t=='img'||e.t=='wx'){e.s=Math.max(12,Math.min(200,(e.s||32)+(dx||dy)*st))}else if(e.w!==undefined){if(dx)e.w=Math.max(1,Math.min((e.t=='aclk'||(e.t=='slogo'||e.t=='cover'))?240:480,e.w+dx*st));if(dy&&e.h!==undefined&&e.t!='text'&&e.t!='data')e.h=Math.max(1,Math.min(e.t=='eq'?160:320,e.h+dy*st));if(e.t=='vinyl'||e.t=='aclk'||e.t=='arc'||(e.t=='slogo'||e.t=='cover'))e.h=e.w=dx?e.w:Math.max(1,e.w+dy*st)}});cuClampG(ids);CDIRTY=true;cuProp();cuDraw();cuList()}
function cuGroup(){const ids=[...CMS].filter(i=>CU.el[i]);if(ids.length<2){toast('Zaznacz najpierw kilka elementów (Ctrl lub Shift + klik, albo ramka na pustym miejscu)');return}cuPush();const g='g'+Date.now().toString(36);ids.forEach(i=>CU.el[i].g=g);CDIRTY=true;toast('Zgrupowano '+ids.length+' elementów: ruszają się razem');cuList();cuDraw()}
function cuUngroup(){const e=CU.el[CS];if(!e||!e.g){toast('Ten element nie jest w grupie');return}cuPush();const g=e.g;CU.el.forEach(x=>{if(x.g==g)delete x.g});CMS=new Set([CS]);CDIRTY=true;toast('Rozgrupowano');cuList();cuDraw()}
function cuGrpSet(k){const e=CU.el[k];return e&&e.g?new Set(CU.el.map((x,i)=>i).filter(i=>CU.el[i].g==e.g)):new Set([k])}
let CBOX=null;
const CGRID={snap:false,show:false,n:10};
function cuGrid(){CGRID.snap=$('#cugs').checked;CGRID.show=$('#cugv').checked;CGRID.n=+$('#cugn').value;cuDraw()}
function cuAl(k){const e=CU.el[CS];if(!e)return;const b=cuBox(e);let dx=0,dy=0;
 if(k=='l')dx=-b[0];else if(k=='ch')dx=Math.round((480-b[2])/2-b[0]);else if(k=='r')dx=480-b[2]-b[0];else if(k=='t')dy=-b[1];else if(k=='cv')dy=Math.round((320-b[3])/2-b[1]);else if(k=='b')dy=320-b[3]-b[1];
 cuPush();e.x+=dx;e.y+=dy;if(e.t=='line'){e.x2+=dx;e.y2+=dy}cuAll()}
(()=>{const c=$('#cuc');c.addEventListener('pointermove',()=>{if(!CDR||!CGRID.snap||!CDR.pushed)return;const e=CU.el[CS];if(!e)return;const n=CGRID.n,q=v=>Math.round(v/n)*n;
 if(CDR.m=='mv'){e.x=q(e.x);e.y=q(e.y);if(e.t=='line'){const o=JSON.parse(CDR.o);e.x2=e.x+(o.x2-o.x);e.y2=e.y+(o.y2-o.y)}}
 else if(CDR.m=='se'){if(e.w!==undefined&&e.t!='img'){e.w=Math.max(n,q(e.w));if(e.h!==undefined&&e.t!='text'&&e.t!='data')e.h=Math.max(n,q(e.h))}}
 else if(CDR.m=='p1'){e.x=q(e.x);e.y=q(e.y)}else if(CDR.m=='p2'){e.x2=q(e.x2);e.y2=q(e.y2)}
 cuProp();cuDraw()})})();
{const c=$('#cuc');c.addEventListener('pointermove',()=>{if(!CDR||!CDR.pushed||CDR.m=='box')return;const ids=CDR.os?Object.keys(CDR.os).map(Number):[CS];cuClampG(ids);cuDraw();cuLS()})}
{const _d=cuDraw;cuDraw=function(){_d();if(CBOX){const x=$('#cuc').getContext('2d');x.save();x.setLineDash([4,3]);x.strokeStyle='#19b8ff';x.fillStyle='rgba(25,184,255,.12)';x.lineWidth=1;x.strokeRect(CBOX[0],CBOX[1],CBOX[2]-CBOX[0],CBOX[3]-CBOX[1]);x.fillRect(CBOX[0],CBOX[1],CBOX[2]-CBOX[0],CBOX[3]-CBOX[1]);x.restore()}if(!CGRID.show)return;const x=$('#cuc').getContext('2d'),n=CGRID.n;x.save();x.strokeStyle='rgba(255,255,255,.12)';x.lineWidth=1;x.beginPath();for(let i=n;i<480;i+=n){x.moveTo(i+.5,0);x.lineTo(i+.5,320)}for(let j=n;j<320;j+=n){x.moveTo(0,j+.5);x.lineTo(480,j+.5)}x.stroke();x.restore()}}

function cuZoom(){document.documentElement.style.setProperty('--cuz',$('#cuz').value);setTimeout(cuFit,30)}
function cuFit(){const c=$('#cuc');if(!c)return;const cul=c.parentElement;if(!cul||!cul.offsetHeight)return;c.style.removeProperty('width');const cs=getComputedStyle(cul);let oth=0,n=0;[...cul.children].forEach(ch=>{if(ch!==c&&ch.offsetHeight){const m=getComputedStyle(ch);oth+=ch.offsetHeight+(parseFloat(m.marginTop)||0)+(parseFloat(m.marginBottom)||0);n++}});const av=cul.clientHeight-(parseFloat(cs.paddingTop)||0)-(parseFloat(cs.paddingBottom)||0)-oth-(parseFloat(cs.rowGap)||0)*n-8;const w=c.getBoundingClientRect().width;if(av>60&&w/1.5>av)c.style.setProperty('width',Math.floor(av*1.5)+'px','important')}
addEventListener('resize',()=>setTimeout(cuFit,40));try{new MutationObserver(()=>setTimeout(cuFit,40)).observe(document.body,{attributes:true,attributeFilter:['class']})}catch(e){}

let SCRS={on:0,p:1,n:1,has:0};
document.addEventListener('wheel',ev=>{const t=ev.target;if(!(t instanceof HTMLInputElement)||t.type!='number'||!t.closest('#cuprop'))return;ev.preventDefault();let v=(parseFloat(t.value)||0)+(ev.deltaY<0?1:-1)*(ev.shiftKey?10:1);if(t.min!=='')v=Math.max(+t.min,v);if(t.max!=='')v=Math.min(+t.max,v);t.value=v;t.dispatchEvent(new Event('input',{bubbles:true}));t.dispatchEvent(new Event('change',{bubbles:true}))},{passive:false});
function scrSwHtml(ns){const n=Math.max(SCRS.n||1,CU.pages||1),c=n>2;let h=`<span>${c?'Ekran:':'Ekran radia:'}</span>`+(ns?`<button class=hm0 data-v=0 title="Ekran główny radia (standardowy)" onclick="showScr(0)">🏠</button>`:`<button data-v=0 title="Ekran standardowy" onclick="showScr(0)">${c?'Std':'Standardowy'}</button>`);cuPgL(n).forEach(i=>h+=`<button data-v=${i} title="${cuPgNm(i)}" onclick="showScr(${i})">${i==CUWORK?(c?'🛠':'🛠 Kreator'):c?i:'Strona '+i}</button>`);return h}
function scrSwDraw(){try{cuPn()}catch(e){}document.querySelectorAll('.scrsw').forEach(sw=>{sw.classList.toggle('cm',Math.max(SCRS.n||1,CU.pages||1)>2);sw.innerHTML=scrSwHtml(!!sw.closest('.cutb'));sw.querySelectorAll('button').forEach(b=>b.classList.toggle('on',SCRS.on?(+b.dataset.v==SCRS.p):b.dataset.v=='0'))})}
function scrApply(s){const ch=s.on!=SCRS.on||s.p!=SCRS.p||s.n!=SCRS.n;SCRS=s;CU.on=!!s.on;const c=$('#cuon');if(c)c.checked=!!s.on;if(ch){scrSwDraw();if(s.on&&s.p>=1&&s.p!=CP&&cuHas(s.p)&&$('#cuc')&&$('#cuc').offsetParent){CP=s.p;CS=-1;CMS=new Set();cuAll()}if($('#cols2'))loadCols();if(typeof lvGet=='function'&&T==3)setTimeout(lvGet,500)}return ch}
async function scrPoll(){if(document.hidden)return;try{const r=await fetch('/api/scr/state',{cache:'no-store'});if(r.ok)scrApply(await r.json())}catch(e){}}
async function showScr(p){try{const r=await fetch('/api/scr/show?p='+p,{method:'POST'});if(r.status==409){toast('Najpierw zapisz własny ekran w kreatorze („Zapisz i pokaż na radiu”)');scrSwDraw();return}if(!r.ok)throw 0;const s=await r.json();SCRS={on:0,p:1,n:1,has:0,...SCRS};scrApply(s);scrSwDraw();if(p>=1&&s.on&&s.p==p&&$('#cuc')&&CU.el.length&&cuHas(p)){CP=p;CS=-1;cuAll()}if($('#cols2'))loadCols();if(typeof lvGet=='function')setTimeout(lvGet,600)}catch(e){toast('Nie udało się przełączyć ekranu')}}
{const _sb=subBar;subBar=function(i,g){_sb(i,g);const b=$('#subt');if(!b)return;b.querySelectorAll('.scrsw').forEach(e=>e.remove());if(i==3&&g=='a'){scrSwDraw();scrPoll()}}}

// ---- jedno menu ze wszystkimi funkcjami po lewej (komputer) ----
const UM=[['Radio',[['📻','Radio','h',-1,''],['⭐','Moje stacje','m',1,''],['🌤️','Pogoda','w',3,'w'],['📶','Wi-Fi','n',3,'n']]],
['Wygląd radia',[['🧩','Ekran główny','ly',3,'a'],['🎚','Kolory radia','col',3,'a'],['🛠','Własny ekran','cu',3,'a']]],
['System',[['💾','Zapis i kopia','bk',4,''],['⬆','Aktualizacja','up',4,''],['🔌','Pierwsza instalacja','fi',4,''],['🎂','Przypomnienia','rm',4,''],['📊','Status','st',4,''],['📜','Komunikaty','lg',4,'']]]];
function umGo(k,i,g){if(i==3&&g=='a'||i==4){if(T!=i||CURG!=g)tab(i,g);subPick(k)}else tab(i,g);umMark()}
function umAct(){if(T<0)return 'h';if(T==1)return 'm';if(T==3&&CURG=='w')return 'w';if(T==3&&CURG=='n')return 'n';if(T==3&&CURG=='a'){const ph=document.querySelector('#s3>[data-sub=ph]');if(ph&&!ph.classList.contains('hide')&&!ph.classList.contains('hide0'))return 'ly'}const sec=$('#s'+T);if(!sec)return '';const v=[...sec.querySelectorAll(':scope>[data-sub]')].find(e=>!e.classList.contains('hide')&&(T!=3||e.dataset.g==CURG));return v?v.dataset.sub:''}
function umMark(){const k=umAct();document.querySelectorAll('#subt>button.tile').forEach(x=>x.classList.toggle('on',x.dataset.s==k))}
function umBuild(){if(innerWidth<=900)return;let b=$('#subt');const sw=b&&b.querySelector('.scrsw');if(!b){b=document.createElement('div');b.id='subt';b.className='tiles'}
 b.removeAttribute('style');
 b.innerHTML=UM.map(g=>'<div class=cath>'+g[0]+'</div>'+g[1].map(x=>`<button class=tile data-s=${x[2]} onclick="umGo('${x[2]}',${x[3]},'${x[4]}')"><i>${x[0]}</i><b>${x[1].toUpperCase()}</b></button>`).join('')).join('');
 if(sw)b.querySelector('[data-s=cu]').after(sw);
 document.body.insertBefore(b,$('main'));document.body.classList.add('subside');umMark()}

function phNote(){const c=document.querySelector('#s3>[data-sub=ph]');if(!c)return;let n=$('#phnote');if(!n){n=document.createElement('div');n.id='phnote';n.className='card';n.style.cssText='margin:0 0 10px;padding:10px 14px;border-color:var(--o)';c.insertBefore(n,c.firstChild)}
 const on=SCRS&&SCRS.on;n.style.display=on?'':'none';n.innerHTML=on?'<b>Radio pokazuje teraz własny ekran (strona '+(SCRS.p||1)+').</b> <span style="color:var(--m);font-size:13px">Zdjęcia i tło poniżej dotyczą tylko ekranu standardowego. Zdjęcia własnych stron ustawiasz osobno dla każdej strony w kreatorze: „Własne zdjęcie” (zestaw zdjęć i czas zmiany) oraz „Zdjęcie w tle tej strony”.</span>':''}
{const _sp=subPick;subPick=function(k){_sp(k);if(k=='ph')phNote()}}
{const _sd=scrSwDraw;scrSwDraw=function(){_sd();try{povShow()}catch(e){}try{if(!$('#phnote')||$('#phnote').offsetParent!==null||true)phNote()}catch(e){}}}

function mgTabs(k){document.querySelectorAll('#s3>[data-sub=ly],#s3>[data-sub=ph]').forEach(c=>{const h=c.dataset.sub=='ly'?(c.querySelector('#lyw>.lr')||c):c;let t=h.querySelector(':scope>.mgt');if(!t){t=document.createElement('div');t.className='mgt';h.insertBefore(t,h.firstChild)}
 t.innerHTML='<button class="'+(c.dataset.sub=='ly'?'on':'')+'" onclick="subPick(\'ly\')">🧩 Elementy i położenie</button><button class="'+(c.dataset.sub=='ph'?'on':'')+'" onclick="subPick(\'ph\')">🖼 Zdjęcia i tło</button>'})}
(()=>{const _p=cuProp;cuProp=function(){_p();const b=$('#cuprop');if(!b)return;b.querySelectorAll('.cgg>.pf').forEach(l=>{if(l.querySelector('select,input[type=range],textarea')||(l.getAttribute('style')||'').includes('100%'))l.classList.add('wide')})}})();
{const _sp2=subPick;subPick=function(k){_sp2(k);const lp=$('#lvpn');if(lp)lp.style.display=k=='col'?'':'none';if(k=='ly'||k=='ph'){mgTabs(k);try{umMark()}catch(e){}}}}
{const _s2=subBar;subBar=function(i,g){_s2(i,g);umBuild()}}
umBuild();
setInterval(scrPoll,3000);scrPoll();
{const _co=cuOpen;cuOpen=async function(){await clmLoad();await _co();if((CU.pages||1)>1&&CU.el.some(e=>e.pg===undefined)){CU.el.forEach(e=>{if(e.pg===undefined)e.pg=1});cuAll();toast('Elementy bez przypisania trafiły na stronę 1. Zapisz, żeby radio też to zapamiętało.')}scrSwDraw();setTimeout(cuFit,60);setTimeout(cuFit,400);const z=$('#cuz');if(z){const big=[...z.options].find(o=>o.value=='125');if(big){big.hidden=innerHeight<820;big.disabled=innerHeight<820;if(innerHeight<820&&z.value=='125'){z.value='100';cuZoom()}}}}}
</script></html>)rawliteral";

File upFile; static bool upNoRoom = false, upBad = false; static String upPath;   // upNoRoom: brak miejsca w pamieci plikow, upBad: zapis sie nie udal
static bool fsRoom() { return fsOk && (LittleFS.totalBytes() - LittleFS.usedBytes()) > 180000; }   // zapas na jedno zdjecie (do 160 KB) - wgrywanie bez miejsca urywa plik w polowie
int phUpId = 0;
void cleanLogos() {
  if (!fsOk) return;
  File root = LittleFS.open("/dane/logo"); if (!root) return;
  File f = root.openNextFile();
  std::vector<String> del;
  while (f) {
    String n = f.name(); f.close();
    int sl = n.lastIndexOf('/'); if (sl >= 0) n = n.substring(sl + 1);
    if (n.startsWith("logo_")) {
      int id = n.substring(n.indexOf('_') + 1, n.indexOf('.')).toInt(); bool keep = false;
      for (auto &s : stations) if (s.id == id) keep = true;
      if (!keep) del.push_back("/dane/logo/" + n);
    }
    f = root.openNextFile();
  }
  for (auto &n : del) LittleFS.remove(n);
}
// czyszczenie zbednych plikow: logo usunietych stacji, zdjecia spoza galerii, nieuzywane zdjecia kreatora, resztki wgrywania, stare kopie ustawien
struct CleanRes { int n = 0; size_t bytes = 0; };
static void cleanDir(const char *dir, CleanRes &r, bool (*keep)(const String &)) {
  File root = LittleFS.open(dir); if (!root) return;
  std::vector<String> del; std::vector<size_t> sz;
  File f = root.openNextFile();
  while (f) {
    String n = f.name(); size_t s = f.size(); bool isDir = f.isDirectory(); f.close();
    int sl = n.lastIndexOf('/'); if (sl >= 0) n = n.substring(sl + 1);
    if (!isDir && !keep(n)) { del.push_back(n); sz.push_back(s); }
    f = root.openNextFile();
  }
  for (size_t i = 0; i < del.size(); i++) if (LittleFS.remove(String(dir) + "/" + del[i])) { r.n++; r.bytes += sz[i]; }
}
static int cleanId(const String &n) { int u = n.indexOf('_'), d = n.indexOf('.'); return (u < 0 || d < u) ? -1 : n.substring(u + 1, d).toInt(); }
static bool keepLogo(const String &n) { if (!n.startsWith("logo_")) return true; int id = cleanId(n); for (auto &s : stations) if (s.id == id) return true; return false; }
static std::vector<uint16_t> cuKeep;   // numery zdjec uzywanych przez wszystkie strony zapisanego ekranu (w RAM jest tylko biezaca strona)
static void cuKeepFill() {
  cuKeep.clear(); JsonDocument d; if (deserializeJson(d, storeLoad("scr")) != DeserializationError::Ok) return;
  for (JsonObject o : d["el"].as<JsonArray>()) { if (strcmp(o["t"] | "", "pic")) continue; int a = o["id"] | 0; if (a > 0) cuKeep.push_back((uint16_t)a); a = o["fv"] | 0; if (a > 0) cuKeep.push_back((uint16_t)a); for (JsonVariant iv : o["ids"].as<JsonArray>()) { a = iv | 0; if (a > 0) cuKeep.push_back((uint16_t)a); } }
}
static bool keepPhoto(const String &n) {
  if (n.startsWith("ph_")) return phHas(cleanId(n));
  if (n.startsWith("cu_")) { int id = cleanId(n); for (uint16_t q : cuKeep) if (q == id) return true; for (auto &e : cel) if (e.t == 'u') { if (e.x2 == id) return true; for (int q = 0; q < e.pn; q++) if (e.pids[q] == id) return true; } return false; }
  return true;
}
static bool keepTla(const String &n) { return n != "bg_up.bin"; }
static bool keepRoot(const String &n) {
  if (n.endsWith(".json") && LittleFS.exists("/dane/" + n)) return false;   // stara kopia ustawien sprzed 2.38
  if (n == "bg_up.bin") return false;
  return true;
}
CleanRes cleanFiles() {
  CleanRes r; if (!fsOk) return r; cuKeepFill();
  cleanDir("/dane/logo", r, keepLogo); cleanDir("/dane/zdjecia", r, keepPhoto); cleanDir("/dane/tla", r, keepTla); cleanDir("/", r, keepRoot);
  return r;
}
// przenosi stare pliki z glownego katalogu do folderu /dane (jednorazowo, przy starcie)
void migrateFiles() {
  if (!fsOk) return;
  LittleFS.mkdir("/dane"); LittleFS.mkdir("/dane/zestawy"); LittleFS.mkdir("/dane/logo"); LittleFS.mkdir("/dane/zdjecia"); LittleFS.mkdir("/dane/tla");
  File root = LittleFS.open("/"); File f = root.openNextFile();
  std::vector<String> mv;
  while (f) {
    String n = f.name(); f.close();
    int sl = n.lastIndexOf('/'); if (sl >= 0) n = n.substring(sl + 1);
    if (n.startsWith("logo_") || n.startsWith("ph_") || n == "bg_custom.bin") mv.push_back(n);
    f = root.openNextFile();
  }
  for (auto &n : mv) {
    String d = n.startsWith("logo_") ? "/dane/logo/" : n.startsWith("ph_") ? "/dane/zdjecia/" : "/dane/tla/";
    LittleFS.rename("/" + n, d + n);
  }
}
// ================= zapamietane sieci Wi-Fi (do 6) =================
// Kolejnosc = ostatnio uzywana pierwsza. Po utracie sieci radio najpierw wraca do ostatniej, potem probuje pozostalych, ktore widac w okolicy.
#define WIFI_MAX 6
struct WNet { String s, p; };
static std::vector<WNet> wNets;
static void wLoad() {
  wNets.clear(); Preferences p; if (!p.begin("wifi", true)) return;
  String j = p.isKey("nets") ? p.getString("nets", "") : String(""), s = p.isKey("ssid") ? p.getString("ssid", "") : String(""), ps = p.isKey("pass") ? p.getString("pass", "") : String(""); p.end();
  JsonDocument d;
  if (j.length() && deserializeJson(d, j) == DeserializationError::Ok) for (JsonObject o : d.as<JsonArray>()) { String a = o["s"] | ""; if (a.length() && wNets.size() < WIFI_MAX) wNets.push_back({a, String(o["p"] | "")}); }
  if (wNets.empty() && s.length()) wNets.push_back({s, ps});   // dane z wersji sprzed 2.110
}
static bool wSave() {
  JsonDocument d; JsonArray a = d.to<JsonArray>(); for (auto &n : wNets) { JsonObject o = a.add<JsonObject>(); o["s"] = n.s; o["p"] = n.p; }
  String j; serializeJson(d, j); Preferences p; if (!p.begin("wifi", false)) return false;
  bool ok = p.putString("nets", j) > 0;
  if (ok && wNets.size()) { p.putString("ssid", wNets[0].s); p.putString("pass", wNets[0].p); }   // dla starszych wersji programu
  p.end(); return ok;
}
static int wFind(const String &s) { for (size_t i = 0; i < wNets.size(); i++) if (wNets[i].s == s) return i; return -1; }
static bool wPut(const String &s, const String &ps, bool first) {   // dodaje lub zmienia siec; puste haslo przy znanej sieci = bez zmiany hasla
  WNet n = {s, ps}; int i = wFind(s);
  if (i >= 0) { if (!ps.length()) n.p = wNets[i].p; if (!first) { wNets[i] = n; return wSave(); } wNets.erase(wNets.begin() + i); }
  if (first) wNets.insert(wNets.begin(), n); else wNets.push_back(n);
  while (wNets.size() > WIFI_MAX) wNets.pop_back();
  return wSave();
}
static void wUsed(const String &s) { int i = wFind(s); if (i > 0) { WNet n = wNets[i]; wNets.erase(wNets.begin() + i); wNets.insert(wNets.begin(), n); wSave(); } }
static std::vector<int> wCand(int found) {   // ostatnia siec zawsze (moze byc ukryta), dalej zapamietane, ktore widac
  std::vector<int> c; if (wNets.size()) c.push_back(0);
  for (size_t i = 1; i < wNets.size(); i++) for (int k = 0; k < found; k++) if (WiFi.SSID(k) == wNets[i].s) { c.push_back(i); break; }
  return c;
}
static void wBegin(int i) { WiFi.disconnect(); delay(20); WiFi.begin(wNets[i].s.c_str(), wNets[i].p.length() ? wNets[i].p.c_str() : nullptr); Serial.printf("Wi-Fi: probuje '%s'\n", wNets[i].s.c_str()); }
void wifiTick() {   // wolane z loop(); nic nie robi, dopoki siec dziala, i nigdy nie blokuje petli
  static uint8_t st = 0; static uint32_t lost = 0, at = 0; static std::vector<int> cand; static size_t ci = 0;
  uint32_t n = millis();
  if (WiFi.status() == WL_CONNECTED) {
    if (st) { st = 0; WiFi.setAutoReconnect(true); wUsed(WiFi.SSID()); wxForce = true; if (playingSt >= 0 && !paused && !audio.isRunning()) startStation(playingSt); }
    lost = 0; return;
  }
  if (wNets.empty()) return;
  if (!lost) lost = n ? n : 1;
  if (st == 0) {   // pierwsze 15 s: biblioteka sama wraca do tej samej sieci
    if (n - lost < 15000) return;
    WiFi.setAutoReconnect(false); WiFi.disconnect(); WiFi.scanDelete(); WiFi.scanNetworks(true); st = 1; at = n;
  } else if (st == 1) {
    int c = WiFi.scanComplete(); if (c == WIFI_SCAN_RUNNING && n - at < 15000) return;
    cand = wCand(c > 0 ? c : 0); WiFi.scanDelete(); ci = 0; wBegin(cand[0]); st = 2; at = n;
  } else if (st == 2) {
    if (n - at < 12000) return;
    if (++ci < cand.size() && cand[ci] < (int)wNets.size()) wBegin(cand[ci]); else { WiFi.disconnect(); st = 3; } at = n;
  } else if (n - at > 10000) { st = 0; lost = (n - 15000) | 1; }   // nic nie znaleziono: za 10 s szukamy od nowa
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

static void otaRun(bool last = true) {
  otaState = 1; otaDone = 0; otaTotal = 0; otaMsg = "Łączenie z GitHubem…";
  WiFiClientSecure cl; cl.setInsecure();
  HTTPClient h; h.setUserAgent("DarkNeon-Radio"); h.setFollowRedirects(HTTPC_FORCE_FOLLOW_REDIRECTS); h.setTimeout(20000); h.useHTTP10(true);   // HTTP/1.0: bez kodowania "chunked", ktore psulo pobierany plik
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
          else if (!Update.end(true)) otaMsg = String("Błąd zakończenia: ") + Update.errorString() + " (plik z GitHuba jest uszkodzony lub niepełny; spróbuj jeszcze raz albo wgraj plik .bin z komputera)";
          else ok = true;
        }
      }
    }
  }
  h.end();
  if (ok) { otaMsg = "Gotowe – radio się restartuje…"; otaState = 2; delay(2500); ESP.restart(); }
  else if (last) { otaState = 3; paused = false; }
  else { otaState = 1; otaMsg += " – ponawiam…"; }
}
static void otaTask(void *) {
  for (int t = 0; t < 3; t++) {   // do 3 prob pobrania
    otaRun(t == 2);
    if (otaState != 1) break;   // 2 = gotowe, 3 = blad po ostatniej probie
    if (t < 2) delay(2500);
  }
  vTaskDelete(NULL);
}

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
  HTTPClient h; h.setUserAgent("DarkNeon-Radio"); h.useHTTP10(true); h.setTimeout(12000); h.setFollowRedirects(HTTPC_FORCE_FOLLOW_REDIRECTS);   // GitHub przekierowuje po zmianie nazwy repozytorium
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
    } else if (u.status == UPLOAD_FILE_ABORTED) { Update.abort(); upErr = true; upMsg = "Przerwano wgrywanie"; paused = false; }
  });
  web.on("/api/time", HTTP_POST, [] {
    JsonDocument d; deserializeJson(d, web.arg("plain"));
    String tz = d["tz"] | "";
    if (tz.length() && tz.length() < 80 && tz != S.tz) { S.tz = tz; S.autoLoc = false; }
    if (d["dst"].is<bool>()) S.dst = d["dst"].as<bool>();
    markSettings(); applyTz();
    bool synced = false; uint32_t t0 = millis(); for (int i = 0; i < 20; i++) { pumpAudio(); delay(20); }   // oczekiwanie nie moze zaglodzic dzwieku
    while (millis() - t0 < 6000) { if (sntp_get_sync_status() == SNTP_SYNC_STATUS_COMPLETED) { synced = true; break; } for (int i = 0; i < 5; i++) { pumpAudio(); delay(20); } }
    char tb[40] = "-"; struct tm ti; if (getLocalTime(&ti, 200)) strftime(tb, sizeof(tb), "%H:%M:%S  %d.%m.%Y", &ti);
    JsonDocument o; o["ok"] = true; o["synced"] = synced; o["time"] = tb; o["tz"] = S.tz;
    String s; serializeJson(o, s); web.send(200, "application/json", s);
  });
}

static bool wArgs(JsonDocument &d, String &s) {
  if (deserializeJson(d, web.arg("plain")) != DeserializationError::Ok) { web.send(400, "text/plain", "niepoprawne dane"); return false; }
  s = d["s"] | ""; if (!s.length() || s.length() > 32 || String(d["p"] | "").length() > 64) { web.send(400, "text/plain", "niepoprawna nazwa sieci lub hasło"); return false; }
  return true;
}
static void setupWifiApi() {   // hasel nigdy nie wysylamy do przegladarki
  web.on("/api/wifi/saved", HTTP_GET, [] {
    JsonDocument d; d["max"] = WIFI_MAX; d["cur"] = WiFi.status() == WL_CONNECTED ? WiFi.SSID() : String(""); JsonArray a = d["nets"].to<JsonArray>(); for (auto &n : wNets) a.add(n.s);
    String o; serializeJson(d, o); web.sendHeader("Cache-Control", "no-store"); web.send(200, "application/json", o);
  });
  web.on("/api/wifi/add", HTTP_POST, [] {
    JsonDocument d; String s; if (!wArgs(d, s)) return;
    if (wFind(s) < 0 && wNets.size() >= WIFI_MAX) { web.send(409, "text/plain", "Lista jest pełna – usuń najpierw jedną sieć"); return; }
    bool ok = wPut(s, String(d["p"] | ""), false); web.send(ok ? 200 : 500, "text/plain", ok ? "ok" : "pamięć urządzenia nie przyjęła zapisu");
  });
  web.on("/api/wifi/del", HTTP_POST, [] {
    JsonDocument d; String s; if (!wArgs(d, s)) return; int i = wFind(s);
    if (i >= 0 && WiFi.status() == WL_CONNECTED && s == WiFi.SSID()) { web.send(409, "text/plain", "Radio jest teraz połączone z tą siecią"); return; }
    if (i >= 0) { wNets.erase(wNets.begin() + i); wSave(); } web.send(200, "text/plain", "ok");
  });
  web.on("/api/wifi/use", HTTP_POST, [] {   // polacz teraz z wybrana siecia (restart); gdy sie nie uda, radio wroci do pozostalych
    JsonDocument d; String s; if (!wArgs(d, s)) return;
    if (!wPut(s, String(d["p"] | ""), true)) { web.send(500, "text/plain", "pamięć urządzenia nie przyjęła zapisu"); return; }
    web.send(200, "text/plain", "ok"); delay(500); ESP.restart();
  });
}

void setupWeb() {
  setupOta(); setupWifiApi();
  web.on("/", HTTP_GET, [] { web.sendHeader("Cache-Control", "no-store"); web.send_P(200, "text/html; charset=utf-8", INDEX_HTML); });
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
    playingSt = -1; pendingSt = -1;
    for (size_t i = 0; i < stations.size(); i++) if (stations[i].id == curId) playingSt = i;
    curCol = constrain(curCol, 0, (int)cols.size() - 1);
    if (playingSt >= 0) {   // licznik i gałka ida za grajaca stacja (nowa kolejnosc lub kolekcja)
      for (size_t c = 0; c < cols.size(); c++) if (cols[c] == stations[playingSt].col) curCol = c;
      curIdx = 0; for (int j = 0; j < playingSt; j++) if (stations[j].col == stations[playingSt].col) curIdx++;
      previewName = stations[playingSt].name;
    }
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
    if (b.length() > 250000) { web.send(413, "text/plain", "za duzy uklad"); return; }
    JsonDocument d; if (deserializeJson(d, b) != DeserializationError::Ok || !d["el"].is<JsonArray>()) { web.send(400, "text/plain", "bad json"); return; }
    if (!storeSave("scr", b)) { web.send(500, "text/plain", "pamiec urzadzenia nie przyjela zapisu"); return; }
    nvSave("scron", (d["on"] | false) ? "1" : "0");
    { uint8_t keepP = cPage; custLoad(); if (cPgOk(keepP)) cPage = keepP; } { int cp = d["cp"] | 0; if (cPgOk(cp)) cPage = cp; } if (!web.hasArg("q")) cleanFiles();   // po kazdym zapisie ekranu od razu sprzata zbedne pliki; radio pokazuje strone edytowana w kreatorze
    if (screen == SCR_MAIN && !listOn) drawMainStatic();
    web.send(200, "application/json", "{\"ok\":true}");
  });
  web.on("/api/scr/state", HTTP_GET, [] {
    String o = String("{\"on\":") + (custOn() ? 1 : 0) + ",\"p\":" + cPage + ",\"n\":" + cPages + ",\"has\":" + (cAny ? 1 : 0) + "}";
    web.sendHeader("Cache-Control", "no-store"); web.send(200, "application/json", o);
  });
  web.on("/api/scr/show", HTTP_POST, [] {   // od razu pokazuje ekran: p = 0 standardowy, p >= 1 wlasny (strona p)
    int p = web.arg("p").toInt();
    if (p >= 1 && !cAny) { web.send(409, "text/plain", "brak zapisanego wlasnego ekranu"); return; }
    scrSetOn(p >= 1, p);
    String o = String("{\"on\":") + (custOn() ? 1 : 0) + ",\"p\":" + cPage + ",\"n\":" + cPages + ",\"has\":" + (cAny ? 1 : 0) + "}";
    web.send(200, "application/json", o);
  });
  web.on("/api/scr/preview", HTTP_POST, [] {   // podglad wlasnego ekranu na radiu BEZ zapisu (tylko pamiec robocza; po restarcie lub "Wroc" wraca zapisany ekran)
    String b = web.arg("plain"); JsonDocument d;
    if (deserializeJson(d, b) != DeserializationError::Ok || !d["el"].is<JsonArray>()) { web.send(400, "text/plain", "bad json"); return; }
    cPrevJs = b; { int cp0 = d["cp"] | 1; cLoadPg = (cp0 >= 1 && cp0 <= 9) ? cp0 : 1; } custParse(b, true); cTest = (d["test"] | 0) != 0; { int cp = d["cp"] | 1; cPage = cPgOk(cp) ? cp : 1; }
    if (screen == SCR_MAIN && !listOn) drawMainStatic();
    web.send(200, "application/json", "{\"ok\":true}");
  });
  // ---- Moje zestawy (biblioteka nazwanych wygladow w folderze /dane/zestawy) ----
  web.on("/api/clean", HTTP_POST, [] {
    CleanRes r = cleanFiles();
    web.send(200, "application/json", "{\"n\":" + String(r.n) + ",\"bytes\":" + String((unsigned)r.bytes) + ",\"free\":" + String(fsOk ? (unsigned)(LittleFS.totalBytes() - LittleFS.usedBytes()) : 0u) + "}");
  });
  web.on("/api/fsinfo", HTTP_GET, [] {   // wolne miejsce w pamieci plikow (zdjecia, logo, ustawienia)
    web.send(200, "application/json", "{\"used\":" + String(fsOk ? (unsigned)LittleFS.usedBytes() : 0u) + ",\"total\":" + String(fsOk ? (unsigned)LittleFS.totalBytes() : 0u) + "}");
  });
  web.on("/api/lib", HTTP_GET, [] {
    String o = "[";
    if (fsOk) {
      File root = LittleFS.open("/dane/zestawy"); File f = root ? root.openNextFile() : File();
      bool first = true;
      while (f) {
        String n = f.name(); size_t sz = f.size(); f.close();
        int sl = n.lastIndexOf('/'); if (sl >= 0) n = n.substring(sl + 1);
        if (n.endsWith(".json")) {
          n = n.substring(0, n.length() - 5); n.replace("\\", ""); n.replace("\"", "");
          if (!first) o += ","; first = false;
          o += "{\"n\":\"" + n + "\",\"s\":" + String((unsigned)sz) + "}";
        }
        f = root.openNextFile();
      }
    }
    web.send(200, "application/json", o + "]");
  });
  web.on("/api/lib/get", HTTP_GET, [] {
    String n = web.arg("n");
    if (!fsOk || !n.length() || n.indexOf('/') >= 0 || n.indexOf("..") >= 0) { web.send(400, "text/plain", "zla nazwa"); return; }
    File f = LittleFS.open("/dane/zestawy/" + n + ".json", "r");
    if (!f) { web.send(404, "text/plain", "brak"); return; }
    web.streamFile(f, "application/json"); f.close();
  });
  web.on("/api/lib/save", HTTP_POST, [] {
    String n = web.arg("n"); String b = web.arg("plain");
    if (!fsOk || !n.length() || n.length() > 80 || n.indexOf('/') >= 0 || n.indexOf("..") >= 0 || b.length() < 2) { web.send(400, "text/plain", "zla nazwa albo pusta tresc"); return; }
    File f = LittleFS.open("/dane/zestawy/" + n + ".json", "w");
    bool ok = f && f.print(b) == b.length(); if (f) f.close();
    if (!ok) LittleFS.remove("/dane/zestawy/" + n + ".json");
    web.send(ok ? 200 : 507, "application/json", ok ? "{\"ok\":true}" : "{\"ok\":false}");
  });
  web.on("/api/lib/del", HTTP_POST, [] {
    String n = web.arg("n");
    if (!fsOk || !n.length() || n.indexOf('/') >= 0 || n.indexOf("..") >= 0) { web.send(400, "text/plain", "zla nazwa"); return; }
    LittleFS.remove("/dane/zestawy/" + n + ".json");
    web.send(200, "application/json", "{\"ok\":true}");
  });
  web.on("/api/cpic", HTTP_GET, [] {   // wlasne zdjecie z kreatora ekranu
    File f = LittleFS.open("/dane/zdjecia/cu_" + web.arg("id") + ".bin", "r");
    if (!f) { web.send(404, "text/plain", "brak"); return; }
    web.sendHeader("Cache-Control", "no-store"); web.streamFile(f, "application/octet-stream"); f.close();
  });
  web.on("/api/cpic", HTTP_POST, [] {
    if (upNoRoom || upBad) { web.send(507, "text/plain", "brak miejsca w pamieci radia - usun czesc zdjec"); return; }
    web.send(200, "application/json", "{\"ok\":true}");
  }, [] {
    HTTPUpload &u = web.upload();
    if (u.status == UPLOAD_FILE_START) {
      upNoRoom = false; upBad = false; upPath = "";
      String id = web.arg("id"); bool okId = id.length() > 0 && id.length() < 6;
      for (size_t i = 0; i < id.length(); i++) if (!isDigit(id[i])) okId = false;
      if (fsOk && okId) {
        upPath = "/dane/zdjecia/cu_" + id + ".bin";
        size_t old = 0; { File o = LittleFS.open(upPath, "r"); if (o) { old = o.size(); o.close(); } }
        if (!fsRoom() && old < 160000) { upNoRoom = true; upPath = ""; }   // zamiana istniejacego zdjecia tez potrzebuje miejsca
        else upFile = LittleFS.open(upPath, "w");
      }
    } else if (u.status == UPLOAD_FILE_WRITE && upFile) { pumpAudio(); if (upFile.write(u.buf, u.currentSize) != u.currentSize) upBad = true; }
    else if (u.status == UPLOAD_FILE_END && upFile) { upFile.close(); if (upBad && upPath.length()) LittleFS.remove(upPath); }
  });
  web.on("/api/scr/revert", HTTP_POST, [] {   // wraca do zapisanego ekranu
    custLoad(); cPage = 1;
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
    File f = LittleFS.open("/dane/logo/logo_" + web.arg("id") + ".bin", "r");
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
    if (u.status == UPLOAD_FILE_START) upFile = LittleFS.open("/dane/logo/logo_" + web.arg("id") + ".bin", "w");
    else if (u.status == UPLOAD_FILE_WRITE && upFile) upFile.write(u.buf, u.currentSize);
    else if (u.status == UPLOAD_FILE_END && upFile) upFile.close();
  });
  // ---- zdjecia w srodku ekranu ----
  web.on("/api/bgphoto", HTTP_GET, [] {
    File f = LittleFS.open("/dane/tla/bg_custom.bin", "r");
    if (!f) { web.send(404, "text/plain", "brak"); return; }
    web.streamFile(f, "application/octet-stream"); f.close();
  });
  web.on("/api/bgphoto", HTTP_POST, [] {   // wlasne tlo: surowe 480x320 RGB565 (kadrowane w przegladarce)
    File f = LittleFS.open("/dane/tla/bg_up.bin", "r");
    bool okSz = f && f.size() == BG_BYTES; if (f) f.close();
    if (!okSz) { LittleFS.remove("/dane/tla/bg_up.bin"); web.send(400, "text/plain", "zly rozmiar albo brak miejsca"); return; }
    LittleFS.remove("/dane/tla/bg_custom.bin"); LittleFS.rename("/dane/tla/bg_up.bin", "/dane/tla/bg_custom.bin");
    S.bgOn = true; saveSettings(); bgLoad();
    if (screen == SCR_MAIN) drawMainStatic(); else if (screen == SCR_WEATHER) drawWxScr();
    web.send(200, "application/json", "{\"ok\":true}");
  }, [] {
    HTTPUpload &u = web.upload();
    if (u.status == UPLOAD_FILE_START) { if (fsOk) upFile = LittleFS.open("/dane/tla/bg_up.bin", "w"); }
    else if (u.status == UPLOAD_FILE_WRITE && upFile) upFile.write(u.buf, u.currentSize);
    else if (u.status == UPLOAD_FILE_END && upFile) upFile.close();
  });
  web.on("/api/bgphoto/del", HTTP_POST, [] {
    LittleFS.remove("/dane/tla/bg_custom.bin"); S.bgOn = false; saveSettings(); bgLoad();
    if (screen == SCR_MAIN) drawMainStatic(); else if (screen == SCR_WEATHER) drawWxScr();
    web.send(200, "application/json", "{\"ok\":true}");
  });
  web.on("/api/photos", HTTP_GET, [] {
    JsonDocument d; d["mode"] = S.phMode; d["sec"] = S.phSec; d["rand"] = S.phRand; d["sel"] = S.phSel; d["max"] = PH_MAX; d["fs"] = fsOk;
    JsonArray a = d["ids"].to<JsonArray>(); for (int i : phIds) a.add(i);
    String o; serializeJson(d, o); web.send(200, "application/json", o);
  });
  web.on("/api/photos", HTTP_POST, [] {
    JsonDocument d;
    if (deserializeJson(d, web.arg("plain")) != DeserializationError::Ok) { web.send(400, "text/plain", "bad json"); return; }
    if (d["ids"].is<JsonArray>()) {   // nowa kolejnosc (tylko istniejace zdjecia)
      std::vector<int> n;
      for (JsonVariant v : d["ids"].as<JsonArray>()) { int id = v | 0; if (phHas(id) && std::find(n.begin(), n.end(), id) == n.end()) n.push_back(id); }
      if (n.size() == phIds.size()) { phIds = n; phSaveList(); }
    }
    S.phMode = constrain((int)(d["mode"] | S.phMode), 0, 2);
    S.phSec = constrain((int)(d["sec"] | S.phSec), 0, 3600);
    if (d["rand"].is<bool>()) S.phRand = d["rand"];
    S.phSel = d["sel"] | S.phSel;
    saveSettings(); phRefresh(); dirtyLogo = true;
    web.send(200, "application/json", "{\"ok\":true}");
  });
  web.on("/api/photo", HTTP_GET, [] {
    File f = LittleFS.open("/dane/zdjecia/ph_" + web.arg("id") + ".bin", "r");
    if (!f) { web.send(404, "text/plain", "brak"); return; }
    web.sendHeader("Cache-Control", "no-store");
    web.streamFile(f, "application/octet-stream"); f.close();
  });
  web.on("/api/photo", HTTP_POST, [] {   // wgranie nowego zdjecia (surowe 160x160 RGB565)
    int id = phUpId; phUpId = 0;
    if (id <= 0) { web.send(400, "text/plain", "limit zdjec albo brak pamieci"); return; }
    File f = LittleFS.open("/dane/zdjecia/ph_" + String(id) + ".bin", "r");
    bool okSz = f && f.size() == PH_BYTES; if (f) f.close();
    if (!okSz) { LittleFS.remove("/dane/zdjecia/ph_" + String(id) + ".bin"); web.send(400, "text/plain", "zly rozmiar"); return; }
    phIds.push_back(id); phSaveList();
    if (phIds.size() == 1) phRefresh();
    web.send(200, "application/json", "{\"ok\":true,\"id\":" + String(id) + "}");
  }, [] {
    HTTPUpload &u = web.upload();
    if (u.status == UPLOAD_FILE_START) {
      phUpId = 0;
      if (fsRoom() && (int)phIds.size() < PH_MAX) {
        for (int i = 1; i < 100 && !phUpId; i++) if (!phHas(i)) phUpId = i;
        if (phUpId) upFile = LittleFS.open("/dane/zdjecia/ph_" + String(phUpId) + ".bin", "w");
        if (phUpId && !upFile) phUpId = 0;
      }
    } else if (u.status == UPLOAD_FILE_WRITE && upFile) { pumpAudio(); upFile.write(u.buf, u.currentSize); }
    else if (u.status == UPLOAD_FILE_END && upFile) upFile.close();
  });
  web.on("/api/photo/del", HTTP_POST, [] {
    int id = web.arg("id").toInt();
    if (phHas(id)) {
      phIds.erase(std::remove(phIds.begin(), phIds.end(), id), phIds.end());
      LittleFS.remove("/dane/zdjecia/ph_" + String(id) + ".bin"); phSaveList();
      if (S.phSel == id) { S.phSel = 0; saveSettings(); }
      if (phCurId == id) { phOk = false; phCurId = 0; }
      phRefresh();
    }
    web.send(200, "application/json", "{\"ok\":true}");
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
    d["mqMs"] = S.mqMs; d["holUK"] = S.holUK ? 1 : 0; d["holPL"] = S.holPL ? 1 : 0; d["holLead"] = S.holLead; d["blFb"] = S.blFb; d["brFb"] = S.brFb; d["blFt"] = S.blFt; d["brFt"] = S.brFt; d["remSpeak"] = S.remSpeak; d["remMin"] = S.remMin; d["remSp"] = S.remSp; d["tz"] = S.tz; d["bright"] = S.bright; d["useCoords"] = S.useCoords; d["dst"] = S.dst; d["stList"] = S.stList; d["flip"] = S.flip; d["panTr"] = S.panTr; d["pillMode"] = S.pillMode; d["bgOn"] = S.bgOn; d["bgDim"] = S.bgDim; d["bgHas"] = fsOk && LittleFS.exists("/dane/tla/bg_custom.bin"); d["pillShape"] = S.pillShape; d["blMode"] = S.blMode; d["brMode"] = S.brMode; d["blTxt"] = S.blTxt; d["brTxt"] = S.brTxt; d["blFb"] = S.blFb; d["brFb"] = S.brFb; d["blFt"] = S.blFt; d["brFt"] = S.brFt; d["blX"] = S.blX; d["brX"] = S.brX; d["remDays"] = S.remDays;
    { JsonArray pa = d["pn"].to<JsonArray>(); for (int i = 0; i < 6; i++) { pa.add(S.pnF[i]); pa.add(S.pnB[i]); pa.add((int)S.pnT[i]); } }
    if (S.lat < 900) { d["lat"] = S.lat; d["lon"] = S.lon; }
    d["mT"] = S.mT; d["mMin"] = S.mMin; d["mMax"] = S.mMax; d["mHum"] = S.mHum; d["mWind"] = S.mWind; d["mCloud"] = S.mCloud; d["mCode"] = S.mCode; d["mDay"] = S.mDay;
    String o; serializeJson(d, o); web.send(200, "application/json", o);
  });
  web.on("/api/rem", HTTP_GET, [] {
    String t = storeLoad("rem"); if (!t.length()) t = "[]";
    web.send(200, "application/json", t);
  });
  web.on("/api/rem", HTTP_POST, [] {
    JsonDocument d;
    if (deserializeJson(d, web.arg("plain")) != DeserializationError::Ok || !d.is<JsonArray>()) { web.send(400, "text/plain", "niepoprawne dane"); return; }
    JsonDocument o; JsonArray oa = o.to<JsonArray>(); int n = 0;
    for (JsonObject e : d.as<JsonArray>()) {
      int dd = e["d"] | 0, mm = e["m"] | 0; if (dd < 1 || dd > 31 || mm < 1 || mm > 12 || n >= 30) continue;
      String t = String((const char *)(e["t"] | "")); t = t.substring(0, 50); t.trim();
      JsonObject x = oa.add<JsonObject>(); x["d"] = dd; x["m"] = mm; x["t"] = t; x["ic"] = constrain((int)(e["ic"] | 7), 0, 7);
      int yy = e["y"] | 0; if (yy >= 2000 && yy <= 2100) x["y"] = yy; int hh = e["h"] | -1; if (hh >= 0 && hh <= 23) x["h"] = hh; int ll = e["l"] | -1; if (ll >= 0 && ll <= 30) x["l"] = ll;
      int mi2 = e["mi"] | 0; if (hh >= 0 && mi2 > 0 && mi2 <= 59) x["mi"] = mi2; int kd2 = e["kd"] | 0; if (kd2 >= 1 && kd2 <= 2) x["kd"] = kd2; if (e["aw"] | 0) x["aw"] = 1; if (e["off"] | 0) x["off"] = 1; n++;
    }
    String out; serializeJson(o, out);
    if (!storeSave("rem", out)) { web.send(500, "text/plain", "pamięć urządzenia nie przyjęła zapisu"); return; }
    remLoad(); remRefresh(true); dirtyBottom = true;
    web.send(200, "application/json", "{\"ok\":true}");
  });
  web.on("/api/remspeak", HTTP_POST, [] { remTestNow = true; web.send(200, "application/json", "{\"ok\":true}"); });
  web.on("/dodaj", HTTP_GET, [] { web.sendHeader("Cache-Control", "no-store"); web.send_P(200, "text/html; charset=utf-8", ADD_HTML); });
  web.on("/zdjecia", HTTP_GET, [] { web.sendHeader("Cache-Control", "no-store"); web.send_P(200, "text/html; charset=utf-8", PHOTO_HTML); });
  web.on("/radio", HTTP_GET, [] { web.sendHeader("Cache-Control", "no-store"); web.send_P(200, "text/html; charset=utf-8", RADIO_HTML); });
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
    if (d["panTr"].is<int>()) S.panTr = constrain((int)d["panTr"], 0, 100);
    { bool bgCh = false;
      if (d["bgDim"].is<int>()) { int v = constrain((int)d["bgDim"], 0, 85); if (v != S.bgDim) { S.bgDim = v; bgCh = true; } }
      if (d["bgOn"].is<bool>()) { bool v = d["bgOn"]; if (v != S.bgOn) { S.bgOn = v; bgCh = true; } }
      if (bgCh) bgLoad(); }
    if (d["pillMode"].is<int>()) S.pillMode = constrain((int)d["pillMode"], 0, 2);
    if (d["pillShape"].is<int>()) S.pillShape = constrain((int)d["pillShape"], 0, 1);
    if (d["blMode"].is<int>()) S.blMode = constrain((int)d["blMode"], 0, 8);
    if (d["brMode"].is<int>()) S.brMode = constrain((int)d["brMode"], 0, 8);
    if (d["holUK"].is<int>()) { S.holUK = (int)d["holUK"] != 0; dirtyBottom = true; }
    if (d["holPL"].is<int>()) { S.holPL = (int)d["holPL"] != 0; dirtyBottom = true; }
    if (d["holLead"].is<int>()) { S.holLead = constrain((int)d["holLead"], 0, 14); dirtyBottom = true; }
    if (d["mqMs"].is<int>()) S.mqMs = constrain((int)d["mqMs"], 20, 80);
    if (d["blFb"].is<int>()) S.blFb = constrain((int)d["blFb"], 0, 10);
    if (d["brFb"].is<int>()) S.brFb = constrain((int)d["brFb"], 0, 10);
    if (d["blFt"].is<const char *>()) S.blFt = String((const char *)d["blFt"]).substring(0, 40);
    if (d["brFt"].is<const char *>()) S.brFt = String((const char *)d["brFt"]).substring(0, 40);
    if (d["blX"].is<const char *>() && strlen(d["blX"]) <= 900) S.blX = String((const char *)d["blX"]);
    if (d["brX"].is<const char *>() && strlen(d["brX"]) <= 900) S.brX = String((const char *)d["brX"]);
    if (d["remSpeak"].is<bool>()) S.remSpeak = d["remSpeak"];
    if (d["remMin"].is<int>()) S.remMin = constrain((int)d["remMin"], 0, 60);
    if (d["remSp"].is<int>()) S.remSp = (int)d["remSp"] & 255;
    if (d["remDays"].is<int>()) { S.remDays = constrain((int)d["remDays"], 1, 14); remRefresh(true); }
    if (d["blTxt"].is<const char *>()) S.blTxt = String((const char *)d["blTxt"]).substring(0, 40);
    if (d["brTxt"].is<const char *>()) S.brTxt = String((const char *)d["brTxt"]).substring(0, 40);
    if (d["pn"].is<JsonArray>() && d["pn"].as<JsonArray>().size() >= 18) { JsonArray pa = d["pn"]; for (int i = 0; i < 6; i++) { S.pnF[i] = pa[i*3] ? 1 : 0; S.pnB[i] = pa[i*3+1] ? 1 : 0; S.pnT[i] = constrain((int)pa[i*3+2], -1, 100); } }
    if (d["flip"].is<bool>()) { bool f = d["flip"]; if (f != S.flip) { S.flip = f; gfx->setRotation(f ? 3 : 1); gfx->fillScreen(0x0000); dirtyBottom = true; } }
    S.bright = constrain((int)(d["bright"] | S.bright), 10, 255); ledcWrite(BRIGHTNESS_PIN, S.bright);
    if (wxChanged) { if (S.wxManual) applyManualWx(); else wx.ok = false; wxForce = true; dirtyWx = true; }
    bool saved = saveSettings(); buildThemes();
    if (screen == SCR_MAIN) { drawMainStatic(); } else if (screen == SCR_EQ) drawEq(); else if (screen == SCR_INFO) openInfo(); else if (screen == SCR_WEATHER) drawWxScr();
    String ssid = d["ssid"] | "";
    if (!saved || (ssid.length() && !wPut(ssid, String(d["pass"] | ""), true))) { web.send(500, "text/plain", "pamięć urządzenia nie przyjęła zapisu"); return; }
    web.send(200, "application/json", "{\"ok\":true}");
    if (ssid.length()) { delay(500); ESP.restart(); }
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
    saveSettings(); buildThemes(); { bool on0 = cOn; uint8_t pg0 = cPage; custLoad(); cOn = on0; if (cPgOk(pg0)) cPage = pg0; }   // wlasny ekran bierze kolory z motywu; wlaczenie wlasnego ekranu i biezaca strona zostaja jak byly (zmiana koloru nie przelacza ekranu)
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
  drawStart(wNets.size() ? "Szukam zapisanych sieci… Nowa sieć: połącz się z RadioSetup → 192.168.4.1" : "Połącz z siecią RadioSetup → 192.168.4.1", 0);
  web.on("/", HTTP_GET, [] { web.send_P(200, "text/html; charset=utf-8", PORTAL_HTML); });
  web.on("/api/wifi/scan", HTTP_GET, handleScan);
  web.on("/save", HTTP_POST, [] {
    String s = web.arg("ssid"); s.trim(); if (!s.length()) { web.sendHeader("Location", "/"); web.send(303); return; } wPut(s, web.arg("pass"), true);
    web.send(200, "text/html; charset=utf-8", "<meta charset=utf-8><body style='font-family:sans-serif;background:#0e1116;color:#eee;padding:20px'>Zapisano. Radio uruchamia się ponownie…"); delay(600); ESP.restart();
  });
  web.begin();
  uint32_t t0 = millis();   // gdy radio zna juz jakies sieci (np. router wstaje dluzej po braku pradu), co pol minuty probuje sie z nimi polaczyc
  for (;;) {
    web.handleClient(); delay(5);
    if (wNets.empty() || millis() - t0 < 30000) continue;
    if (WiFi.softAPgetStationNum() > 0) { t0 = millis(); continue; }   // ktos wlasnie ustawia Wi-Fi: nie przeszkadzamy
    WiFi.scanDelete(); int c = WiFi.scanNetworks(); std::vector<int> cd = wCand(c > 0 ? c : 0); WiFi.scanDelete();
    for (int i : cd) {
      wBegin(i); uint32_t t1 = millis();
      while (millis() - t1 < 12000 && WiFi.status() != WL_CONNECTED && WiFi.softAPgetStationNum() == 0) { web.handleClient(); delay(5); }
      if (WiFi.status() == WL_CONNECTED) { wUsed(wNets[i].s); ESP.restart(); }
      if (WiFi.softAPgetStationNum() > 0) break;
    }
    WiFi.disconnect(); t0 = millis();
  }
}
static bool wTry(int i, uint32_t ms, int pct) {
  wBegin(i); uint32_t t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < ms) { delay(250); drawStart("Łączenie z siecią Wi-Fi…", pct + (millis() - t0) / 800); }
  return WiFi.status() == WL_CONNECTED;
}
bool connectWifi() {
  wLoad(); if (wNets.empty()) return false;
  WiFi.persistent(false); WiFi.mode(WIFI_STA); WiFi.setHostname("radio");
  if (wTry(0, 15000, 10)) return true;   // ostatnio uzywana siec
  if (wNets.size() > 1) {
    WiFi.disconnect(); int c = WiFi.scanNetworks(); std::vector<int> cd = wCand(c > 0 ? c : 0); WiFi.scanDelete();
    for (size_t k = 1; k < cd.size(); k++) if (wTry(cd[k], 12000, 30)) { wUsed(wNets[cd[k]].s); return true; }
  }
  return false;
}
