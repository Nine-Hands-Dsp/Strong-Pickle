from j import *
M=load('j2.json'); M['base']['SLP']=22000.; K=json.load(open('kn2_scoop.json')); X=K['x']; n0=len(X); ip=3
for n in('P1G','P2G','P1F','OUT','PZF','HP3F'): K['y'].setdefault(n,[0.]*n0)
K['y']['PZF']=[0.]*n0
M['k'][ip]=K; ds=at(ip); ds=[d for d in ds if not(abs(d['k'][3]-.5)<1e-6 and d['k'][1] not in(0,.5))]; i0=X.index(.5)
ds=ds+[d for d in ds if d['src']==0]   # poids double sur les mesures saturees (moins nombreuses)
pars=[('k',ip,n,j) for n in K['y'] for j in range(n0) if j!=i0 and n!='PZF']
for r in range(2):
    F=Fit(M,ds,pars,reg=.05,smooth=.05); M=F.run(7,'scoop3'); json.dump(M['k'][ip],open('kn3_scoop.json','w'))
for n in K['y']: print(n,np.round(M['k'][ip]['y'][n],2).tolist())
for d,r in sorted(zip(ds,rep(M,ds)),key=lambda z:(z[0]['k'][1],z[0]['k'][ip])): print('S%.2f %.3f eq %.2f max %.1f niv %+.2f h3 %.0f/%.0f'%(d['k'][1],d['k'][ip],*r[:5]),*r[5])
