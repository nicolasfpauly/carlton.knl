"""python3 carlton/bank.py ../hk (SDK folder). Uses the HK factory AIFC writer."""
from pathlib import Path
import json,runpy,sys
sdk=runpy.run_path(str(Path(sys.argv[1])/'synth_sdk/plugins/eva/presets.py'))
# Name, primary controls, secondary steps, ADSR, octave, FX, Jackpot reel words
bank=[
('01 plinth',[4400,7400,19400,11400],[5,24,0,0],[64,5300,21600,15400],-1,None,[6,0,0,12]),
('02 acid',[2200,27300,25400,13200],[4,6,0,4],[64,4700,11500,15500],-1,('delay',[6200,9700,2600,5000]),[4,0,0,11]),
('03 rubber',[5100,16000,17800,15900],[29,19,1,0],[120,7300,17000,14400],-1,('reverb',[4500,15800,11000,3800]),[6,0,3,12]),
('04 chrome',[13600,13900,14600,11800],[2,3,2,0],[64,4250,1300,13600],0,('delay',[9200,15400,6100,9900]),[5,2,3,12]),
('05 neon',[9400,10500,11900,18200],[26,6,0,8],[390,8400,26000,12300],0,('delay',[7600,12800,3900,8100]),[12,0,0,12]),
('06 vellum',[11800,4300,8000,31200],[10,5,4,0],[7300,12800,24700,5400],0,('reverb',[19800,10500,23700,10300]),[13,2,3,12]),
('07 static',[5100,18900,26800,9000],[18,0,25,0],[64,3100,0,14000],1,('reverb',[9700,21500,15200,9400]),[4,0,1,12]),
('08 dusk',[7700,11800,15800,28500],[1,13,6,0],[3000,10300,21900,6900],-1,('reverb',[22400,7600,21800,12300]),[5,0,0,12]),
('09 snap',[18200,4000,0,15000],[10,6,0,0],[64,3800,0,16200],0,None,None),
('10 swell',[18200,4000,0,15000],[10,6,0,0],[10200,11500,32767,4500],0,None,None)]
out=Path('synth/carlton');out.mkdir(exist_ok=True,parents=True)
for name,primary,sec,env,octave,fx,j in bank:
 assert all(0<=x<=32 for x in sec)
 m=sdk['meta'](name,primary,env,fx if fx and fx[0]=='delay' else None,None,octave)
 m['type']='carlton'
 m['adsr'][5]=64
 m['knobs'][5:]=[sec[0]*1024,sec[1]*1024,sec[2]+256*sec[3]]
 if fx and fx[0]=='reverb':
  m.update(fx_active=True,fx_type='reverb',fx_params=fx[1]+[0x5300,0,0,0])
 if j:m.update(lfo_active=True,lfo_type='jackpot',lfo_params=j+[1,0,0,-9727])
 f=out/(name+'.aif')
 f.write_bytes(sdk['aifc'](m))
 raw=f.read_bytes()
 assert int.from_bytes(raw[4:8],'big')==len(raw)-8 and raw[:4]==b'FORM' and raw[8:12]==b'AIFC'
 assert json.loads(raw.split(b'APPL')[1][8:].split(b'SSND')[0])==m
 for key in ['adsr','knobs','fx_params','lfo_params']:
  assert len(m[key])==8 and all(-32768<=x<32768 for x in m[key])
 print(*m['knobs'])
