from j import *
SET={'crunch':(4,[0,.25,.5,.75,1],'G1 G2 G3 LP1F LP2F LP3F TILTL TILTH N2 HP3F'),
'clip':(6,[0,.25,.5,.75,1],'G1 G2 G3 LP1F LP2F LP3F TILTL TILTH N1 N2 N3 HP3F'),
'filter':(2,[0,.031,.0625,.125,.25,.375,.5,.531,.5625,.625,.75,1],'TA TB TLF TLQ LP3F SLP PPF G3 TILTL TILTH'),
'scoop':(3,[0,.125,.25,.375,.5,.625,.75,.875,.9375,1],'TILTL TILTH TA TB SLP PPF G3 LP3F TLF')}
w=sys.argv[1]; ip,X,_=SET[w]; M=load('j2.json'); M['base']['SLP']=22000.; K=json.load(open('kn_%s.json'%w)); M['k'][ip]=K; n0=len(X)
if w=='scoop':
    K['y']['SLP']=[0,0,0,0,0,-.5,-1.,-1.8,-2.2,-2.6]; K['y']['POF']=[0.]*n0; K['y']['TILTH'][-1]=-4.
ds=at(ip); i0=X.index(KB[ip]); pars=[('k',ip,n,j) for n in K['y'] for j in range(n0) if j!=i0]
for r in range(int(sys.argv[2])):
    F=Fit(M,ds,pars,reg=.03,smooth=.05); M=F.run(7,w); json.dump(M['k'][ip],open('kn2_%s.json'%w,'w'))
for n in K['y']: print(n,np.round(M['k'][ip]['y'][n],2).tolist())
for d,r in sorted(zip(ds,rep(M,ds)),key=lambda z:(z[0]['k'][1],z[0]['k'][ip])): print('S%.2f %.3f eq %.2f max %.1f niv %+.2f h3 %.0f/%.0f'%(d['k'][1],d['k'][ip],*r[:5]),*r[5])
