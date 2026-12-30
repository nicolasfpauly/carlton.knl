from math import *
import json
def tab(typ,key,values):
 print('static const '+typ+' '+key+'[] = {')
 for j in range(0,len(values),12):print('  '+','.join(str(round(x)) for x in values[j:j+12])+',')
 print('};')
# 20 steps / octave, 140 Hz base, limit resonance to the usable audio range.
k=[tan(pi*min(15500,140*2**(i/20))/88200) for i in range(141)]
tab('int','pole',[32768*x/(1+x) for x in k])
tab('int','decay',[round(8388608*(1-exp(-128/88200/(.014+2.1*(i/128)**3)))) for i in range(129)])
tab('int','slew',[32768]+[32768*(1-exp(-128/88200/(.001+.48*(i/32)**2))) for i in range(1,33)])
