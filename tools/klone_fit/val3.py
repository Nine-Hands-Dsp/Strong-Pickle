from j import *
from new import full,eng
import new,val,collections
EO=ctypes.CDLL('./engold.so'); E1=val.E
def old(*a,**k):
    val.E=EO
    try: return eng(*a,**k)
    finally: val.E=E1
FIT=[d for d in ND if d['kind']=='random']; HO={1,4,7,9}
S=collections.defaultdict(list)
for d in D+ND:
    if d['k'][5]==1: key='Voice 10'
    elif d.get('kind')=='random': i=[z is d for z in FIT].index(True); key='hasard jamais vu' if i in HO else 'hasard (calage)'
    else: q=[i for i in range(7) if abs(d['k'][i]-KB[i])>1e-6 and not(i==1 and d['src']==1 and d['par']!=1)]; key=LN[q[0]] if q else 'entree'
    if d['src']==1 and d.get('par')==11: continue
    r=[]
    for f in (old,eng):
        o=full(f,d); e=np.maximum(o[3:30],-45)-np.maximum(np.array(d['b'])[3:30],-45); r+=[np.sqrt(np.mean(e**2)),abs(o[36]-d['d0']),np.max(abs(e[4:21]))]
    S[key].append(r)
for k,v in S.items(): v=np.array(v); print('%-18s n %3d | 2.0.0 spectre %.2f niveau %.2f (max %.1f) | 2.1 spectre %.2f niveau %.2f (max %.1f)'%(k,len(v),v[:,0].mean(),v[:,1].mean(),v[:,1].max(),v[:,3].mean(),v[:,4].mean(),v[:,4].max()))
v=np.array(sum(S.values(),[])); print('TOTAL',len(v),v.mean(0).round(2))
C.NF=131072; H=[(70000,60000),(200000,60000),(270000,50000)]; x=np.concatenate([C.di.di[a-2000:a+n] for a,n in H])
for nm,ref,k in (('base',C.di.RG,[.5,.5,1,.5,1,0,1]),('Voice 10',C.di.RV,[.5,.5,1,.5,1,1,1])):
    for vn,f in(('2.0',old),('2.1',eng)):
        y=f(k,x); yy=np.concatenate([y[i*62000+2000 if i<2 else 126000:][:H[i][1]] for i in range(3)]); rr=np.concatenate([ref[a:a+n] for a,n in H])
        print('GUITARE hors calage',nm,vn,C.cohv(y,ref,H).round(2),'spectre',np.round(C.sp3(yy)-C.sp3(rr),1),'niv %.2f'%(20*np.log10(np.std(yy)/np.std(rr))))
# nouvel enregistrement 24 dec., Sustain 0
import scipy.io.wavfile as w
B="/mnt/user-data/uploads/Klone/Genome - Strong Pickle/2026-12-24 13h52/"
rd=lambda p:(lambda z:z[:,0].astype(float)/(2.**31 if z.dtype==np.int32 else 1))(w.read(B+p)[1])
r=rd('reference/Mêmes réglages - Réglage de départ Repos.wav'); di2=rd('reference/DI.wav'); print('DI identique',np.max(abs(di2[:200000]-C.di.di[:200000])))
for vn,f in(('2.0',old),('2.1',eng)):
    y=f([.5,0,1,.5,1,0,1],x); yy=np.concatenate([y[i*62000+2000 if i<2 else 126000:][:H[i][1]] for i in range(3)]); rr=np.concatenate([r[a:a+n] for a,n in H]); print('GUITARE Sustain 0',vn,C.cohv(y,r,H).round(3),np.round(C.sp3(yy)-C.sp3(rr),1),'niv %.2f'%(20*np.log10(np.std(yy)/np.std(rr))))
for vn,f in(('2.0',old),('2.1',eng)):
    y=f([.5,.5,1,.5,1,0,1],x); yy=np.concatenate([y[i*62000+2000 if i<2 else 126000:][:H[i][1]] for i in range(3)]); print('ab 24 dec vs S.5',vn,C.cohv(y,r,H).round(3),'niv %.2f'%(20*np.log10(np.std(yy)/np.std(rr))))
print('24 vs 23 dec',np.corrcoef(r[:300000],C.di.RG[:300000])[0,1])
