import React,{useState} from 'react';
import {createRoot} from 'react-dom/client';
import {Stage,Layer,Line,Circle} from 'react-konva';
type Segment={start:number[],end:number[],layer:string};
function App(){
 const [segments,setSegments]=useState<Segment[]>([]);
 const [sensors,setSensors]=useState<number[][]>([]);
 const [status,setStatus]=useState('Importe um DXF ou desenhe segmentos.');
 const [mode,setMode]=useState('sensor');
 const [start,setStart]=useState<number[]|null>(null);
 const [scale,setScale]=useState('');
 const coords=segments.flatMap(s=>[s.start,s.end]);
 const minX=Math.min(0,...coords.map(p=>p[0])),minY=Math.min(0,...coords.map(p=>p[1]));
 const factor=Math.min(50,740/Math.max(1,...coords.map(p=>p[0]-minX)),440/Math.max(1,...coords.map(p=>p[1]-minY)));
 const screen=(p:number[])=>[30+(p[0]-minX)*factor,470-(p[1]-minY)*factor];
 async function upload(file:File){
  const body=new FormData();body.append('file',file);
  try{const r=await fetch('/imports/dxf'+(scale?'?metres_per_unit='+encodeURIComponent(scale):''),{method:'POST',body});if(!r.ok)throw Error(await r.text());const data=await r.json();setSegments(data.segments);setSensors([]);setStart(null);setStatus('Geometria importada; revisão necessária. Não suportados: '+JSON.stringify(data.unsupported));}catch(e){setStatus(String(e))}
 }
 return <main style={{fontFamily:'system-ui',padding:16}}><h1>NØuS WAVE — CAD 2D</h1><label>DXF <input type="file" accept=".dxf" onChange={e=>{if(e.target.files?.[0])void upload(e.target.files[0])}}/></label><label> Metros/unidade (opcional) <input value={scale} onChange={e=>setScale(e.target.value)}/></label><p>{status}</p><button onClick={()=>{setMode('sensor');setStart(null)}}>Sensor</button> <button onClick={()=>{setMode('line');setStart(null)}}>Segmento</button><div style={{overflow:'auto',background:'#172532'}}><Stage width={800} height={500} onPointerDown={e=>{const p=e.target.getStage()?.getPointerPosition();if(!p)return;const xy=[minX+(p.x-30)/factor,minY+(470-p.y)/factor,0];if(mode==='sensor')setSensors(s=>[...s,xy]);else if(!start)setStart(xy);else{setSegments(s=>[...s,{start,end:xy,layer:'manual'}]);setStart(null)}}}><Layer>{segments.map((s,i)=><Line key={i} points={[...screen(s.start),...screen(s.end)]} stroke="#eee" strokeWidth={2}/>)}{sensors.map((s,i)=><Circle key={i} x={screen(s)[0]} y={screen(s)[1]} radius={5} fill="#22d3ee"/>)}{start&&<Circle x={screen(start)[0]} y={screen(start)[1]} radius={4} fill="orange"/>}</Layer></Stage></div><p>{segments.length} segmentos · {sensors.length} sensores · escala {factor.toFixed(1)} px/m</p></main>
}
createRoot(document.getElementById('root')!).render(<App/>);
