import json,numpy as np,sys
sys.path.insert(0,'.')
G=json.load(open('d.json'))
names='HP1F HP1Q HP2F HP2Q HP3F HP3Q LP1F LP1Q LP2F LP2Q LP3F G1 N1 G2 N2 BIAS TA TLF TB THF TILTL TILTH SLP G3 N3 PPF P1F P1Q P1G P2F P2Q P2G P3F P3Q P3G HSF HSG OUT'.split()
base=dict(G); base.setdefault('TILTL',0);base.setdefault('TILTH',0);base['SLP']=22000;base['PPF']=113;base['TB']=0
def tab(fn,ext):
    k=json.load(open(fn)); nodes=k['nodes']; cols={}
    X=[n[0] for n in nodes]
    for j,n in enumerate(k['names']):
        ty,s=k['free'][n]; Y=[v[j]*s for _,v in nodes]
        for t in n.split('+'): cols[t]=(ty,Y)
    if ext and X[0]>0:   # prolongement en ligne droite jusqu'a 0
        i=ext; X0=X
        for t,(ty,Y) in cols.items():
            sl=(Y[i]-Y[0])/(X0[i]-X0[0]); cols[t]=(ty,[Y[0]-sl*X0[0]]+Y)
        X=[0]+X
    elif X[0]>0:
        cols={t:(ty,[Y[0]]+Y) for t,(ty,Y) in cols.items()}; X=[0]+X
    return X,cols
def thin(X,cols,keep):  # retire les points quasi confondus
    ii=[i for i,x in enumerate(X) if any(abs(x-k)<1e-3 for k in keep)]
    return [X[i] for i in ii],{t:(ty,[Y[i] for i in ii]) for t,(ty,Y) in cols.items()}
T={}
T['Filter']=tab('k_filter.json',0)
X,c=T['Filter']; 
T['Scoop']=tab('k_scoop.json',0)
T['Crunch']=tab('k_crunch.json',3); T['Clip']=tab('k_clip.json',2); T['Voice']=tab('k_voice.json',0)
sx=[0,.2,.3,.4,.4125,.5,.65,.675,.75,1]; sy=[-37.5,-22.36,-14.27,-7.04,-6.01,0,4.04,4.78,7.0,13.5]
T['Sustain']=(sx,{'G1':('a',sy)})
json.dump({k:[v[0],{t:list(c) for t,c in v[1].items()}] for k,v in T.items()},open('tables.json','w'))
o=['#pragma once','//==============================================================================','// STRONG PICKLE - calage du moteur v2.0 sur la fuzz de reference (mesures Klone du 23 dec. 2026).','// Fichier genere par tools/klone_fit/gen.py : valeurs du reglage de base et effet de chaque potard','// aux positions mesurees (entre deux positions : interpolation monotone).','//==============================================================================','namespace pickle { namespace cal','{','    enum Id { '+', '.join('OUTDB' if n=='OUT' else n for n in names)+', numIds };','    static constexpr double base[numIds] =','    {']
for n in names: o.append('        %.6g,%s// %s'%(base[n],' '*max(1,14-len('%.6g'%base[n])),n))
o+=['    };','    // mult : la valeur est un logarithme de facteur ; sinon elle s\'ajoute (dB)','    struct Curve { int id; bool mult; const double* y; };','    struct Knob  { int n; const double* x; int nc; const Curve* c; };']
for k,(X,cols) in T.items():
    o.append('    static constexpr double x%s[] = { %s };'%(k,', '.join('%.6g'%x for x in X)))
    for t,(ty,Y) in cols.items(): o.append('    static constexpr double y%s_%s[] = { %s };'%(k,t,', '.join('%.5g'%y for y in Y)))
    o.append('    static constexpr Curve c%s[] = { %s };'%(k,', '.join('{ %s, %s, y%s_%s }'%(t,'true' if ty=='m' else 'false',k,t) for t,(ty,_) in cols.items())))
    o.append('    static constexpr Knob k%s { %d, x%s, %d, c%s };'%(k,len(X),k,len(cols),k))
lx=[0,.02,.075,.4,.5,.5125,.675,.7,.75,.9,1]; ly=[-90,-43,-38.98,-15.19,-3.2,-2.89,1.0,1.6,2.8,6.4,8.8]
o+=['    // LOUDNESS : niveau en dB par rapport a la position 5','    static constexpr double xLoud[] = { %s };'%', '.join(map(str,lx)),'    static constexpr double yLoud[] = { %s };'%', '.join('%.4g'%(y+3.2) for y in ly),'    static constexpr int nLoud = %d;'%len(lx),'} }']
open('/home/claude/sp18/PickleCalib.h','w').write('\n'.join(o)+'\n')
for k,(X,c) in T.items(): print(k,[round(x,3) for x in X])
