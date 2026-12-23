#pragma once
//==============================================================================
// STRONG PICKLE - calage du moteur v2.0 sur la fuzz de reference (mesures Klone du 23 dec. 2026).
// Fichier genere par tools/klone_fit/gen.py : valeurs du reglage de base et effet de chaque potard
// aux positions mesurees (entre deux positions : interpolation monotone).
//==============================================================================
namespace pickle { namespace cal
{
    enum Id { HP1F, HP1Q, HP2F, HP2Q, HP3F, HP3Q, LP1F, LP1Q, LP2F, LP2Q, LP3F, G1, N1, G2, N2, BIAS, TA, TLF, TB, THF, TILTL, TILTH, SLP, G3, N3, PPF, P1F, P1Q, P1G, P2F, P2Q, P2G, P3F, P3Q, P3G, HSF, HSG, OUTDB, numIds };
    static constexpr double base[numIds] =
    {
        76.0702,       // HP1F
        1.0896,        // HP1Q
        206.109,       // HP2F
        1.07636,       // HP2Q
        149.89,        // HP3F
        0.958529,      // HP3Q
        4021.29,       // LP1F
        0.897693,      // LP1Q
        1749.74,       // LP2F
        1.21604,       // LP2Q
        7227.29,       // LP3F
        9.48814,       // G1
        2.40127,       // N1
        -0.2363,       // G2
        2.5962,        // N2
        -0.110308,     // BIAS
        2.40091,       // TA
        642.916,       // TLF
        0,             // TB
        85.8496,       // THF
        0,             // TILTL
        0,             // TILTH
        22000,         // SLP
        29.8076,       // G3
        9.45751,       // N3
        113,           // PPF
        134.673,       // P1F
        1.43997,       // P1Q
        7.40864,       // P1G
        435.679,       // P2F
        1.94093,       // P2Q
        -0.367967,     // P2G
        837.49,        // P3F
        0.676382,      // P3Q
        4.43762,       // P3G
        15467.4,       // HSF
        -0.513759,     // HSG
        -26.6537,      // OUT
    };
    // mult : la valeur est un logarithme de facteur ; sinon elle s'ajoute (dB)
    struct Curve { int id; bool mult; const double* y; };
    struct Knob  { int n; const double* x; int nc; const Curve* c; };
    static constexpr double xFilter[] = { 0, 0.025, 0.05, 0.3, 0.35, 0.5, 0.6, 0.675, 0.725, 0.75, 1 };
    static constexpr double yFilter_TA[] = { 1.4729, 1.4729, 1.4584, -0.41806, -0.38358, 1.1632, -0.35176, 0.3226, 0.3531, 0.33283, 0 };
    static constexpr double yFilter_TB[] = { -12.093, -12.093, -10.826, -0.17621, -0.4329, -3.9445, 2.7481, 1.0376, 0.83494, 0.95405, 0 };
    static constexpr double yFilter_TLF[] = { -0.36851, -0.36851, -0.21218, 0.88534, 0.91476, 0.8409, 0.08712, 0.1501, 0.1653, 0.17575, 0 };
    static constexpr double yFilter_LP3F[] = { -3.812, -3.812, -3.5954, -3.2184, -2.961, -1.9386, -1.6576, -1.0267, -0.80706, -0.81447, 0 };
    static constexpr double yFilter_SLP[] = { -2.3671, -2.3671, -2.1444, -1.6703, -1.655, -1.6587, -0.95407, -0.83036, -0.85025, -0.79796, 0 };
    static constexpr double yFilter_G3[] = { 0.18341, 0.18341, 0.3544, 0.01376, -0.034184, -0.0090499, 0.178, 0.27657, 0.23722, 0.22946, 0 };
    static constexpr double yFilter_PPF[] = { -1.4972, -1.4972, -1.3745, -1.1681, -1.0692, -0.68558, -0.31134, -0.20575, -0.14662, -0.10869, 0 };
    static constexpr Curve cFilter[] = { { TA, false, yFilter_TA }, { TB, false, yFilter_TB }, { TLF, true, yFilter_TLF }, { LP3F, true, yFilter_LP3F }, { SLP, true, yFilter_SLP }, { G3, false, yFilter_G3 }, { PPF, true, yFilter_PPF } };
    static constexpr Knob kFilter { 11, xFilter, 7, cFilter };
    static constexpr double xScoop[] = { 0, 0.325, 0.4125, 0.5, 0.6, 0.8875, 0.9, 1 };
    static constexpr double yScoop_TILTL[] = { -7.7408, -3.7878, -2.0249, 0, -1.4987, 2.5332, 3.0056, 6.0448 };
    static constexpr double yScoop_TILTH[] = { 1.081, 2.0067, 1.4159, 0, -0.37358, 0.43304, 0.48117, -3.3495 };
    static constexpr double yScoop_SLP[] = { 0.036521, -0.013462, -0.006186, 0, -0.94854, -1.9174, -1.9726, -2.6952 };
    static constexpr double yScoop_PPF[] = { 1.3917, 0.49788, 0.28034, 0, -0.34219, -1.5815, -1.7182, -1.9671 };
    static constexpr double yScoop_TA[] = { 8.6075, 5.2696, 3.1326, 0, 1.7503, -2.9676, -3.9129, -13.099 };
    static constexpr double yScoop_G3[] = { 0.21365, -1.1234, -0.9171, 0, -0.17328, 1.7366, 1.943, 3.972 };
    static constexpr double yScoop_LP3F[] = { 0.55295, 0.13394, 0.10367, 0, 0.10402, -0.28873, -0.38679, -0.69539 };
    static constexpr Curve cScoop[] = { { TILTL, false, yScoop_TILTL }, { TILTH, false, yScoop_TILTH }, { SLP, true, yScoop_SLP }, { PPF, true, yScoop_PPF }, { TA, false, yScoop_TA }, { G3, false, yScoop_G3 }, { LP3F, true, yScoop_LP3F } };
    static constexpr Knob kScoop { 8, xScoop, 7, cScoop };
    static constexpr double xCrunch[] = { 0, 0.3, 0.35, 0.425, 0.45, 0.6, 0.75, 0.8, 1 };
    static constexpr double yCrunch_G2[] = { -1.0176, -0.55076, -0.47627, -0.35882, -0.31735, -0.099832, 0.081782, 0.1198, 0 };
    static constexpr double yCrunch_G3[] = { -1.2606, -0.75865, -0.67715, -0.55673, -0.50768, -0.2808, -0.090064, -0.046882, 0 };
    static constexpr double yCrunch_HP3F[] = { 0.031531, 0.045698, 0.047299, 0.050672, 0.052782, 0.0616, 0.067635, 0.06661, 0 };
    static constexpr double yCrunch_N2[] = { -0.10924, -0.12091, -0.12109, -0.12669, -0.12674, -0.12474, -0.11928, -0.11551, 0 };
    static constexpr double yCrunch_LP3F[] = { 0.2626, 0.1335, 0.11216, 0.082361, 0.068945, 0.022349, -0.0020134, -0.0019707, 0 };
    static constexpr double yCrunch_N3[] = { -0.69613, -0.24466, -0.15246, -0.051644, -0.018919, 0.0842, 0.10001, 0.085773, 0 };
    static constexpr Curve cCrunch[] = { { G2, false, yCrunch_G2 }, { G3, false, yCrunch_G3 }, { HP3F, true, yCrunch_HP3F }, { N2, true, yCrunch_N2 }, { LP3F, true, yCrunch_LP3F }, { N3, true, yCrunch_N3 } };
    static constexpr Knob kCrunch { 9, xCrunch, 6, cCrunch };
    static constexpr double xClip[] = { 0, 0.1, 0.35, 0.375, 0.4125, 0.425, 0.6, 0.65, 0.9, 0.95, 1 };
    static constexpr double yClip_G1[] = { -7.4581, -6.2531, -3.0812, -2.9393, -2.73, -2.6854, -1.7561, -1.6534, -0.048107, 0.09484, 0 };
    static constexpr double yClip_G2[] = { -4.1486, -3.4116, -1.5175, -1.3847, -1.1558, -1.0785, -0.4854, -0.35878, -0.018817, 0.12816, 0 };
    static constexpr double yClip_G3[] = { -4.0809, -3.7263, -2.9214, -2.7512, -2.4678, -2.3824, -1.4565, -1.3034, -0.23198, -0.12142, 0 };
    static constexpr double yClip_HP3F[] = { 0.091982, 0.092115, 0.094756, 0.092481, 0.090276, 0.090352, 0.065278, 0.047026, 0.035082, 0.035007, 0 };
    static constexpr double yClip_HP2F[] = { 0.091982, 0.092115, 0.094756, 0.092481, 0.090276, 0.090352, 0.065278, 0.047026, 0.035082, 0.035007, 0 };
    static constexpr double yClip_N1[] = { 0.28082, 0.2164, 0.037626, 0.039251, 0.042096, 0.042773, 0.033909, 0.038478, 0.0013307, 0.0019774, 0 };
    static constexpr double yClip_N2[] = { -0.082101, -0.080924, -0.083858, -0.077686, -0.070752, -0.067373, -0.0682, -0.067245, -0.078664, -0.08925, 0 };
    static constexpr double yClip_N3[] = { -1.5568, -1.4873, -1.3348, -1.2961, -1.2407, -1.195, -0.75216, -0.5408, 0.084276, 0.054783, 0 };
    static constexpr Curve cClip[] = { { G1, false, yClip_G1 }, { G2, false, yClip_G2 }, { G3, false, yClip_G3 }, { HP3F, true, yClip_HP3F }, { HP2F, true, yClip_HP2F }, { N1, true, yClip_N1 }, { N2, true, yClip_N2 }, { N3, true, yClip_N3 } };
    static constexpr Knob kClip { 11, xClip, 8, cClip };
    static constexpr double xVoice[] = { 0, 1 };
    static constexpr double yVoice_G1[] = { 0, -2.2495 };
    static constexpr double yVoice_G2[] = { 0, -1.088 };
    static constexpr double yVoice_G3[] = { 0, 10.115 };
    static constexpr double yVoice_HP1F[] = { 0, -0.74246 };
    static constexpr double yVoice_HP2F[] = { 0, -0.23935 };
    static constexpr double yVoice_HP3F[] = { 0, -0.34141 };
    static constexpr double yVoice_LP1F[] = { 0, 0.053578 };
    static constexpr double yVoice_LP2F[] = { 0, 0.13489 };
    static constexpr double yVoice_N1[] = { 0, 0.074619 };
    static constexpr double yVoice_N2[] = { 0, -0.61119 };
    static constexpr double yVoice_THF[] = { 0, 1.0974 };
    static constexpr double yVoice_TLF[] = { 0, -0.11037 };
    static constexpr double yVoice_TA[] = { 0, -7.8046 };
    static constexpr double yVoice_TILTL[] = { 0, -4.0625 };
    static constexpr double yVoice_TILTH[] = { 0, 3.362 };
    static constexpr double yVoice_PPF[] = { 0, 0.061613 };
    static constexpr double yVoice_LP3F[] = { 0, -0.13936 };
    static constexpr Curve cVoice[] = { { G1, false, yVoice_G1 }, { G2, false, yVoice_G2 }, { G3, false, yVoice_G3 }, { HP1F, true, yVoice_HP1F }, { HP2F, true, yVoice_HP2F }, { HP3F, true, yVoice_HP3F }, { LP1F, true, yVoice_LP1F }, { LP2F, true, yVoice_LP2F }, { N1, true, yVoice_N1 }, { N2, true, yVoice_N2 }, { THF, true, yVoice_THF }, { TLF, true, yVoice_TLF }, { TA, false, yVoice_TA }, { TILTL, false, yVoice_TILTL }, { TILTH, false, yVoice_TILTH }, { PPF, true, yVoice_PPF }, { LP3F, true, yVoice_LP3F } };
    static constexpr Knob kVoice { 2, xVoice, 17, cVoice };
    static constexpr double xSustain[] = { 0, 0.2, 0.3, 0.4, 0.4125, 0.5, 0.65, 0.675, 0.75, 1 };
    static constexpr double ySustain_G1[] = { -37.5, -22.36, -14.27, -7.04, -6.01, 0, 4.04, 4.78, 7, 13.5 };
    static constexpr Curve cSustain[] = { { G1, false, ySustain_G1 } };
    static constexpr Knob kSustain { 10, xSustain, 1, cSustain };
    // LOUDNESS : niveau en dB par rapport a la position 5
    static constexpr double xLoud[] = { 0, 0.02, 0.075, 0.4, 0.5, 0.5125, 0.675, 0.7, 0.75, 0.9, 1 };
    static constexpr double yLoud[] = { -86.8, -39.8, -35.78, -11.99, 0, 0.31, 4.2, 4.8, 6, 9.6, 12 };
    static constexpr int nLoud = 11;
} }
