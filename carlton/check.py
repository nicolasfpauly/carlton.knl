"""Run from the directory containing carlton.knl, with ext/kennel as argument."""
import sys,subprocess,pathlib,tempfile
hk=pathlib.Path(sys.argv[1]).resolve()
sys.path.insert(0,str(hk/'tools/kennel'))
import reloc
data=pathlib.Path('carlton.knl').read_bytes()
d=reloc.parse(data,3)
ex={'_op1_screen_hash':0x1e00100,'_op1_engine_shift':0x1e00140}
k=hk/'synth_sdk/kennel'
with tempfile.TemporaryDirectory() as t:
 exe=t+'/loader'
 subprocess.run(['cc','-I'+str(k),str(pathlib.Path(__file__).with_name('test_load.c')),str(k/'kn_load.c'),'-o',exe],check=True)
 for base in [0x2980000,0x299f000]:
  actual=subprocess.check_output([exe,str(base)],input=data)
  expected=reloc.relocate(d,base,ex)
  assert actual==expected,(len(actual),len(expected))
  print('SDK C and Python loaders agree',hex(base),len(actual))
