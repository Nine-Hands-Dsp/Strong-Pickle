import j; from j import *
R=[d for d in ND if d['kind']=='random']; HO=[R[1],R[4],R[7],R[9]]; TR=[d for d in R if not any(d is h for h in HO)]
M=load('b2c.json'); ip=3; K=M['k'][3]; i0=K['x'].index(.5)
ds=[d for d in at(3) if abs(d['k'][3]-.5)>1e-6]; z=rep(M,ds)
for d,r in zip(ds,z):
    if abs(r[2])>.6: print('S%.1f scoop %.3f niv %.2f'%(d['k'][1],d['k'][3],r[2]))
pars=[('k',3,n,i) for n in K['y'] if n not in('PZF','P1F') for i in range(len(K['x'])) if i!=i0]
for r in range(3): F=Fit(M,ds+TR*2,pars,reg=.05,smooth=.05); M=F.run(2,'s%d'%r); save(M,'m2.json')
