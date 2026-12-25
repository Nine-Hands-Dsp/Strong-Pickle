#pragma once
//==============================================================================
// STRONG PICKLE - valeurs du moteur : reglage de base et effet de chaque potard
// (interpolation monotone entre les points).
//==============================================================================
namespace pickle { namespace cal
{
    enum Id { HP1F, HP1Q, HP2F, HP2Q, LP1F, LP1Q, PKF, PKQ, PKG, G1, B1, N1, HP3F, HP3Q, LP2F, LP2Q, PMF, PMQ, PMG, G2, BIAS, N2, TA, TB, TLF, TLQ, THF, TILTL, TILTLF, TILTH, TILTHF, SLP, LP3F, G3, B3, N3, POF, POQ, MIX3, PPF, PZF, P1F, P1Q, P1G, P2F, P2Q, P2G, P3F, P3Q, P3G, HSF, HSG, OUTDB, HOF, HOQ1, HOQ2, HOQ3, HOQ4, numIds };
    // valeurs de base (celles marquees * sont en logarithme), puis limites
    static constexpr double base[numIds] =
    {
        4.10388,       // HP1F *
        2.39851,       // HP1Q *
        5.45252,       // HP2F *
        0.0945641,     // HP2Q *
        9.75361,       // LP1F *
        1.55235,       // LP1Q *
        7.10652,       // PKF *
        1.25696,       // PKQ *
        -1.6818,       // PKG
        -14.6098,      // G1
        -0.000185678,  // B1
        0.444732,      // N1 *
        4.88746,       // HP3F *
        0.455244,      // HP3Q *
        7.74031,       // LP2F *
        -0.127392,     // LP2Q *
        6.70015,       // PMF *
        -0.119191,     // PMQ *
        -4.63892,      // PMG
        17.7865,       // G2
        -0.0412126,    // BIAS
        0.380036,      // N2 *
        3.90859,       // TA
        -8.02685,      // TB
        8.29004,       // TLF *
        -0.090151,     // TLQ *
        10.074,        // THF *
        -25.6928,      // TILTL
        3.82026,       // TILTLF *
        -9.40912,      // TILTH
        7.57509,       // TILTHF *
        9.64469,       // SLP *
        8.45144,       // LP3F *
        38.1567,       // G3
        0.259216,      // B3
        3.09651,       // N3 *
        9.49165,       // POF *
        -0.120718,     // POQ *
        -10.0268,      // MIX3
        6.40653,       // PPF *
        -5.76625,      // PZF *
        4.9525,        // P1F *
        -0.627816,     // P1Q *
        18.8999,       // P1G
        5.26592,       // P2F *
        -0.952028,     // P2Q *
        -3.96411,      // P2G
        6.72213,       // P3F *
        -0.579153,     // P3Q *
        6.40194,       // P3G
        9.28863,       // HSF *
        5.57218,       // HSG
        -27.961,       // OUTDB
        4.16848,       // HOF *
        -0.265522,     // HOQ1 *
        -0.054307,     // HOQ2 *
        0.3334,        // HOQ3 *
        1.03906,       // HOQ4 *
    };
    static constexpr bool isLog[numIds] = { true, true, true, true, true, true, true, true, false, false, false, true, true, true, true, true, true, true, false, false, false, true, false, false, true, true, true, false, true, false, true, true, true, false, false, true, true, true, false, true, true, true, true, false, true, true, false, true, true, false, true, false, false, true, true, true, true, true };
    static constexpr double lo[numIds] = { 2.99573, -1.04982, 2.99573, -1.04982, 6.68461, -1.04982, -1e+09, -1.20397, -1e+09, -1e+09, -1e+09, 0, 2.99573, -1.04982, 5.70378, -1.04982, -1e+09, -1.20397, -1e+09, -1e+09, -1e+09, 0, -1e+09, -1e+09, 2.99573, -1.60944, -1e+09, -1e+09, 3.68888, -1e+09, 5.99146, 5.70378, 5.01064, -1e+09, -1e+09, 0.405465, 6.21461, -1.04982, -1e+09, -1e+09, -3.91202, -1e+09, -1.20397, -1e+09, -1e+09, -1.20397, -1e+09, -1e+09, -1.20397, -1e+09, -1e+09, -1e+09, -1e+09, 3.4012, -0.916291, -0.916291, -0.916291, -0.693147 };
    static constexpr double hi[numIds] = { 1e+09, 1.09861, 1e+09, 1.09861, 11.0021, 0.916291, 1e+09, 1.60944, 1e+09, 1e+09, 1e+09, 3.4012, 1e+09, 1.09861, 11.0021, 0.916291, 1e+09, 1.60944, 1e+09, 1e+09, 1e+09, 3.4012, 1e+09, 1e+09, 10.309, 0.693147, 11.3386, 1e+09, 6.68461, 1e+09, 8.69951, 11.0021, 11.0021, 1e+09, 1e+09, 3.4012, 11.0021, 0.916291, 1e+09, 1e+09, 1e+09, 1e+09, 1.60944, 1e+09, 1e+09, 1.60944, 1e+09, 1e+09, 1.60944, 1e+09, 1e+09, 1e+09, 1e+09, 4.78749, 1e+09, 1e+09, 1.38629, 1.79176 };
    // d : ecart ajoute en position 2 de VOICE
    struct Curve { int id; const double* y; const double* d; };
    struct Knob  { int n; const double* x; int nc; const Curve* c; };
    static constexpr double xSustain[] = { 0, 0.125, 0.25, 0.375, 0.5, 0.625, 0.75, 0.875, 1 };
    static constexpr double ySustain_HP1F[] = { 0.09896, 0.0259, -0.006264, -0.008521, 0, -0.006003, -0.01225, -0.004247, -0.01292 };
    static constexpr double dSustain_HP1F[] = { 0.04994, 0.01503, 0.0003893, -0.001118, 0, -0.0118, -0.02024, -0.01016, 0.0001117 };
    static constexpr double ySustain_HP1Q[] = { -0.1796, -0.08536, -0.03182, -0.008248, 0, 0.01298, 0.0247, 0.03917, 0.05426 };
    static constexpr double dSustain_HP1Q[] = { -0.007205, -0.002954, -0.001386, -0.001299, 0, 0.005828, 0.007083, 0.006265, 0.003736 };
    static constexpr double ySustain_HP2F[] = { 0.001397, -0.01865, 0.01058, 0.006934, 0, -0.009652, 0.01549, 0.003692, 0.02 };
    static constexpr double dSustain_HP2F[] = { -0.006749, -0.005991, -0.003178, -0.0005722, 0, 0.006229, 0.01134, 0.00781, -0.002125 };
    static constexpr double ySustain_HP2Q[] = { -0.02729, -0.02215, -0.03312, -0.02347, 0, -0.006259, -0.00744, -0.01093, -7.536e-05 };
    static constexpr double dSustain_HP2Q[] = { -0.0004086, -0.0001256, -0.002672, -0.004456, 0, -0.006311, -0.007234, -0.01002, -0.02147 };
    static constexpr double ySustain_LP1F[] = { -0.02677, -0.006979, 0.009186, 0.01498, 0, 0.0005946, -0.0002903, -0.01134, -0.01465 };
    static constexpr double dSustain_LP1F[] = { -0.0166, -0.004876, 0.001239, 0.002296, 0, 0.006614, 0.005082, -0.008369, -0.02207 };
    static constexpr double ySustain_LP1Q[] = { 1.46, 0.9929, 0.5696, 0.2313, 0, -0.1263, -0.1786, -0.1854, -0.1898 };
    static constexpr double dSustain_LP1Q[] = { -0.007699, -0.008798, -0.00899, -0.00525, 0, 0.003514, 0.01074, 0.02602, 0.03619 };
    static constexpr double ySustain_PKF[] = { -0.005397, -0.008331, -0.004061, -0.005618, 0, -0.02095, -0.02786, -0.0151, 0.01598 };
    static constexpr double dSustain_PKF[] = { 0.002988, -0.001345, -0.003647, -0.005115, 0, -0.002806, -0.003187, 0.0006266, 0.0162 };
    static constexpr double ySustain_PKQ[] = { -0.04091, -0.02239, -0.01028, -0.003648, 0, 0.001483, 0.004803, 0.0106, 0.01889 };
    static constexpr double dSustain_PKQ[] = { -0.01338, -0.006439, -0.002967, -0.001843, 0, 0.000675, 0.0005832, 9.372e-05, 0.0001124 };
    static constexpr double ySustain_PKG[] = { -0.1455, -0.1264, -0.0845, -0.0184, 0, 0.1284, 0.2413, 0.3104, 0.3865 };
    static constexpr double dSustain_PKG[] = { 0.06915, 0.02942, -0.007008, -0.02446, 0, 0.0567, 0.0471, -0.06782, -0.1871 };
    static constexpr double ySustain_G1[] = { -34.87, -25.38, -16.18, -7.533, 0, 5.373, 9.659, 13.44, 16.83 };
    static constexpr double dSustain_G1[] = { 0.02289, 1.473e-05, -0.0245, -0.02812, 0, 0.1546, 0.2084, 0.1615, 0.1075 };
    static constexpr double ySustain_B1[] = { -0.003362, 0.002201, 0.001623, 0.0009599, 0, -0.0004958, 0.001723, 0.006166, 0.01236 };
    static constexpr double dSustain_B1[] = { -0.001649, 0.0003356, -0.0002556, 2.793e-05, 0, -0.0005999, -0.0006748, -0.0004389, -6.736e-05 };
    static constexpr double ySustain_N1[] = { -7.337, -5.054, -2.989, -1.289, 0, 1.006, 1.846, 2.607, 3.35 };
    static constexpr double dSustain_N1[] = { 0.006884, 0.01873, 0.02533, 0.01596, 0, -0.005906, -0.005177, -0.002872, -0.0004208 };
    static constexpr double ySustain_HP3F[] = { 0.03684, 0.004755, 0.004122, -0.004547, 0, 0.01008, 0.0343, 0.03766, 0.05543 };
    static constexpr double dSustain_HP3F[] = { 0.08244, 0.04989, 0.0258, 0.009093, 0, -0.02466, -0.02188, -0.006241, 0.01136 };
    static constexpr double ySustain_HP3Q[] = { -0.0002954, 0.004107, 0.008425, 0.01162, 0, -0.01803, -0.01868, -0.006092, 0.01728 };
    static constexpr double dSustain_HP3Q[] = { 0.0003531, 0.00227, 0.006307, 0.007575, 0, -0.01012, -0.01911, -0.01917, -0.0094 };
    static constexpr double ySustain_LP2F[] = { -0.07664, -0.09355, -0.05644, -0.04305, 0, 0.01388, 0.03269, 0.06471, 0.04805 };
    static constexpr double dSustain_LP2F[] = { 0.009325, 0.007957, 0.007149, -0.001092, 0, 0.00914, 0.02475, 0.02742, 0.02395 };
    static constexpr double ySustain_LP2Q[] = { -0.0578, -0.05713, -0.0484, -0.03839, 0, 0.02529, 0.04559, 0.06871, 0.1164 };
    static constexpr double dSustain_LP2Q[] = { -0.01357, -0.01778, -0.02013, -0.01963, 0, 0.02279, 0.03029, 0.0186, 0.01572 };
    static constexpr double ySustain_PMF[] = { -0.01096, 0.006602, -0.0005365, -0.003782, 0, -0.01616, -0.0178, -0.01501, 0.002918 };
    static constexpr double dSustain_PMF[] = { 0.01426, 0.005882, 0.00254, 0.001812, 0, -0.01328, -0.01601, -0.007392, -0.00635 };
    static constexpr double ySustain_PMQ[] = { -0.0005555, -0.00241, -0.009038, -0.00679, 0, -0.001204, 0.001824, 0.01025, 0.03107 };
    static constexpr double dSustain_PMQ[] = { -0.07386, -0.04067, -0.02118, -0.01116, 0, 0.01144, 0.01971, 0.02366, 0.0279 };
    static constexpr double ySustain_PMG[] = { -0.03163, -0.2879, -0.4121, -0.3067, 0, -0.1016, -0.04316, 0.06978, 0.1522 };
    static constexpr double dSustain_PMG[] = { 0.1591, 0.07703, 0.01167, -0.005336, 0, -0.05643, -0.0775, -0.0952, -0.1324 };
    static constexpr double ySustain_G2[] = { -0.7352, -0.8041, -0.7503, -0.4611, 0, 0.09754, 0.3586, 0.8781, 1.343 };
    static constexpr double dSustain_G2[] = { 0.02494, 0.007229, -0.01893, -0.03121, 0, 0.1881, 0.3208, 0.3474, 0.343 };
    static constexpr double ySustain_BIAS[] = { -0.003921, -0.001967, -0.00161, -0.0001148, 0, -0.001073, -0.006902, -0.00706, -0.006626 };
    static constexpr double dSustain_BIAS[] = { -0.008351, -0.003717, -0.002158, -0.001778, 0, 0.002172, 0.002838, 0.003073, 0.001423 };
    static constexpr double ySustain_N2[] = { 0.09154, 0.0488, 0.01778, 0.004333, 0, 0.0008387, 0.02237, 0.08694, 0.1862 };
    static constexpr double dSustain_N2[] = { 0.002443, 0.01202, 0.01735, 0.0155, 0, -0.01579, -0.02493, -0.0268, -0.0209 };
    static constexpr double ySustain_TA[] = { -0.7621, -0.6458, -0.5162, -0.2552, 0, -0.4355, -0.7938, -0.8759, -0.8652 };
    static constexpr double dSustain_TA[] = { 0.03877, 0.04445, 0.0356, 0.0234, 0, 0.0348, 0.01171, -0.1304, -0.2329 };
    static constexpr double ySustain_TB[] = { 0.1511, 0.129, 0.1321, 0.1069, 0, -0.07, -0.1099, -0.1715, -0.2336 };
    static constexpr double dSustain_TB[] = { 0.0094, 0.007672, 0.012, 0.01585, 0, -0.02837, -0.04746, -0.06805, -0.07218 };
    static constexpr double ySustain_TLF[] = { 0.08951, 0.04131, 0.04293, 0.05349, 0, -0.004362, 0.02341, 0.03669, 0.00705 };
    static constexpr double dSustain_TLF[] = { -0.007389, 0.003363, 0.01287, 0.01271, 0, -0.004276, -0.006362, -0.01633, -0.009831 };
    static constexpr double ySustain_TLQ[] = { -0.05887, -0.07058, -0.03895, -0.01172, 0, -0.02227, -0.02155, -0.00859, 0.03022 };
    static constexpr double dSustain_TLQ[] = { -0.0007683, -0.006552, -0.006164, -0.003674, 0, 0.01596, 0.03122, 0.01107, -0.01091 };
    static constexpr double ySustain_THF[] = { -0.007138, -0.0262, -0.03523, -0.0265, 0, 0.01374, 0.02205, 0.03656, 0.05434 };
    static constexpr double dSustain_THF[] = { -0.003713, -0.003305, -0.004338, -0.005122, 0, 0.008138, 0.01237, 0.01753, 0.01824 };
    static constexpr double ySustain_TILTL[] = { -0.5759, -0.2331, -0.0569, 0.007189, 0, 0.01636, 0.04331, 0.08997, 0.1463 };
    static constexpr double ySustain_TILTLF[] = { -0.01057, -0.0164, 0.00699, 0.01557, 0, -0.07145, -0.1189, -0.1563, -0.1652 };
    static constexpr double dSustain_TILTLF[] = { 0.008242, 0.007785, 0.008876, 0.008237, 0, -0.03156, -0.03522, -0.03207, -0.03017 };
    static constexpr double ySustain_TILTH[] = { -0.4239, -0.1083, 0.1899, 0.2596, 0, -0.4145, -0.7497, -0.9143, -1.01 };
    static constexpr double dSustain_TILTH[] = { 0.0173, 0.04222, 0.07859, 0.07603, 0, -0.07917, -0.1676, -0.2728, -0.3028 };
    static constexpr double ySustain_TILTHF[] = { -0.08454, -0.05877, -0.04014, -0.02275, 0, -0.001935, -0.01736, -0.0313, -0.02915 };
    static constexpr double dSustain_TILTHF[] = { 0.001334, 0.000526, -0.006534, -0.01092, 0, 0.001759, 0.003935, 0.01472, 0.03109 };
    static constexpr double ySustain_SLP[] = { -0.05858, -0.04798, -0.03848, -0.01854, 0, 0.006783, 0.00726, 0.005203, 0.002528 };
    static constexpr double dSustain_SLP[] = { -0.2192, -0.1293, -0.06169, -0.0204, 0, 0.00826, 0.009618, 0.007926, 0.005391 };
    static constexpr double ySustain_LP3F[] = { 0.009641, 0.02043, 0.02217, 0.01591, 0, -0.003562, -0.01809, -0.04664, -0.09567 };
    static constexpr double ySustain_G3[] = { -0.5448, -0.4509, -0.3303, -0.1219, 0, -0.5492, -1.014, -1.23, -1.365 };
    static constexpr double dSustain_G3[] = { 0.05353, 0.05695, 0.04953, 0.03652, 0, 0.007504, -0.05172, -0.2384, -0.3677 };
    static constexpr double ySustain_B3[] = { -0.005651, -0.004037, -0.003013, -0.00207, 0, 0.002134, 0.00233, 0.001761, 0.0009126 };
    static constexpr double dSustain_B3[] = { -0.001871, -0.001326, -0.0009929, -0.0007511, 0, 0.0005599, 0.0003862, -0.0002063, -0.0008797 };
    static constexpr double ySustain_N3[] = { -0.01774, -0.008376, -0.002572, -0.0002621, 0, 0.002468, 0.005365, 0.007145, 0.009993 };
    static constexpr double ySustain_OUT[] = { -0.1752, -0.3015, -0.3312, -0.16, 0, 0.07312, 0.03255, 0.1242, 0.05187 };
    static constexpr double dSustain_OUT[] = { -0.08383, -0.05684, -0.02171, 0.01224, 0, 0.02319, 0.03476, -0.01316, 0.0006183 };
    static constexpr Curve cSustain[] = { { HP1F, ySustain_HP1F, dSustain_HP1F }, { HP1Q, ySustain_HP1Q, dSustain_HP1Q }, { HP2F, ySustain_HP2F, dSustain_HP2F }, { HP2Q, ySustain_HP2Q, dSustain_HP2Q }, { LP1F, ySustain_LP1F, dSustain_LP1F }, { LP1Q, ySustain_LP1Q, dSustain_LP1Q }, { PKF, ySustain_PKF, dSustain_PKF }, { PKQ, ySustain_PKQ, dSustain_PKQ }, { PKG, ySustain_PKG, dSustain_PKG }, { G1, ySustain_G1, dSustain_G1 }, { B1, ySustain_B1, dSustain_B1 }, { N1, ySustain_N1, dSustain_N1 }, { HP3F, ySustain_HP3F, dSustain_HP3F }, { HP3Q, ySustain_HP3Q, dSustain_HP3Q }, { LP2F, ySustain_LP2F, dSustain_LP2F }, { LP2Q, ySustain_LP2Q, dSustain_LP2Q }, { PMF, ySustain_PMF, dSustain_PMF }, { PMQ, ySustain_PMQ, dSustain_PMQ }, { PMG, ySustain_PMG, dSustain_PMG }, { G2, ySustain_G2, dSustain_G2 }, { BIAS, ySustain_BIAS, dSustain_BIAS }, { N2, ySustain_N2, dSustain_N2 }, { TA, ySustain_TA, dSustain_TA }, { TB, ySustain_TB, dSustain_TB }, { TLF, ySustain_TLF, dSustain_TLF }, { TLQ, ySustain_TLQ, dSustain_TLQ }, { THF, ySustain_THF, dSustain_THF }, { TILTL, ySustain_TILTL, nullptr }, { TILTLF, ySustain_TILTLF, dSustain_TILTLF }, { TILTH, ySustain_TILTH, dSustain_TILTH }, { TILTHF, ySustain_TILTHF, dSustain_TILTHF }, { SLP, ySustain_SLP, dSustain_SLP }, { LP3F, ySustain_LP3F, nullptr }, { G3, ySustain_G3, dSustain_G3 }, { B3, ySustain_B3, dSustain_B3 }, { N3, ySustain_N3, nullptr }, { OUTDB, ySustain_OUT, dSustain_OUT } };
    static constexpr Knob kSustain { 9, xSustain, 37, cSustain };
    static constexpr double xFilter[] = { 0, 0.0625, 0.125, 0.25, 0.375, 0.5, 0.5625, 0.625, 0.75, 0.875, 1 };
    static constexpr double yFilter_HP1F[] = { -0.09709, -0.08234, -0.07847, -0.07367, -0.07324, -0.05584, -0.04259, -0.03124, -0.009309, -0.002565, 0 };
    static constexpr double dFilter_HP1F[] = { 0.08761, 0.05398, 0.02095, -0.02601, -0.04331, -0.04821, -0.048, -0.04579, -0.03431, -0.01853, 0 };
    static constexpr double yFilter_HP1Q[] = { 0.09956, 0.09298, 0.08731, 0.07583, 0.06549, 0.04708, 0.03297, 0.02075, 0.004664, 0.001083, 0 };
    static constexpr double dFilter_HP1Q[] = { 0.01116, 0.01076, 0.01068, 0.009065, 0.004985, 0.001673, 0.0007145, 0.0003439, -9.761e-05, -0.0001983, 0 };
    static constexpr double yFilter_HP2F[] = { -0.09751, -0.06449, -0.03751, -0.01963, -0.05137, -0.05237, -0.01962, -0.006376, 0.003602, 0.004616, 0 };
    static constexpr double dFilter_HP2F[] = { 0.01288, 0.01758, 0.02011, 0.01192, 0.00255, -0.005072, -0.00737, -0.008104, -0.001359, 0.003809, 0 };
    static constexpr double yFilter_HP2Q[] = { 0.01772, 0.01985, 0.02101, 0.02943, 0.04293, 0.04275, 0.01845, 0.007818, -0.002192, -0.01256, 0 };
    static constexpr double dFilter_HP2Q[] = { 0.006514, 0.007137, 0.006178, 0.007102, 0.002465, -0.006231, -0.01035, -0.01355, -0.01717, -0.01439, 0 };
    static constexpr double yFilter_LP1F[] = { -0.07009, -0.0388, -0.007205, 0.04471, 0.07565, 0.09477, 0.09658, 0.09024, 0.06733, 0.03655, 0 };
    static constexpr double dFilter_LP1F[] = { -0.001195, 0.002019, 0.005611, 0.004835, -0.001441, -0.0003714, 0.002224, 0.004585, 0.006409, 0.005332, 0 };
    static constexpr double yFilter_LP1Q[] = { 0.006854, 0.00599, 0.006218, 0.007551, 0.007345, 0.004865, 0.005312, 0.006398, 0.008995, 0.006832, 0 };
    static constexpr double dFilter_LP1Q[] = { 0.01043, 0.003976, -0.001536, -0.005946, -0.00264, 0.002844, 0.003742, 0.003941, 0.003756, 0.002534, 0 };
    static constexpr double yFilter_PKF[] = { -0.0004496, 0.004215, 0.008803, 0.01369, 0.009445, -0.000745, -0.00671, -0.008427, -0.005399, -0.003264, 0 };
    static constexpr double dFilter_PKF[] = { -0.01712, -0.01278, -0.009327, -0.004651, -0.002248, -0.0007929, -0.001298, -0.002776, -0.007118, -0.008719, 0 };
    static constexpr double yFilter_PKQ[] = { -0.0145, -0.007678, -0.001915, 0.004173, 0.004041, -0.001534, -0.001023, -0.0008599, -0.001293, -0.000711, 0 };
    static constexpr double yFilter_PKG[] = { -0.1472, -0.05913, -0.004088, 0.006456, -0.05877, -0.1139, -0.05068, -0.01783, 0.01725, 0.02495, 0 };
    static constexpr double yFilter_G1[] = { 0.8247, 1.091, 1.176, 0.9575, 0.6644, 0.3932, 0.4726, 0.446, 0.2377, 0.1041, 0 };
    static constexpr double dFilter_G1[] = { 0.3431, 0.2426, 0.1618, 0.08538, 0.06678, 0.07398, 0.0779, 0.07274, 0.08162, 0.06466, 0 };
    static constexpr double yFilter_B1[] = { 0.003826, 0.001727, 0.001826, 0.005405, 0.001839, 0.002711, 0.001509, 0.0002035, -0.0005789, -0.00215, 0 };
    static constexpr double yFilter_N1[] = { 0.03061, 0.01961, 0.004111, -0.01488, -0.01895, -0.01266, -0.007387, -0.002605, 0.003798, 0.003082, 0 };
    static constexpr double dFilter_N1[] = { 0.00945, 0.01474, 0.01896, 0.02529, 0.02293, 0.008344, 0.003221, 0.0005207, -0.001326, -0.001368, 0 };
    static constexpr double yFilter_HP3F[] = { -0.05669, -0.02043, 0.01016, 0.0465, 0.007101, -0.04231, -0.03658, -0.02868, -0.01766, -0.02238, 0 };
    static constexpr double dFilter_HP3F[] = { 0.01202, 0.0145, 0.01325, 0.0111, 0.005303, -0.01114, -0.01912, -0.02454, -0.02506, -0.01795, 0 };
    static constexpr double yFilter_HP3Q[] = { -0.07709, -0.06124, -0.04828, -0.0168, 0.006075, 0.02058, 0.01838, 0.01828, 0.02021, 0.02048, 0 };
    static constexpr double dFilter_HP3Q[] = { -0.008452, -0.01739, -0.02551, -0.0245, -0.01448, -0.002509, 0.003593, 0.007879, 0.01031, 0.008204, 0 };
    static constexpr double yFilter_LP2F[] = { -0.01464, 0.009415, 0.01231, -0.008416, -0.02682, 0.01163, 0.09765, 0.1204, 0.06489, 0.01475, 0 };
    static constexpr double dFilter_LP2F[] = { 0.009876, 0.005817, 0.004729, 0.01927, 0.02453, 0.0105, 0.004651, -0.001792, -0.0077, -0.008584, 0 };
    static constexpr double yFilter_LP2Q[] = { 0.0736, 0.09645, 0.1024, 0.0804, 0.05339, 0.01188, 0.01938, 0.006209, -0.03568, -0.04396, 0 };
    static constexpr double dFilter_LP2Q[] = { 0.008669, 0.01073, 0.01198, 0.01241, 0.01481, 0.01052, 0.003972, -0.005779, -0.01746, -0.01827, 0 };
    static constexpr double yFilter_PMF[] = { -0.01742, -0.003296, 0.008383, 0.03322, 0.03696, 0.01247, -0.01167, -0.01456, -0.009026, -0.005055, 0 };
    static constexpr double dFilter_PMF[] = { 0.01571, 0.01213, 0.006521, 0.007492, 0.01556, 0.01286, 0.008446, 0.004292, -0.001011, -0.002936, 0 };
    static constexpr double yFilter_PMQ[] = { -0.02121, -0.009146, -0.002206, 0.001178, -0.003543, -0.01314, -0.01425, -0.01668, -0.02333, -0.02138, 0 };
    static constexpr double dFilter_PMQ[] = { 0.01247, 0.006877, 0.002389, -0.001581, -0.0009856, 0.0003065, 0.0004523, -6.231e-05, -0.002344, -0.00353, 0 };
    static constexpr double yFilter_PMG[] = { -0.7439, -0.3594, -0.0956, 0.02374, -0.2835, -0.7686, -0.8023, -0.7728, -0.6202, -0.3264, 0 };
    static constexpr double dFilter_PMG[] = { -0.1892, -0.1146, -0.04799, 0.01352, -0.02727, -0.1023, -0.1289, -0.1361, -0.1047, -0.06255, 0 };
    static constexpr double yFilter_G2[] = { 1.205, 1.439, 1.474, 1.119, 0.6827, 0.2938, 0.3369, 0.31, 0.1057, -0.01261, 0 };
    static constexpr double dFilter_G2[] = { 0.8794, 0.7273, 0.5913, 0.4005, 0.2857, 0.2087, 0.1759, 0.1447, 0.1102, 0.06876, 0 };
    static constexpr double yFilter_BIAS[] = { -0.001009, 0.006595, 0.01102, 0.0126, 0.01035, 0.003624, 0.001628, 0.0009514, -0.0003584, -0.001356, 0 };
    static constexpr double dFilter_BIAS[] = { 0.008095, 0.01087, 0.01292, 0.01441, 0.01145, 0.006196, 0.003288, 0.0007123, -0.002695, -0.003126, 0 };
    static constexpr double yFilter_N2[] = { -0.778, -0.6555, -0.55, -0.3796, -0.2063, -0.06552, -0.007833, 0.0273, 0.05065, 0.03969, 0 };
    static constexpr double dFilter_N2[] = { -0.2665, -0.2437, -0.223, -0.1908, -0.1392, -0.08059, -0.05543, -0.03568, -0.008298, 0.004481, 0 };
    static constexpr double yFilter_TA[] = { 0.0286, 0.4412, 0.6463, 0.5852, 0.3411, 0.09139, 0.2113, 0.2335, 0.07724, 0.002251, 0 };
    static constexpr double dFilter_TA[] = { -0.1163, -0.13, -0.1395, -0.153, -0.1234, -0.05399, -0.006715, 0.02782, 0.0728, 0.06983, 0 };
    static constexpr double yFilter_TB[] = { -25.44, -23.29, -21.15, -16.95, -12.91, -9.198, -7.571, -6.177, -3.802, -1.795, 0 };
    static constexpr double dFilter_TB[] = { -0.1957, -0.1588, -0.1176, -0.05696, -0.01592, 0.007384, 0.01407, 0.01791, 0.02008, 0.01658, 0 };
    static constexpr double yFilter_TLF[] = { -3.352, -2.839, -2.414, -1.793, -1.366, -1.006, -0.7267, -0.5021, -0.2051, -0.0609, 0 };
    static constexpr double dFilter_TLF[] = { 0.01021, -0.001789, -0.01895, -0.05599, -0.06462, -0.0487, -0.03278, -0.01973, -0.0009333, 0.007812, 0 };
    static constexpr double yFilter_TLQ[] = { -0.9264, -0.9367, -0.9517, -0.9785, -0.9246, -0.7409, -0.5609, -0.4069, -0.1885, -0.05446, 0 };
    static constexpr double dFilter_TLQ[] = { -0.02204, -0.01717, -0.01227, -0.005484, -0.009976, -0.00945, -0.005217, -0.002993, 0.001444, 0.003681, 0 };
    static constexpr double yFilter_THF[] = { 0.8766, 0.7011, 0.5285, 0.2114, -0.04351, -0.2198, -0.2629, -0.2672, -0.2164, -0.12, 0 };
    static constexpr double dFilter_THF[] = { 0.1186, 0.09324, 0.06763, 0.02735, 0.001038, -0.01295, -0.01598, -0.01678, -0.01494, -0.009969, 0 };
    static constexpr double yFilter_TILTL[] = { 0.3718, 0.4313, 0.4982, 0.633, 0.7806, 0.8453, 0.7971, 0.7147, 0.5224, 0.2989, 0 };
    static constexpr double dFilter_TILTL[] = { -0.03654, -0.02781, -0.01165, 0.0127, 0.03112, 0.04371, 0.04912, 0.05264, 0.05089, 0.03666, 0 };
    static constexpr double yFilter_TILTLF[] = { -0.7545, -0.7147, -0.6799, -0.6165, -0.5586, -0.4662, -0.3916, -0.3203, -0.1971, -0.09932, 0 };
    static constexpr double dFilter_TILTLF[] = { -0.06192, -0.06003, -0.06315, -0.07083, -0.07289, -0.07085, -0.067, -0.06075, -0.04305, -0.02285, 0 };
    static constexpr double yFilter_TILTH[] = { -3.5, -3.181, -2.95, -2.586, -2.002, -1.139, -0.4972, -0.1095, 0.1969, 0.2282, 0 };
    static constexpr double dFilter_TILTH[] = { -0.2462, -0.274, -0.3062, -0.3481, -0.2599, -0.1292, -0.05716, -0.008737, 0.05204, 0.05622, 0 };
    static constexpr double yFilter_TILTHF[] = { 0.01412, 0.06315, 0.09608, 0.116, 0.06492, -0.02859, -0.03802, -0.03613, -0.02895, -0.0214, 0 };
    static constexpr double dFilter_TILTHF[] = { 0.03079, 0.02323, 0.01453, 0.002891, 0.001186, -0.003241, -0.006404, -0.009807, -0.01634, -0.01603, 0 };
    static constexpr double yFilter_SLP[] = { -0.5006, -0.5173, -0.5456, -0.6158, -0.6962, -0.6763, -0.6099, -0.5424, -0.3364, -0.1409, 0 };
    static constexpr double dFilter_SLP[] = { 0.0452, 0.02378, 0.0008252, -0.03333, -0.03984, -0.02495, -0.01161, 0.003536, 0.03145, 0.03805, 0 };
    static constexpr double yFilter_LP3F[] = { 0.1859, 0.191, 0.1864, 0.1448, 0.05223, -0.05548, -0.05872, -0.03841, 0.01158, 0.01839, 0 };
    static constexpr double dFilter_LP3F[] = { 0.01243, 0.0106, 0.007511, -0.001809, -0.005734, -0.006163, -0.004261, -0.002216, 0.002839, 0.00361, 0 };
    static constexpr double yFilter_G3[] = { -1.879, -1.182, -0.6954, -0.2538, -0.08363, 0.02038, 0.2574, 0.3435, 0.2296, 0.1175, 0 };
    static constexpr double dFilter_G3[] = { -0.4705, -0.4228, -0.3682, -0.2781, -0.1812, -0.06587, -0.0004916, 0.04651, 0.1042, 0.0886, 0 };
    static constexpr double yFilter_B3[] = { -0.002218, -0.001167, -2.262e-05, 0.0015, 0.000781, -0.001463, -0.002813, -0.003742, -0.004897, -0.003444, 0 };
    static constexpr double dFilter_B3[] = { -0.001162, -0.0004325, 0.0003987, 0.001461, 0.001124, 0.0003111, -0.0001393, -0.0005553, -0.001146, -0.001057, 0 };
    static constexpr double yFilter_N3[] = { -0.008546, -0.006065, -0.003444, 0.0005926, 0.002136, 0.002081, 0.001953, 0.001645, 0.0004255, -0.0001707, 0 };
    static constexpr double yFilter_POF[] = { -0.1276, -0.1246, -0.1239, -0.1319, -0.1631, -0.1861, -0.1691, -0.1308, -0.02986, 0.01536, 0 };
    static constexpr double dFilter_POF[] = { 0.002479, 0.003055, 0.00349, 0.005085, 0.006549, 0.008717, 0.0104, 0.01112, 0.009904, 0.00714, 0 };
    static constexpr double yFilter_POQ[] = { 0.003157, 0.01108, 0.01483, 0.009677, -0.01526, -0.03953, -0.02572, -0.006291, 0.01811, 0.01477, 0 };
    static constexpr double yFilter_PPF[] = { -0.4431, -0.3989, -0.3507, -0.2504, -0.1706, -0.1137, -0.06842, -0.04283, -0.03442, -0.003617, 0 };
    static constexpr double dFilter_PPF[] = { -0.0465, -0.04455, -0.04434, -0.04604, -0.03824, -0.03337, -0.03068, -0.02442, -0.004529, 0.006705, 0 };
    static constexpr double yFilter_P1F[] = { -0.03434, -0.04577, -0.06274, -0.08622, -0.07282, 0.002762, 0.00252, -0.000803, 0.001901, 0.01737, 0 };
    static constexpr double dFilter_P1F[] = { -0.07773, -0.06885, -0.07231, -0.07834, -0.06529, -0.04966, -0.0371, -0.02097, 0.006894, 0.01689, 0 };
    static constexpr double yFilter_P1Q[] = { -0.04671, -0.06624, -0.08036, -0.08872, -0.08474, -0.0696, -0.04301, -0.02385, -0.02059, -0.001179, 0 };
    static constexpr double dFilter_P1Q[] = { 0.0252, 0.00858, -0.009562, -0.03601, -0.03595, -0.0229, -0.01538, -0.009528, -0.004896, -0.003535, 0 };
    static constexpr double yFilter_P1G[] = { 0.456, 0.5082, 0.5164, 0.5272, 0.5982, 0.7587, 0.7204, 0.698, 0.688, 0.4205, 0 };
    static constexpr double dFilter_P1G[] = { 0.1833, 0.1306, 0.0722, 0.01486, -0.01368, 0.0134, 0.03563, 0.04464, 0.01182, -0.01408, 0 };
    static constexpr double yFilter_P2F[] = { 0.06739, 0.0563, 0.04953, 0.04999, 0.05208, 0.0475, 0.04368, 0.04093, 0.02327, 0.002911, 0 };
    static constexpr double dFilter_P2F[] = { 0.02129, 0.01755, 0.01409, 0.01178, 0.01002, 0.01082, 0.009856, 0.005661, -0.008608, -0.01528, 0 };
    static constexpr double yFilter_P2Q[] = { -0.01157, 0.001636, 0.01182, 0.0246, 0.02525, 0.01949, 0.01813, 0.0183, 0.02084, 0.01688, 0 };
    static constexpr double dFilter_P2Q[] = { -0.001987, -0.001919, -0.001442, 0.0007512, 0.001392, 0.001509, 0.00299, 0.005187, 0.009662, 0.009543, 0 };
    static constexpr double yFilter_P2G[] = { 0.2213, 0.152, 0.02707, -0.1986, -0.2386, -0.04744, -0.08669, -0.08377, 0.04404, 0.05066, 0 };
    static constexpr double dFilter_P2G[] = { 0.1899, 0.1302, 0.04299, -0.07618, -0.1024, -0.07214, -0.04636, -0.02799, -0.03484, -0.0451, 0 };
    static constexpr double yFilter_P3F[] = { -0.009525, -0.00632, -0.0007648, 0.007103, 0.02832, 0.01208, 0.03113, 0.02948, 0.00391, -0.005619, 0 };
    static constexpr double dFilter_P3F[] = { -0.03746, -0.02324, -0.003788, 0.02433, 0.02886, 0.01779, 0.01026, 0.004112, 0.007028, 0.01164, 0 };
    static constexpr double yFilter_P3Q[] = { 0.03512, 0.0366, 0.04534, 0.0647, 0.06155, 0.05183, 0.04357, 0.0416, 0.04176, 0.02898, 0 };
    static constexpr double dFilter_P3Q[] = { -0.003347, -0.0002475, 0.003355, 0.005578, 0.00154, 0.00268, 0.005126, 0.007299, 0.006016, 0.003074, 0 };
    static constexpr double yFilter_P3G[] = { -1.143, -0.6531, -0.3052, -0.01235, 0.02285, -0.03477, 0.01979, 0.03523, 0.09639, 0.1583, 0 };
    static constexpr double dFilter_P3G[] = { -0.3215, -0.2434, -0.1684, -0.06875, -0.05109, -0.09453, -0.09819, -0.07159, 0.05099, 0.1174, 0 };
    static constexpr double yFilter_HSF[] = { 0.05802, 0.05873, 0.06055, 0.06393, 0.05758, 0.02548, -0.001324, -0.0224, -0.04833, -0.04419, 0 };
    static constexpr double dFilter_HSF[] = { 0.01149, 0.01291, 0.01459, 0.01799, 0.01708, 0.007143, -0.0005939, -0.008257, -0.01978, -0.01938, 0 };
    static constexpr double yFilter_HSG[] = { -0.0758, -0.06627, -0.06645, -0.08453, -0.1217, -0.0816, -0.01965, 0.01037, 0.04679, 0.02911, 0 };
    static constexpr double dFilter_HSG[] = { -0.005992, -0.01669, -0.02958, -0.05384, -0.05957, -0.03312, -0.01315, 0.001094, 0.005459, 0.002882, 0 };
    static constexpr double yFilter_OUT[] = { -1.679, -0.9779, -0.5065, -0.1435, -0.1677, -0.3172, -0.1682, -0.08893, -0.05203, -0.0517, 0 };
    static constexpr double dFilter_OUT[] = { -0.8409, -0.6759, -0.5053, -0.2126, -0.02538, 0.05926, 0.08895, 0.09315, 0.1018, 0.08742, 0 };
    static constexpr Curve cFilter[] = { { HP1F, yFilter_HP1F, dFilter_HP1F }, { HP1Q, yFilter_HP1Q, dFilter_HP1Q }, { HP2F, yFilter_HP2F, dFilter_HP2F }, { HP2Q, yFilter_HP2Q, dFilter_HP2Q }, { LP1F, yFilter_LP1F, dFilter_LP1F }, { LP1Q, yFilter_LP1Q, dFilter_LP1Q }, { PKF, yFilter_PKF, dFilter_PKF }, { PKQ, yFilter_PKQ, nullptr }, { PKG, yFilter_PKG, nullptr }, { G1, yFilter_G1, dFilter_G1 }, { B1, yFilter_B1, nullptr }, { N1, yFilter_N1, dFilter_N1 }, { HP3F, yFilter_HP3F, dFilter_HP3F }, { HP3Q, yFilter_HP3Q, dFilter_HP3Q }, { LP2F, yFilter_LP2F, dFilter_LP2F }, { LP2Q, yFilter_LP2Q, dFilter_LP2Q }, { PMF, yFilter_PMF, dFilter_PMF }, { PMQ, yFilter_PMQ, dFilter_PMQ }, { PMG, yFilter_PMG, dFilter_PMG }, { G2, yFilter_G2, dFilter_G2 }, { BIAS, yFilter_BIAS, dFilter_BIAS }, { N2, yFilter_N2, dFilter_N2 }, { TA, yFilter_TA, dFilter_TA }, { TB, yFilter_TB, dFilter_TB }, { TLF, yFilter_TLF, dFilter_TLF }, { TLQ, yFilter_TLQ, dFilter_TLQ }, { THF, yFilter_THF, dFilter_THF }, { TILTL, yFilter_TILTL, dFilter_TILTL }, { TILTLF, yFilter_TILTLF, dFilter_TILTLF }, { TILTH, yFilter_TILTH, dFilter_TILTH }, { TILTHF, yFilter_TILTHF, dFilter_TILTHF }, { SLP, yFilter_SLP, dFilter_SLP }, { LP3F, yFilter_LP3F, dFilter_LP3F }, { G3, yFilter_G3, dFilter_G3 }, { B3, yFilter_B3, dFilter_B3 }, { N3, yFilter_N3, nullptr }, { POF, yFilter_POF, dFilter_POF }, { POQ, yFilter_POQ, nullptr }, { PPF, yFilter_PPF, dFilter_PPF }, { P1F, yFilter_P1F, dFilter_P1F }, { P1Q, yFilter_P1Q, dFilter_P1Q }, { P1G, yFilter_P1G, dFilter_P1G }, { P2F, yFilter_P2F, dFilter_P2F }, { P2Q, yFilter_P2Q, dFilter_P2Q }, { P2G, yFilter_P2G, dFilter_P2G }, { P3F, yFilter_P3F, dFilter_P3F }, { P3Q, yFilter_P3Q, dFilter_P3Q }, { P3G, yFilter_P3G, dFilter_P3G }, { HSF, yFilter_HSF, dFilter_HSF }, { HSG, yFilter_HSG, dFilter_HSG }, { OUTDB, yFilter_OUT, dFilter_OUT } };
    static constexpr Knob kFilter { 11, xFilter, 51, cFilter };
    static constexpr double xScoop[] = { 0, 0.125, 0.25, 0.375, 0.5, 0.625, 0.75, 0.875, 0.9375, 1 };
    static constexpr double yScoop_HP1F[] = { 0.003812, 0.01538, 0.01477, 0.003619, 0, 0.002695, -0.0009551, -0.04606, -0.06853, -0.08985 };
    static constexpr double dScoop_HP1F[] = { 0.04739, 0.03193, 0.01345, 0.00305, 0, -0.01276, -0.02281, -0.01924, -0.01377, -0.007335 };
    static constexpr double yScoop_HP1Q[] = { 0.006969, -0.006485, -0.01798, -0.01926, 0, 0.04764, 0.1183, 0.2125, 0.2686, 0.331 };
    static constexpr double yScoop_HP2F[] = { 0.07052, 0.0462, 0.02732, 0.02024, 0, -0.02239, -0.01839, -0.002786, -0.0007289, -0.002664 };
    static constexpr double dScoop_HP2F[] = { 0.01482, 0.01541, 0.0129, 0.005541, 0, -0.007068, -0.003538, 0.005505, 0.005933, 0.005164 };
    static constexpr double yScoop_HP2Q[] = { -0.1484, -0.1074, -0.06551, -0.02669, 0, -0.04526, -0.06299, -0.03798, -0.009649, 0.02677 };
    static constexpr double dScoop_HP2Q[] = { -0.01179, 0.0007426, 0.0027, 0.0007341, 0, -0.0005843, -0.003626, -0.0118, -0.01291, -0.01262 };
    static constexpr double yScoop_LP1F[] = { 0.5124, 0.3593, 0.2215, 0.1043, 0, -0.03643, -0.04284, -0.03899, -0.03725, -0.035 };
    static constexpr double dScoop_LP1F[] = { -0.003726, -0.01271, -0.01204, 0.0001244, 0, 0.002526, 0.00603, 0.007531, 0.00557, 0.002931 };
    static constexpr double yScoop_LP1Q[] = { 0.1099, 0.09483, 0.06985, 0.03425, 0, -0.01969, -0.02261, -0.01845, -0.01816, -0.02089 };
    static constexpr double dScoop_LP1Q[] = { 0.01115, 0.01593, 0.01238, 0.005335, 0, -0.003489, -0.004189, -0.004464, -0.003567, -0.002452 };
    static constexpr double yScoop_PKF[] = { -0.0001671, -0.0007325, -0.001426, -0.0003406, 0, -0.003345, -0.004521, 0.01487, 0.03015, 0.04843 };
    static constexpr double dScoop_PKF[] = { -0.03198, -0.01923, -0.01098, -0.005129, 0, -0.00367, -0.006232, -0.0054, -0.004114, -0.002575 };
    static constexpr double yScoop_PKQ[] = { -0.009215, -0.001549, 0.002732, 0.002593, 0, 0.001897, 0.00114, -0.001825, -0.003975, -0.00626 };
    static constexpr double dScoop_PKQ[] = { -0.014, -0.008989, -0.003893, -0.0007863, 0, 0.0001986, 0.0003893, 0.0005703, 0.0005669, 0.000507 };
    static constexpr double yScoop_PKG[] = { 0.1709, 0.1238, 0.04486, 0.0167, 0, 0.09786, 0.04018, -0.2842, -0.5546, -0.8943 };
    static constexpr double dScoop_PKG[] = { -0.2663, -0.2059, -0.12, -0.03259, 0, 0.04411, 0.06167, 0.0912, 0.09725, 0.09626 };
    static constexpr double yScoop_G1[] = { 1.413, 1.122, 0.8112, 0.4536, 0, -0.3656, -0.5734, -0.7698, -0.95, -1.219 };
    static constexpr double dScoop_G1[] = { 0.1729, 0.1984, 0.238, 0.183, 0, -0.04932, -0.08163, -0.09218, -0.08329, -0.0699 };
    static constexpr double yScoop_B1[] = { 0.0008203, -0.0002459, -0.002146, -0.001376, 0, 0.0001507, -0.000232, -0.001067, -0.0007736, 0.0003578 };
    static constexpr double dScoop_B1[] = { 0.0003272, 0.0005843, 0.001208, 0.001271, 0, -0.0008858, -0.001711, -0.001674, -0.0007603, 0.0002302 };
    static constexpr double yScoop_N1[] = { 0.02416, 0.01338, -0.002133, -0.009174, 0, 0.009744, 0.01206, -0.01448, -0.03523, -0.05779 };
    static constexpr double dScoop_N1[] = { -0.001264, 0.0008815, 0.00158, 0.0007178, 0, 0.003109, 0.008656, 0.01259, 0.009469, 0.005337 };
    static constexpr double yScoop_HP3F[] = { 0.02801, 0.02984, 0.01136, 0.01117, 0, 0.01573, 0.02902, 0.02292, 0.01783, 0.01274 };
    static constexpr double dScoop_HP3F[] = { 0.02732, 0.04178, 0.03741, 0.01712, 0, -0.0148, -0.02443, -0.03795, -0.04491, -0.05053 };
    static constexpr double yScoop_HP3Q[] = { -0.0007266, -0.0176, -0.02105, -0.01286, 0, -0.01928, -0.03866, -0.04875, -0.04573, -0.03817 };
    static constexpr double dScoop_HP3Q[] = { 0.02704, 0.003638, -0.009511, -0.008664, 0, 0.00177, -0.007193, -0.01772, -0.01925, -0.0192 };
    static constexpr double yScoop_LP2F[] = { 0.001664, 0.0245, 0.02502, 0.0167, 0, 0.02246, 0.02751, -0.03255, -0.1289, -0.2783 };
    static constexpr double dScoop_LP2F[] = { 0.01383, 0.01318, 0.01456, 0.01241, 0, -0.0006724, -0.009393, -0.01628, -0.01846, -0.01958 };
    static constexpr double yScoop_LP2Q[] = { -0.06699, -0.003846, 0.01738, 0.004795, 0, 0.04465, 0.09332, 0.1512, 0.1866, 0.2261 };
    static constexpr double dScoop_LP2Q[] = { -0.04766, -0.01101, 0.0132, 0.01254, 0, -0.007453, -0.01372, -0.008647, -0.005117, -0.0014 };
    static constexpr double yScoop_PMF[] = { -0.02664, -0.03521, -0.04056, -0.02842, 0, -0.0133, -0.006148, 0.02546, 0.05445, 0.09167 };
    static constexpr double dScoop_PMF[] = { 0.06731, 0.05301, 0.03242, 0.009183, 0, -0.005577, -0.01507, -0.03494, -0.04349, -0.05018 };
    static constexpr double yScoop_PMQ[] = { -0.02198, -0.00615, 0.003617, 0.00519, 0, -0.006188, -0.00178, 0.00137, 0.008469, 0.01995 };
    static constexpr double dScoop_PMQ[] = { -0.01981, -0.001594, 0.01157, 0.01162, 0, -0.002889, -0.004501, -0.004727, -0.004185, -0.003492 };
    static constexpr double yScoop_PMG[] = { -1.021, -0.7233, -0.4805, -0.1889, 0, 0.08631, 0.1048, 0.1043, 0.07875, 0.029 };
    static constexpr double dScoop_PMG[] = { -0.1244, -0.09477, -0.07113, -0.04804, 0, -0.00396, 0.001495, -0.007704, -0.004615, 0.0009961 };
    static constexpr double yScoop_G2[] = { 1.114, 0.8643, 0.5657, 0.2832, 0, -0.1924, -0.2345, -0.1965, -0.2341, -0.3426 };
    static constexpr double dScoop_G2[] = { 0.3818, 0.3886, 0.3477, 0.2134, 0, -0.05781, -0.1076, -0.1067, -0.09407, -0.07741 };
    static constexpr double yScoop_BIAS[] = { -0.00675, -0.006925, -0.006464, -0.003548, 0, 0.0004101, 0.002553, 0.003432, 0.00336, 0.003162 };
    static constexpr double dScoop_BIAS[] = { 0.003291, 0.005566, 0.005, 0.001422, 0, 2.443e-05, -0.0008007, -0.0007988, -0.0006142, -0.0003471 };
    static constexpr double yScoop_N2[] = { 0.1321, 0.02376, -0.05829, -0.06889, 0, 0.08325, 0.2254, 0.3804, 0.4539, 0.5265 };
    static constexpr double dScoop_N2[] = { 0.03433, 0.0152, 0.0007844, -0.007956, 0, -0.01064, -0.005574, 0.01581, 0.02188, 0.02593 };
    static constexpr double yScoop_TA[] = { -1.195, -1.025, -0.7316, -0.3589, 0, 0.1015, 0.393, 0.7398, 0.8819, 0.9789 };
    static constexpr double dScoop_TA[] = { -0.008674, -0.0829, -0.05012, -0.007099, 0, -0.03876, -0.05785, -0.04077, -0.01933, 0.004325 };
    static constexpr double yScoop_TB[] = { 1, 0.6463, 0.3653, 0.1436, 0, -0.07848, -0.1039, -0.1195, -0.1299, -0.1439 };
    static constexpr double dScoop_TB[] = { -0.127, -0.1462, -0.09516, -0.04087, 0, 0.01291, 0.01205, 0.005118, 0.00174, -0.001427 };
    static constexpr double yScoop_TLF[] = { 0.375, 0.2947, 0.1803, 0.07129, 0, -0.007152, -0.0178, -0.163, -0.3112, -0.506 };
    static constexpr double dScoop_TLF[] = { -0.1159, -0.1143, -0.08782, -0.0473, 0, 0.01765, 0.04352, 0.1162, 0.1558, 0.1941 };
    static constexpr double yScoop_TLQ[] = { -0.3727, -0.2495, -0.1785, -0.1003, 0, 0.1104, 0.2005, 0.3229, 0.4048, 0.4961 };
    static constexpr double dScoop_TLQ[] = { 0.113, 0.09552, 0.06633, 0.03591, 0, -0.0433, -0.09424, -0.1291, -0.1373, -0.1419 };
    static constexpr double yScoop_THF[] = { -0.9545, -0.6836, -0.4333, -0.2011, 0, 0.1528, 0.2683, 0.3662, 0.413, 0.4599 };
    static constexpr double dScoop_THF[] = { 0.04028, 0.04312, 0.02729, 0.012, 0, -0.004289, -0.004072, -0.001606, -0.0004218, 0.0006893 };
    static constexpr double yScoop_TILTL[] = { 0.2061, 0.1221, 0.07176, 0.01865, 0, 0.0323, 0.04024, 0.03459, 0.01757, -0.00927 };
    static constexpr double dScoop_TILTL[] = { -0.07063, -0.07739, -0.03266, 0.0006676, 0, 0.02662, 0.04891, 0.05881, 0.05538, 0.04742 };
    static constexpr double yScoop_TILTLF[] = { -0.247, -0.1534, -0.08215, -0.03049, 0, -0.01314, -0.05514, -0.1148, -0.1448, -0.1749 };
    static constexpr double dScoop_TILTLF[] = { 0.03073, 0.01575, -0.004184, -0.01311, 0, -0.009443, -0.01966, -0.02818, -0.02968, -0.02943 };
    static constexpr double yScoop_TILTH[] = { 0.7283, 0.2556, -0.09124, -0.1437, 0, 0.221, 0.2749, 0.1139, -0.1562, -0.5697 };
    static constexpr double dScoop_TILTH[] = { -0.05352, -0.1995, -0.2083, -0.1419, 0, 0.03541, -0.008028, 0.0142, 0.01646, 0.01691 };
    static constexpr double yScoop_TILTHF[] = { 0.03018, 0.002927, -0.01935, -0.01972, 0, 0.009162, 0.03595, 0.08084, 0.1108, 0.1447 };
    static constexpr double dScoop_TILTHF[] = { -0.05586, -0.01716, 0.003414, 0.002977, 0, 0.00143, 0.004982, 0.005417, 0.005439, 0.005346 };
    static constexpr double yScoop_SLP[] = { 1.157, 0.8943, 0.6239, 0.3318, 0, -0.392, -0.8342, -1.366, -1.734, -2.195 };
    static constexpr double dScoop_SLP[] = { 0.0001156, 0.0008531, 0.001532, 0.001664, 0, -0.00551, -0.00497, 0.01132, 0.01821, 0.02387 };
    static constexpr double yScoop_LP3F[] = { 2.534, 1.859, 1.198, 0.5659, 0, -0.4762, -0.9028, -1.327, -1.566, -1.83 };
    static constexpr double dScoop_LP3F[] = { 0.008819, 0.003583, -0.0001258, -0.001278, 0, -0.001528, 0.0006223, 0.007623, 0.008892, 0.009315 };
    static constexpr double yScoop_G3[] = { -0.1297, -0.234, -0.2471, -0.145, 0, -0.03163, 0.1142, 0.2908, 0.3447, 0.3538 };
    static constexpr double dScoop_G3[] = { -0.1856, -0.2554, -0.1603, -0.05455, 0, -0.01318, -0.03635, -0.03449, -0.01852, 0.0008909 };
    static constexpr double yScoop_B3[] = { -0.01183, -0.009166, -0.005176, -0.001423, 0, -0.0002374, -0.0008362, -0.001209, -0.001097, -0.0007857 };
    static constexpr double dScoop_B3[] = { -0.003467, -0.001904, -0.0005095, 0.0001111, 0, 0.0002629, -0.0001834, -0.0008199, -0.0009303, -0.0009267 };
    static constexpr double yScoop_N3[] = { -0.01064, -0.008292, -0.005321, -0.00258, 0, 0.002817, 0.003841, 0.004323, 0.004872, 0.005748 };
    static constexpr double yScoop_POF[] = { 1.968, 1.416, 0.8811, 0.3924, 0, -0.2421, -0.4078, -0.5642, -0.6473, -0.7295 };
    static constexpr double dScoop_POF[] = { 0.01891, 0.009213, 0.001584, -0.002085, 0, 0.01126, 0.01935, 0.02581, 0.0274, 0.02734 };
    static constexpr double yScoop_POQ[] = { 0.04496, 0.01845, -0.003946, -0.01155, 0, 0.01311, 0.02928, 0.04667, 0.04772, 0.04295 };
    static constexpr double dScoop_POQ[] = { 0.003116, 0.0005567, -0.001358, -0.001447, 0, 0.0007828, 0.001312, 0.004855, 0.005995, 0.006631 };
    static constexpr double yScoop_PPF[] = { 1.099, 0.8006, 0.5238, 0.2655, 0, -0.3283, -0.7094, -1.099, -1.29, -1.477 };
    static constexpr double dScoop_PPF[] = { 0.01132, 0.0002715, 0.0004572, -0.002294, 0, -0.01215, -0.008488, 0.0007379, 0.003882, 0.006152 };
    static constexpr double yScoop_P1F[] = { 0.08401, 0.08452, 0.06859, 0.02727, 0, -0.02461, -0.1184, -0.1758, -0.1718, -0.1476 };
    static constexpr double dScoop_P1F[] = { 0.07276, 0.0168, -0.0103, -0.007822, 0, -0.0229, -0.0217, -0.001869, 0.007997, 0.0167 };
    static constexpr double yScoop_P1Q[] = { -0.2652, -0.1936, -0.129, -0.05999, 0, 0.01738, -0.01893, -0.06765, -0.09824, -0.1328 };
    static constexpr double dScoop_P1Q[] = { -0.01039, -0.01323, -0.0185, -0.01437, 0, 0.001987, 0.001944, 1.857e-05, -0.002659, -0.005466 };
    static constexpr double yScoop_P1G[] = { 0.6243, 0.997, 1.113, 0.7433, 0, -0.8675, -2.185, -3.884, -4.807, -5.771 };
    static constexpr double dScoop_P1G[] = { 0.05737, 0.04892, -0.03644, -0.04099, 0, 0.05246, 0.0209, -0.04225, -0.06106, -0.07214 };
    static constexpr double yScoop_P2F[] = { -0.08839, -0.05323, -0.02697, -0.009192, 0, 0.02607, 0.03951, 0.04305, 0.0393, 0.03271 };
    static constexpr double dScoop_P2F[] = { -0.03066, -0.008475, -0.00115, 0.002037, 0, 0.005293, 0.002125, -0.0031, -0.005679, -0.007837 };
    static constexpr double yScoop_P2Q[] = { 0.05595, 0.02935, 0.009585, -0.0006992, 0, 0.01329, 0.02133, 0.02112, 0.02287, 0.02652 };
    static constexpr double dScoop_P2Q[] = { 0.02444, 0.007103, -0.002294, -0.003183, 0, 0.003329, 0.003293, 0.0005151, -0.0003333, -0.0009303 };
    static constexpr double yScoop_P2G[] = { -0.574, 0.0648, 0.4473, 0.3286, 0, -0.2967, -0.6987, -1.246, -1.531, -1.835 };
    static constexpr double dScoop_P2G[] = { 0.05397, 0.05482, -0.02742, -0.0507, 0, -0.009402, -0.03345, -0.04987, -0.04344, -0.03165 };
    static constexpr double yScoop_P3F[] = { -0.09274, -0.1013, -0.07843, -0.02942, 0, -0.003165, 0.009241, 0.02223, 0.02001, 0.01324 };
    static constexpr double dScoop_P3F[] = { 0.001606, -0.002641, 0.01325, 0.01465, 0, -0.00107, -0.003197, -0.0002604, 0.0006055, 0.001268 };
    static constexpr double yScoop_P3Q[] = { -0.05053, -0.05881, -0.04934, -0.02445, 0, 0.05906, 0.08664, 0.08368, 0.0701, 0.05104 };
    static constexpr double dScoop_P3Q[] = { -0.006269, -0.01121, -0.011, -0.003011, 0, 0.005926, 0.00915, 0.005424, 0.002208, -0.001078 };
    static constexpr double yScoop_P3G[] = { 3.098, 2.149, 1.205, 0.4393, 0, 0.09521, 0.1769, 0.1847, 0.1816, 0.1698 };
    static constexpr double dScoop_P3G[] = { 0.2337, -0.01119, -0.05606, -0.03355, 0, -0.005865, 0.007025, 0.03234, 0.05245, 0.07139 };
    static constexpr double yScoop_HSF[] = { -0.264, -0.1354, -0.03549, 0.004638, 0, -0.008859, -0.02658, -0.05548, -0.07477, -0.09862 };
    static constexpr double dScoop_HSF[] = { -0.05216, -0.01243, 0.008697, 0.008467, 0, -0.0001223, 0.001207, 0.0006385, 0.0002951, -0.0001175 };
    static constexpr double yScoop_HSG[] = { 1.069, 0.5997, 0.1855, 0.0007304, 0, 0.01708, 0.03472, 0.03304, 0.01597, -0.003918 };
    static constexpr double dScoop_HSG[] = { -0.01708, -0.05117, -0.06944, -0.04152, 0, 0.0217, 0.02321, 0.0264, 0.02643, 0.02457 };
    static constexpr double yScoop_OUT[] = { -0.3401, -0.4509, -0.4156, -0.1878, 0, -0.134, -0.174, -0.1494, -0.231, -0.4004 };
    static constexpr double dScoop_OUT[] = { -0.9058, -0.8436, -0.5919, -0.284, 0, 0.1724, 0.2545, 0.3793, 0.4502, 0.5167 };
    static constexpr Curve cScoop[] = { { HP1F, yScoop_HP1F, dScoop_HP1F }, { HP1Q, yScoop_HP1Q, nullptr }, { HP2F, yScoop_HP2F, dScoop_HP2F }, { HP2Q, yScoop_HP2Q, dScoop_HP2Q }, { LP1F, yScoop_LP1F, dScoop_LP1F }, { LP1Q, yScoop_LP1Q, dScoop_LP1Q }, { PKF, yScoop_PKF, dScoop_PKF }, { PKQ, yScoop_PKQ, dScoop_PKQ }, { PKG, yScoop_PKG, dScoop_PKG }, { G1, yScoop_G1, dScoop_G1 }, { B1, yScoop_B1, dScoop_B1 }, { N1, yScoop_N1, dScoop_N1 }, { HP3F, yScoop_HP3F, dScoop_HP3F }, { HP3Q, yScoop_HP3Q, dScoop_HP3Q }, { LP2F, yScoop_LP2F, dScoop_LP2F }, { LP2Q, yScoop_LP2Q, dScoop_LP2Q }, { PMF, yScoop_PMF, dScoop_PMF }, { PMQ, yScoop_PMQ, dScoop_PMQ }, { PMG, yScoop_PMG, dScoop_PMG }, { G2, yScoop_G2, dScoop_G2 }, { BIAS, yScoop_BIAS, dScoop_BIAS }, { N2, yScoop_N2, dScoop_N2 }, { TA, yScoop_TA, dScoop_TA }, { TB, yScoop_TB, dScoop_TB }, { TLF, yScoop_TLF, dScoop_TLF }, { TLQ, yScoop_TLQ, dScoop_TLQ }, { THF, yScoop_THF, dScoop_THF }, { TILTL, yScoop_TILTL, dScoop_TILTL }, { TILTLF, yScoop_TILTLF, dScoop_TILTLF }, { TILTH, yScoop_TILTH, dScoop_TILTH }, { TILTHF, yScoop_TILTHF, dScoop_TILTHF }, { SLP, yScoop_SLP, dScoop_SLP }, { LP3F, yScoop_LP3F, dScoop_LP3F }, { G3, yScoop_G3, dScoop_G3 }, { B3, yScoop_B3, dScoop_B3 }, { N3, yScoop_N3, nullptr }, { POF, yScoop_POF, dScoop_POF }, { POQ, yScoop_POQ, dScoop_POQ }, { PPF, yScoop_PPF, dScoop_PPF }, { P1F, yScoop_P1F, dScoop_P1F }, { P1Q, yScoop_P1Q, dScoop_P1Q }, { P1G, yScoop_P1G, dScoop_P1G }, { P2F, yScoop_P2F, dScoop_P2F }, { P2Q, yScoop_P2Q, dScoop_P2Q }, { P2G, yScoop_P2G, dScoop_P2G }, { P3F, yScoop_P3F, dScoop_P3F }, { P3Q, yScoop_P3Q, dScoop_P3Q }, { P3G, yScoop_P3G, dScoop_P3G }, { HSF, yScoop_HSF, dScoop_HSF }, { HSG, yScoop_HSG, dScoop_HSG }, { OUTDB, yScoop_OUT, dScoop_OUT } };
    static constexpr Knob kScoop { 10, xScoop, 51, cScoop };
    static constexpr double xCrunch[] = { 0, 0.125, 0.25, 0.5, 0.75, 0.875, 1 };
    static constexpr double yCrunch_HP1F[] = { -0.09896, -0.06282, -0.04033, -0.03787, -0.02111, -0.008037, 0 };
    static constexpr double dCrunch_HP1F[] = { -0.006716, -0.009971, -0.01353, -0.02087, -0.008378, -0.0006109, 0 };
    static constexpr double yCrunch_HP1Q[] = { 0.04959, 0.05885, 0.06175, 0.04596, 0.01501, 0.005658, 0 };
    static constexpr double dCrunch_HP1Q[] = { 0.005919, 0.007167, 0.01023, 0.01183, 0.006974, 0.002052, 0 };
    static constexpr double yCrunch_HP2F[] = { -0.1151, -0.1241, -0.08621, -0.05368, -0.03246, -0.02396, 0 };
    static constexpr double yCrunch_HP2Q[] = { -0.3575, -0.321, -0.2809, -0.1702, -0.07665, -0.02752, 0 };
    static constexpr double dCrunch_HP2Q[] = { -0.01844, -0.02051, -0.02191, -0.0115, -0.000102, 0.001426, 0 };
    static constexpr double yCrunch_LP1F[] = { 0.2956, 0.2898, 0.2769, 0.2075, 0.1001, 0.04869, 0 };
    static constexpr double dCrunch_LP1F[] = { 0.01238, 0.01724, 0.02187, 0.006054, -0.004248, -0.00333, 0 };
    static constexpr double yCrunch_LP1Q[] = { -0.01196, -0.01074, -0.01091, 0.01053, 0.01048, 0.005703, 0 };
    static constexpr double dCrunch_LP1Q[] = { -0.006361, -0.003142, 0.00059, 0.0122, 0.008498, 0.003591, 0 };
    static constexpr double yCrunch_PKF[] = { 0.00139, 0.001171, -0.00657, -0.004714, -0.0006299, 0.004096, 0 };
    static constexpr double dCrunch_PKF[] = { -0.01156, -0.02184, -0.02824, -0.01541, -0.002483, 0.001615, 0 };
    static constexpr double yCrunch_PKQ[] = { 0.005849, 0.006883, 0.00704, 0.003522, -5.743e-06, -0.001617, 0 };
    static constexpr double yCrunch_PKG[] = { 0.2507, 0.2831, 0.2667, 0.1631, 0.08853, 0.0161, 0 };
    static constexpr double dCrunch_PKG[] = { 0.07882, 0.04022, 0.01756, -0.01371, -0.01378, -0.01026, 0 };
    static constexpr double yCrunch_G1[] = { 0.005195, 0.1131, 0.07617, 0.1594, -0.007636, -0.0644, 0 };
    static constexpr double dCrunch_G1[] = { 0.2019, 0.1144, 0.1275, 0.1612, 0.06998, 0.0222, 0 };
    static constexpr double yCrunch_B1[] = { -0.002631, -0.001524, 0.0007286, 0.0005841, -0.002212, -0.001933, 0 };
    static constexpr double dCrunch_B1[] = { -0.002555, -0.0008893, -0.0006551, -0.001374, 0.001575, 0.001223, 0 };
    static constexpr double yCrunch_N1[] = { 0.06019, 0.0538, 0.04767, -0.001177, -0.02584, -0.017, 0 };
    static constexpr double dCrunch_N1[] = { 0.02083, 0.01036, 0.004423, 0.003771, 0.005429, 0.003266, 0 };
    static constexpr double yCrunch_HP3F[] = { -0.06228, -0.08466, -0.04196, -0.02789, -0.02215, -0.008315, 0 };
    static constexpr double dCrunch_HP3F[] = { -0.02652, -0.02776, -0.036, -0.0483, -0.01764, 0.0006367, 0 };
    static constexpr double yCrunch_HP3Q[] = { -0.06232, -0.06686, -0.08415, -0.07989, -0.0518, -0.01975, 0 };
    static constexpr double dCrunch_HP3Q[] = { 0.008177, 0.00248, -0.007464, -0.01722, -0.009217, -0.001646, 0 };
    static constexpr double yCrunch_LP2F[] = { -0.32, -0.3051, -0.2804, -0.2053, -0.09669, -0.05501, 0 };
    static constexpr double dCrunch_LP2F[] = { 0.04904, 0.02541, 0.01437, 0.003135, -0.008502, -0.004704, 0 };
    static constexpr double yCrunch_LP2Q[] = { 0.1775, 0.139, 0.1468, 0.1142, 0.04467, 0.01499, 0 };
    static constexpr double dCrunch_LP2Q[] = { -0.01078, -0.02264, -0.0164, -0.01231, -0.003157, 0.003686, 0 };
    static constexpr double yCrunch_PMF[] = { -0.1071, -0.1224, -0.1131, -0.06422, -0.01814, 0.0113, 0 };
    static constexpr double dCrunch_PMF[] = { -0.01647, -0.009231, -0.008479, -0.01114, -0.00376, 0.004276, 0 };
    static constexpr double yCrunch_PMQ[] = { -0.004684, -0.03355, -0.04293, -0.03262, -0.02126, -0.01233, 0 };
    static constexpr double yCrunch_PMG[] = { 2.564, 2.339, 2.064, 1.298, 0.7084, 0.2954, 0 };
    static constexpr double dCrunch_PMG[] = { -0.1373, -0.1135, -0.115, -0.04396, 0.000464, -0.02196, 0 };
    static constexpr double yCrunch_G2[] = { -4.358, -3.644, -3.031, -1.751, -0.7459, -0.386, 0 };
    static constexpr double dCrunch_G2[] = { 0.1706, 0.1524, 0.2179, 0.3058, 0.1939, 0.08828, 0 };
    static constexpr double yCrunch_BIAS[] = { -0.02574, -0.02097, -0.01773, -0.01212, -0.003329, -0.001264, 0 };
    static constexpr double dCrunch_BIAS[] = { -0.007793, -0.001284, 0.003817, 0.004075, 0.006053, 0.003367, 0 };
    static constexpr double yCrunch_N2[] = { -0.1329, -0.1037, -0.06506, -0.01521, 0.01568, 0.0155, 0 };
    static constexpr double dCrunch_N2[] = { -0.02695, -0.01382, -0.006982, -0.003741, 0.005523, 0.006627, 0 };
    static constexpr double yCrunch_TA[] = { -0.8153, -0.631, -0.5576, -0.4205, -0.2673, -0.1703, 0 };
    static constexpr double dCrunch_TA[] = { 0.04336, -0.01849, -0.0379, -0.0262, -0.0125, -0.008644, 0 };
    static constexpr double yCrunch_TB[] = { 0.02816, -7.914e-05, -0.0301, -0.08589, -0.1432, -0.1016, 0 };
    static constexpr double dCrunch_TB[] = { 0.002079, 0.007176, -0.0002528, -0.04541, -0.07509, -0.05709, 0 };
    static constexpr double yCrunch_TLF[] = { 0.06981, 0.05961, 0.05003, 0.04211, 0.01812, -0.001299, 0 };
    static constexpr double dCrunch_TLF[] = { -0.005799, -0.007368, -0.008506, -0.004647, -0.004396, 0.002363, 0 };
    static constexpr double yCrunch_TLQ[] = { -0.02013, -0.05345, -0.05259, -0.01598, 0.002969, -0.01287, 0 };
    static constexpr double dCrunch_TLQ[] = { -0.01954, -0.01468, -0.00379, 0.0117, 0.01417, 0.008373, 0 };
    static constexpr double yCrunch_THF[] = { -0.01491, -0.01437, -0.004632, 0.01105, 0.02897, 0.02203, 0 };
    static constexpr double dCrunch_THF[] = { 0.001969, -0.002023, -0.0009682, 0.01298, 0.01929, 0.01508, 0 };
    static constexpr double yCrunch_TILTL[] = { 0.3221, 0.4158, 0.4513, 0.368, 0.1273, 0.03967, 0 };
    static constexpr double dCrunch_TILTL[] = { 0.06819, 0.06476, 0.07296, 0.04548, -0.0087, -0.01978, 0 };
    static constexpr double yCrunch_TILTLF[] = { -0.6665, -0.5846, -0.4737, -0.2912, -0.09816, -0.03543, 0 };
    static constexpr double dCrunch_TILTLF[] = { -0.08626, -0.07705, -0.08211, -0.07507, -0.03331, -0.006971, 0 };
    static constexpr double yCrunch_TILTH[] = { 10.92, 9.985, 8.989, 6.23, 3.015, 1.483, 0 };
    static constexpr double dCrunch_TILTH[] = { 0.0002415, 0.003893, -0.003421, -0.1801, -0.2056, -0.07988, 0 };
    static constexpr double yCrunch_TILTHF[] = { -0.367, -0.3384, -0.2914, -0.136, -0.02997, -0.01042, 0 };
    static constexpr double dCrunch_TILTHF[] = { -0.006153, -0.02162, -0.02618, -0.004423, 0.009175, 0.009108, 0 };
    static constexpr double yCrunch_LP3F[] = { 0.1277, 0.1499, 0.15, 0.08094, 0.04321, 0.02506, 0 };
    static constexpr double dCrunch_LP3F[] = { -0.0008625, 0.00145, 0.006186, 0.01048, 0.004935, 0.002392, 0 };
    static constexpr double yCrunch_G3[] = { -2.288, -2.142, -2.078, -1.739, -1.188, -0.6977, 0 };
    static constexpr double dCrunch_G3[] = { 0.05732, -0.007372, -0.04985, -0.09602, -0.09395, -0.06454, 0 };
    static constexpr double yCrunch_B3[] = { 0.001489, -0.0006974, -0.003193, -0.006598, -0.005146, -0.003067, 0 };
    static constexpr double yCrunch_OUT[] = { -0.9405, -0.8469, -0.7044, -0.4039, -0.08416, -0.08931, 0 };
    static constexpr double dCrunch_OUT[] = { 0.03859, 0.05155, 0.05277, -0.1179, -0.1117, -0.07048, 0 };
    static constexpr Curve cCrunch[] = { { HP1F, yCrunch_HP1F, dCrunch_HP1F }, { HP1Q, yCrunch_HP1Q, dCrunch_HP1Q }, { HP2F, yCrunch_HP2F, nullptr }, { HP2Q, yCrunch_HP2Q, dCrunch_HP2Q }, { LP1F, yCrunch_LP1F, dCrunch_LP1F }, { LP1Q, yCrunch_LP1Q, dCrunch_LP1Q }, { PKF, yCrunch_PKF, dCrunch_PKF }, { PKQ, yCrunch_PKQ, nullptr }, { PKG, yCrunch_PKG, dCrunch_PKG }, { G1, yCrunch_G1, dCrunch_G1 }, { B1, yCrunch_B1, dCrunch_B1 }, { N1, yCrunch_N1, dCrunch_N1 }, { HP3F, yCrunch_HP3F, dCrunch_HP3F }, { HP3Q, yCrunch_HP3Q, dCrunch_HP3Q }, { LP2F, yCrunch_LP2F, dCrunch_LP2F }, { LP2Q, yCrunch_LP2Q, dCrunch_LP2Q }, { PMF, yCrunch_PMF, dCrunch_PMF }, { PMQ, yCrunch_PMQ, nullptr }, { PMG, yCrunch_PMG, dCrunch_PMG }, { G2, yCrunch_G2, dCrunch_G2 }, { BIAS, yCrunch_BIAS, dCrunch_BIAS }, { N2, yCrunch_N2, dCrunch_N2 }, { TA, yCrunch_TA, dCrunch_TA }, { TB, yCrunch_TB, dCrunch_TB }, { TLF, yCrunch_TLF, dCrunch_TLF }, { TLQ, yCrunch_TLQ, dCrunch_TLQ }, { THF, yCrunch_THF, dCrunch_THF }, { TILTL, yCrunch_TILTL, dCrunch_TILTL }, { TILTLF, yCrunch_TILTLF, dCrunch_TILTLF }, { TILTH, yCrunch_TILTH, dCrunch_TILTH }, { TILTHF, yCrunch_TILTHF, dCrunch_TILTHF }, { LP3F, yCrunch_LP3F, dCrunch_LP3F }, { G3, yCrunch_G3, dCrunch_G3 }, { B3, yCrunch_B3, nullptr }, { OUTDB, yCrunch_OUT, dCrunch_OUT } };
    static constexpr Knob kCrunch { 7, xCrunch, 35, cCrunch };
    static constexpr double xClip[] = { 0, 0.125, 0.25, 0.5, 0.75, 0.875, 1 };
    static constexpr double yClip_HP1F[] = { -0.2242, -0.1967, -0.1692, -0.08982, -0.03677, -0.02149, 0 };
    static constexpr double dClip_HP1F[] = { 0.003338, -0.007573, -0.01845, -0.01004, 0.00322, 0.000414, 0 };
    static constexpr double yClip_HP1Q[] = { 0.03853, 0.04731, 0.05242, 0.05556, 0.04115, 0.02321, 0 };
    static constexpr double dClip_HP1Q[] = { 0.003131, 0.008593, 0.0112, 0.008736, 0.00247, 0.0006895, 0 };
    static constexpr double yClip_HP2F[] = { -0.06306, -0.04842, -0.04886, -0.03954, -0.02628, -0.02064, 0 };
    static constexpr double dClip_HP2F[] = { 0.01244, 0.01515, 0.008371, 0.00368, 0.002664, -0.002777, 0 };
    static constexpr double yClip_HP2Q[] = { -0.1182, -0.1114, -0.09839, -0.08884, -0.06049, -0.033, 0 };
    static constexpr double dClip_HP2Q[] = { -0.0243, -0.02202, -0.009975, 0.004652, 0.009234, 0.005564, 0 };
    static constexpr double yClip_LP1F[] = { 0.1265, 0.131, 0.1286, 0.07338, 0.003344, -0.005608, 0 };
    static constexpr double dClip_LP1F[] = { 0.008156, 0.01356, 0.01646, -0.001654, -0.009933, -0.005216, 0 };
    static constexpr double yClip_LP1Q[] = { -0.004378, 0.0006298, 0.004082, 0.007752, 0.005663, 0.002233, 0 };
    static constexpr double dClip_LP1Q[] = { 0.002861, 0.004762, 0.004185, 0.007203, 0.008484, 0.0028, 0 };
    static constexpr double yClip_PKF[] = { -0.01692, -0.01591, -0.004802, 0.003876, 9.132e-05, 0.0005075, 0 };
    static constexpr double dClip_PKF[] = { -0.02116, -0.0265, -0.02516, -0.01283, 0.002238, 0.003012, 0 };
    static constexpr double yClip_PKQ[] = { -0.0004979, 0.003226, 0.007997, 0.008869, 0.002175, 0.0004949, 0 };
    static constexpr double yClip_PKG[] = { 0.06378, 0.1045, 0.1678, 0.08816, 0.03295, 0.01466, 0 };
    static constexpr double yClip_G1[] = { -2.182, -1.687, -1.272, -0.6631, -0.1164, -0.03097, 0 };
    static constexpr double dClip_G1[] = { 0.0533, 0.2053, 0.2789, 0.1635, 0.06747, 0.04121, 0 };
    static constexpr double yClip_B1[] = { 0.002831, 0.001901, 0.001411, -0.001524, -0.002918, -0.002755, 0 };
    static constexpr double dClip_B1[] = { -0.0001065, 0.0004586, 0.001736, 0.001315, -0.0003032, -0.0007816, 0 };
    static constexpr double yClip_N1[] = { 0.01459, 0.01916, 0.02406, 0.01757, 0.01488, 0.00231, 0 };
    static constexpr double yClip_HP3F[] = { -0.0371, -0.03506, -0.02097, -2.48e-05, -0.001697, -0.003141, 0 };
    static constexpr double dClip_HP3F[] = { -0.02624, -0.02272, -0.009457, 0.001439, 0.01585, 0.005712, 0 };
    static constexpr double yClip_HP3Q[] = { -0.245, -0.2223, -0.1903, -0.1503, -0.0946, -0.04926, 0 };
    static constexpr double dClip_HP3Q[] = { -0.001277, -0.01481, -0.01927, -0.01163, 0.001897, 0.00413, 0 };
    static constexpr double yClip_LP2F[] = { 0.05052, 0.03545, 0.02929, 0.01294, 0.0008783, 0.002285, 0 };
    static constexpr double dClip_LP2F[] = { -0.01958, -0.007877, 0.0124, 0.0128, 0.001126, -0.001122, 0 };
    static constexpr double yClip_LP2Q[] = { -0.01789, -0.0251, -0.02985, 0.002857, 0.04103, 0.03537, 0 };
    static constexpr double dClip_LP2Q[] = { -0.01179, 0.001768, 0.006727, 0.006167, 0.002771, 0.001602, 0 };
    static constexpr double yClip_PMF[] = { -0.06729, -0.05249, -0.04945, -0.03294, -0.01679, -0.004979, 0 };
    static constexpr double dClip_PMF[] = { -0.00849, -0.009049, -0.005399, 0.0005565, 0.01901, 0.01536, 0 };
    static constexpr double yClip_PMQ[] = { -0.04104, -0.03992, -0.04438, -0.05664, -0.02975, -0.01409, 0 };
    static constexpr double dClip_PMQ[] = { -0.00371, 0.004463, 0.009939, 0.009243, 0.001986, 0.0008112, 0 };
    static constexpr double yClip_PMG[] = { -0.3031, -0.2025, -0.1179, -0.1594, -0.06516, -0.02392, 0 };
    static constexpr double dClip_PMG[] = { -0.04911, -0.09091, -0.1081, -0.1079, -0.07186, -0.0375, 0 };
    static constexpr double yClip_G2[] = { -7.582, -6.35, -5.178, -3.022, -1.158, -0.5326, 0 };
    static constexpr double dClip_G2[] = { 0.04459, 0.2642, 0.4166, 0.4479, 0.2748, 0.1424, 0 };
    static constexpr double yClip_BIAS[] = { -0.0432, -0.03542, -0.03033, -0.01819, -0.00339, -0.002316, 0 };
    static constexpr double dClip_BIAS[] = { 0.001812, 0.006139, 0.008489, 0.007533, 0.003158, 0.0002742, 0 };
    static constexpr double yClip_N2[] = { -0.1499, -0.1451, -0.1541, -0.08134, 0.02216, 0.01839, 0 };
    static constexpr double dClip_N2[] = { 0.02966, 0.005101, -0.02891, -0.01919, -0.001092, 0.001332, 0 };
    static constexpr double yClip_TA[] = { -0.9878, -0.9759, -0.9752, -0.7831, -0.4874, -0.2683, 0 };
    static constexpr double dClip_TA[] = { 0.02392, -0.009891, -0.06133, -0.05495, -0.06039, -0.01653, 0 };
    static constexpr double yClip_TB[] = { -0.0971, -0.05672, -0.01745, -0.006544, -0.0801, -0.05118, 0 };
    static constexpr double dClip_TB[] = { 0.02115, 0.0001118, -0.02773, -0.08547, -0.112, -0.05933, 0 };
    static constexpr double yClip_TLF[] = { 0.05797, 0.08156, 0.08685, 0.03138, 0.0829, 0.04867, 0 };
    static constexpr double dClip_TLF[] = { 0.01565, -0.003151, -0.02779, -0.01139, -0.01224, -0.008499, 0 };
    static constexpr double yClip_TLQ[] = { 0.00885, 0.003316, 0.001546, -0.01341, -0.01219, -0.01144, 0 };
    static constexpr double dClip_TLQ[] = { -0.01442, -0.02021, -0.01208, 0.01731, 0.01594, 0.007453, 0 };
    static constexpr double yClip_THF[] = { 0.00894, 0.003889, -0.004413, -0.0179, 0.01189, 0.008888, 0 };
    static constexpr double dClip_THF[] = { -0.01024, -0.002952, 0.006419, 0.02795, 0.03654, 0.02007, 0 };
    static constexpr double yClip_TILTL[] = { 0.3034, 0.3581, 0.3626, 0.223, 0.02157, 0.004867, 0 };
    static constexpr double dClip_TILTL[] = { 0.05302, 0.07872, 0.06988, 7.095e-05, -0.05628, -0.0256, 0 };
    static constexpr double yClip_TILTLF[] = { -0.1718, -0.1926, -0.1872, -0.1378, -0.08108, -0.04493, 0 };
    static constexpr double dClip_TILTLF[] = { -0.04545, -0.0772, -0.08665, -0.04578, 0.002168, 0.003894, 0 };
    static constexpr double yClip_TILTH[] = { 3.533, 3.158, 2.829, 2.528, 1.265, 0.621, 0 };
    static constexpr double dClip_TILTH[] = { 0.09119, -0.04183, -0.2056, -0.3172, -0.2264, -0.09657, 0 };
    static constexpr double yClip_TILTHF[] = { 0.05179, 0.07025, 0.08059, 0.02222, -0.01177, -0.01188, 0 };
    static constexpr double dClip_TILTHF[] = { -0.023, -0.01199, -9.91e-06, 0.01104, 0.01443, 0.008908, 0 };
    static constexpr double yClip_LP3F[] = { 0.2997, 0.2783, 0.2573, 0.1658, 0.07258, 0.03362, 0 };
    static constexpr double dClip_LP3F[] = { 0.00653, 0.001534, -0.006615, -0.002366, 0.001683, 0.002296, 0 };
    static constexpr double yClip_G3[] = { -6.221, -5.732, -5.218, -3.967, -2.359, -1.263, 0 };
    static constexpr double dClip_G3[] = { 0.03681, -0.01899, -0.0941, -0.1586, -0.1888, -0.08396, 0 };
    static constexpr double yClip_B3[] = { -0.001046, -0.001937, -0.002521, -0.0056, -0.005146, -0.003004, 0 };
    static constexpr double dClip_B3[] = { -0.0005926, 0.0005833, 0.001501, 2.3e-05, -0.001518, -0.00109, 0 };
    static constexpr double yClip_OUT[] = { -0.6033, -0.5017, -0.3906, -0.3031, -0.1722, -0.1243, 0 };
    static constexpr double dClip_OUT[] = { 0.06368, 0.03681, 0.004845, -0.0615, -0.1909, -0.129, 0 };
    static constexpr Curve cClip[] = { { HP1F, yClip_HP1F, dClip_HP1F }, { HP1Q, yClip_HP1Q, dClip_HP1Q }, { HP2F, yClip_HP2F, dClip_HP2F }, { HP2Q, yClip_HP2Q, dClip_HP2Q }, { LP1F, yClip_LP1F, dClip_LP1F }, { LP1Q, yClip_LP1Q, dClip_LP1Q }, { PKF, yClip_PKF, dClip_PKF }, { PKQ, yClip_PKQ, nullptr }, { PKG, yClip_PKG, nullptr }, { G1, yClip_G1, dClip_G1 }, { B1, yClip_B1, dClip_B1 }, { N1, yClip_N1, nullptr }, { HP3F, yClip_HP3F, dClip_HP3F }, { HP3Q, yClip_HP3Q, dClip_HP3Q }, { LP2F, yClip_LP2F, dClip_LP2F }, { LP2Q, yClip_LP2Q, dClip_LP2Q }, { PMF, yClip_PMF, dClip_PMF }, { PMQ, yClip_PMQ, dClip_PMQ }, { PMG, yClip_PMG, dClip_PMG }, { G2, yClip_G2, dClip_G2 }, { BIAS, yClip_BIAS, dClip_BIAS }, { N2, yClip_N2, dClip_N2 }, { TA, yClip_TA, dClip_TA }, { TB, yClip_TB, dClip_TB }, { TLF, yClip_TLF, dClip_TLF }, { TLQ, yClip_TLQ, dClip_TLQ }, { THF, yClip_THF, dClip_THF }, { TILTL, yClip_TILTL, dClip_TILTL }, { TILTLF, yClip_TILTLF, dClip_TILTLF }, { TILTH, yClip_TILTH, dClip_TILTH }, { TILTHF, yClip_TILTHF, dClip_TILTHF }, { LP3F, yClip_LP3F, dClip_LP3F }, { G3, yClip_G3, dClip_G3 }, { B3, yClip_B3, dClip_B3 }, { OUTDB, yClip_OUT, dClip_OUT } };
    static constexpr Knob kClip { 7, xClip, 35, cClip };
    // position 2 de VOICE : ecart sur chaque valeur
    static constexpr double voice2[numIds] = { -0.0091236, 0.17454, 0.25682, -0.52194, -0.16738, 0.10478, -0.1897, -0.21143, 0.10203, 4.0982, -0.0020478, 0.40378, -0.10923, -0.076165, 0.2288, 0.15807, -0.317, -0.30481, -3.1036, 4.2692, 0.023361, -0.14247, -0.4367, -1.9455, 0.022786, 0.050919, 0.45487, 1.3665, -0.73767, -1.3691, 0.11379, 0.046776, 0.12984, -0.44852, -0.037769, -0.014899, 0.3366, 0.031175, -4.4964e-05, -0.074656, -0.00070874, -0.010739, -0.083543, 0.61632, 0.16424, 0.15684, -0.45971, 0.038658, -0.062393, -0.014536, -0.079607, -1.1832, -0.50644, -0.12348, 0.0011664, -0.0030696, -0.008862, 0.023697 };
    // LOUDNESS : niveau en dB par rapport a la position 5
    static constexpr double xLoud[] = { 0, 0.004, 0.03125, 0.0625, 0.09375, 0.125, 0.15625, 0.1875, 0.2, 0.21875, 0.25, 0.3125, 0.375, 0.4375, 0.46875, 0.488, 0.5, 0.5625, 0.625, 0.75, 0.875, 1 };
    static constexpr double yLoud[] = { -83.99, -44.74, -41.3, -37.36, -33.41, -29.47, -25.52, -21.58, -20, -19.25, -18, -15.5, -13, -10.5, -9.25, -8.48, 0, 1.5, 3, 6, 9, 12 };
    static constexpr int nLoud = 22;
} }
