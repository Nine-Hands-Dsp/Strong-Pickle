# Voice : une position mesuree (10) + l'enregistrement de guitare a Voice 10
from j import *
import j
M=load('j2.json'); old=json.load(open('k_voice.json')); 
v=[d for d in D if d['k'][5]==1]; RSV=C.sp3(np.concatenate([C.di.RV[a:a+n] for a,n in C.SEG]))
def diV(P):
    Y=rend(P,C.xin); return np.array([np.r_[np.clip(C.sp3(C.cut(y))-RSV,-6,6)*1.5,18*np.sqrt(np.maximum(1-C.cohv(y,C.di.RV),1e-4))*C.WT] for y in Y])
j.diR=diV; j.KB=np.array([.5,.5,1,.5,1,1,1])
nm=[n for n in old['names']]+['P1G','P3G','POF','LP1Q','TB']
nm=list(dict.fromkeys(nm)); y0={n:0. for n in nm}
for n,z in zip(old['names'],old['nodes'][1][1]): y0[n]=z*old['free'][n][1]
y0['THF']=0.
M['k'][5]=dict(x=[0,1],y={n:[0.,y0[n]] for n in nm})
best=None
for r in range(4):
    F=Fit(M,v,[('k',5,n,1) for n in nm],di=True,reg=.12); M=F.run(8,'voice'); json.dump(M['k'][5],open('kn_voice.json','w'))
for n in nm: print(n,round(M['k'][5]['y'][n][1],2))
r=rep(M,v)[0]; print('eq %.2f max %.1f niv %+.2f h3 %.0f/%.0f'%r[:5],*r[5]); y=rend([row(M,j.KB,0)],C.xin)[0]; print(C.cohv(y,C.di.RV).round(2),np.round(C.sp3(C.cut(y))-RSV,1))
