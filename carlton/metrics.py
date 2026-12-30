import numpy as np
for i in range(10):
 x=np.fromfile('probe%d.raw'%i,dtype='<i2')/32768
 z=x[88200:176400];s=abs(np.fft.rfft(z*np.hanning(len(z))))
 print(i,'peak %.3f, RMS %.4f, dc %.4f, tail RMS %.4f, spectrum maxima'%(abs(x).max(),np.mean(x*x)**.5,z.mean(),np.mean(z*z)**.5),s.argsort()[-5:][::-1])
