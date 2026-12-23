from fit import *; import scipy.io.wavfile as w
from scipy.signal import fftconvolve
B="/mnt/user-data/uploads/Klone/Genome - Strong Pickle/2026-12-23 20h55/"
def rd(p):
    x=w.read(B+p)[1]; s=2.**31 if x.dtype==np.int32 else 1.; return x[:,0].astype(float)/s
di=rd('reference/DI.wav')
RG=rd('reference/Mêmes réglages - Réglage de départ Input Gate - Bypass.wav'); RV=rd('reference/Mêmes réglages - Réglage de départ A6 - Gherkin Fuzz - Voice.wav'); CI=rd('cible/Mêmes réglages - Réglage de départ Input Gate - Bypass.wav')
def frac(y,d):
    n=len(y);return np.fft.irfft(np.fft.rfft(y,2*n)*np.exp(-2j*np.pi*np.fft.rfftfreq(2*n)*d),2*n)[:n]
def cmp(r,y,a=24000,b=300000):
    c=fftconvolve(r[a:b],y[a:b][::-1]); k=np.argmax(np.abs(c)); lag=k-(b-a-1); c3=np.abs(c[k-1:k+2]); o=.5*(c3[0]-c3[2])/(c3[0]-2*c3[1]+c3[2]); s=np.sign(c[k])
    y2=frac(y,lag+o)*s; rr=r[a+2000:b-2000]; yy=y2[a+2000:b-2000]; g=(rr@yy)/(yy@yy); rho=(rr@yy)/np.sqrt((rr@rr)*(yy@yy))
    return rho,20*np.log10(abs(g)),lag+o,s,y2*g
if __name__=='__main__':
    import a as A
    q=json.load(open('a.json')); p=A.full(q,[dict(k=[.5,.5,1,.5,1,0,1],ing=0)])
    y=rend(p,di)[0]
    for n,z in (('nouveau modele',y),('Strong Pickle 1.9.2',CI)):
        r=cmp(RG,z); print(n,'corr %.4f gain %.2f lag %.2f sgn %d'%r[:4])
    # portion fin
    r=cmp(RG,y); 
    e=[ (20*np.log10(np.std(RG[i:i+4800])+1e-9),20*np.log10(np.std(r[4][i:i+4800])+1e-9)) for i in range(0,430000,14400)]
    print(np.round(e,1).T)
