from asm import *
R=[d for d in ND if d['kind']=='random']; HO=[R[1],R[4],R[7],R[9]]; TR=[d for d in R if not any(d is h for h in HO)]
ds=[]
for ip in(2,3,4,6): ds+=[d for i,d in enumerate(sorted(at(ip),key=lambda d:d['k'][ip])) if abs(d['k'][ip]-KB[ip])>1e-6 and (d['src']==0 or i%2==0)]
ds+=[d for d in at(2) if abs(d['k'][2]-1)<1e-6 and d['k'][1] in(0,.25,.5)]+TR*2
pars=[]
for ip in(2,3,4,6):
    K=M['k'][ip]; i0=K['x'].index(KB[ip])
    for n in K['y']:
        if n in('N1','N3','PZF','P1F','HP3F') or (ip==6 and n in('LP1F','LP2F')): continue
        pars+=[('k',ip,n,j) for j in range(len(K['x'])) if j!=i0]
print(len(ds),len(pars),flush=True)
for r in range(4):
    F=Fit(M,ds,pars,reg=.1,smooth=.05); M=F.run(1,'pol%d'%r); save(M,'m1.json')
    a=rep(M,TR);b=rep(M,HO); print('vus %.2f / %.2f  jamais vus %.2f / %.2f dB'%(np.mean([x[0] for x in a]),np.mean([abs(x[2]) for x in a]),np.mean([x[0] for x in b]),np.mean([abs(x[2]) for x in b])),flush=True)
