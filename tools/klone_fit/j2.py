from j import *
M=load('j1.json'); b=M['base']; b.update(POF=9000.,POQ=.7,HSG=-2.,HSF=6000.,PPF=max(b['PPF'],20),PZF=20.,LP1Q=1.2)
ds=[d for d in D+ND if d['k'][0]==.5 and d.get('par') not in(10,11) and np.all(abs(d['k'][[2,3,4,5,6]]-KB[[2,3,4,5,6]])<1e-6)]
ds=[d for d in ds if not (d['src']==0 and abs(d['ing']) in (2.4,11.4) or d['src']==1 and round(d['x']*32)%2==1 and d['k'][1]>.4)]; print(len(ds))
fr='HP1F HP1Q HP2F HP2Q HP3F HP3Q LP1F LP1Q LP2F LP2Q LP3F G1 N1 G2 N2 BIAS TA TLF TLQ TB THF G3 N3 PPF PZF P1F P1Q P1G P2F P2Q P2G P3F P3Q P3G HSF HSG OUT POF POQ'.split()
pars=[('b',n) for n in fr]+[('k',1,'G1',j) for j in(0,1,2,3,5,6,7,8)]
F=Fit(M,ds,pars,di=True,reg=.03)
for r in range(4):
    M=F.run(5,'base %d'%r); save(M,'j2.json'); F=Fit(M,ds,pars,di=True,reg=.03)
    print({k:round(v,3) for k,v in M['base'].items()},np.round(M['k'][1]['y']['G1'],2)); print(C.cohv(rend([row(M,KB,0)],C.xin)[0],C.di.RG).round(2),flush=True)
for d,r in zip(ds,rep(M,ds)): print('S%.3f in%+.1f eq %.2f max %.1f niv %+.2f h3 %.0f/%.0f'%(d['k'][1],d['ing'],*r[:5]),*r[5])
