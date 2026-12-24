# ecrit PickleCalib.h a partir du modele cale (m1.json)
import json,sys,numpy as np
M=json.load(open(sys.argv[1])); b=M['base']; K=M['k']
names='HP1F HP1Q HP2F HP2Q HP3F HP3Q LP1F LP1Q LP2F LP2Q LP3F G1 N1 G2 N2 BIAS TA TLF TLQ TB THF TILTL TILTH SLP G3 N3 PPF PZF P1F P1Q P1G P2F P2Q P2G P3F P3Q P3G HSF HSG POF POQ OUT'.split()
LOGP={'HP1F','HP1Q','HP2F','HP2Q','HP3F','HP3Q','LP1F','LP1Q','LP2F','LP2Q','LP3F','N1','N2','N3','TLF','THF','SLP','PPF','PZF','P1F','P1Q','P2F','P2Q','P3F','P3Q','HSF','TLQ','POF','POQ'}
o=['#pragma once','//==============================================================================','// STRONG PICKLE - calage du moteur v2.1 sur la fuzz de reference (mesures Klone des 23 et 24 dec. 2026).','// Fichier genere par tools/klone_fit/gen3.py : valeurs du reglage de base et effet de chaque potard','// (interpolation monotone entre les points).','//==============================================================================','namespace pickle { namespace cal','{','    enum Id { '+', '.join('OUTDB' if n=='OUT' else n for n in names)+', numIds };','    static constexpr double base[numIds] =','    {']
for n in names: s='%.6g'%b[n]; o.append('        %s,%s// %s'%(s,' '*max(1,14-len(s)),n))
o+=['    };','    // mult : la valeur est un logarithme de facteur ; sinon elle s\'ajoute (dB)','    struct Curve { int id; bool mult; const double* y; };','    struct Knob  { int n; const double* x; int nc; const Curve* c; };']
for ip,nm in (('1','Sustain'),('2','Filter'),('3','Scoop'),('4','Crunch'),('5','Voice'),('6','Clip')):
    X=K[ip]['x']; cs={n:y for n,y in K[ip]['y'].items() if np.max(np.abs(y))>5e-4}
    o.append('    static constexpr double x%s[] = { %s };'%(nm,', '.join('%.6g'%x for x in X)))
    for n,y in cs.items(): o.append('    static constexpr double y%s_%s[] = { %s };'%(nm,n,', '.join('%.5g'%v for v in y)))
    i=lambda n:'OUTDB' if n=='OUT' else n
    o.append('    static constexpr Curve c%s[] = { %s };'%(nm,', '.join('{ %s, %s, y%s_%s }'%(i(n),'true' if n in LOGP else 'false',nm,n) for n in cs)))
    o.append('    static constexpr Knob k%s { %d, x%s, %d, c%s };'%(nm,len(X),nm,len(cs),nm))
# LOUDNESS : droites mesurees (dB) : 126,2 dB/course jusqu'a 2, 40 dB jusqu'a 4,69, saut de 8 dB au centre, puis 24 dB
lx=[0,.004,.03125,.0625,.09375,.125,.15625,.1875,.2,.21875,.25,.3125,.375,.4375,.46875,.5,.5625,.625,.75,.875,1]
f=lambda x:-36.01+126.24*(x-.2) if x<=.2 else (-34.01+40*(x-.25) if x<.49 else -16.01+24*(x-.5))
ly=[-100+16.01]+[f(x)+16.01 for x in lx[1:]]
o+=['    // LOUDNESS : niveau en dB par rapport a la position 5','    static constexpr double xLoud[] = { %s };'%', '.join(map(str,lx)),'    static constexpr double yLoud[] = { %s };'%', '.join('%.4g'%y for y in ly),'    static constexpr int nLoud = %d;'%len(lx),'} }']
open('/home/claude/sp18/PickleCalib.h','w').write('\n'.join(o)+'\n')
