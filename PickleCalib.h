#pragma once
//==============================================================================
// STRONG PICKLE - calage du moteur v2.1 sur la fuzz de reference (mesures Klone des 23 et 24 dec. 2026).
// Fichier genere par tools/klone_fit/gen3.py : valeurs du reglage de base et effet de chaque potard
// (interpolation monotone entre les points).
//==============================================================================
namespace pickle { namespace cal
{
    enum Id { HP1F, HP1Q, HP2F, HP2Q, HP3F, HP3Q, LP1F, LP1Q, LP2F, LP2Q, LP3F, G1, N1, G2, N2, BIAS, TA, TLF, TLQ, TB, THF, TILTL, TILTH, SLP, G3, N3, PPF, PZF, P1F, P1Q, P1G, P2F, P2Q, P2G, P3F, P3Q, P3G, HSF, HSG, POF, POQ, OUTDB, numIds };
    static constexpr double base[numIds] =
    {
        74.6506,       // HP1F
        1.88182,       // HP1Q
        233.319,       // HP2F
        1.21303,       // HP2Q
        146.75,        // HP3F
        1.25461,       // HP3Q
        5254.06,       // LP1F
        2.06241,       // LP1Q
        2442.44,       // LP2F
        1.35257,       // LP2Q
        11014.5,       // LP3F
        8.98613,       // G1
        32.8616,       // N1
        1.51203,       // G2
        2.82218,       // N2
        0.0162452,     // BIAS
        0.36888,       // TA
        1942.18,       // TLF
        0.337804,      // TLQ
        -5.1961,       // TB
        29764,         // THF
        0,             // TILTL
        0,             // TILTH
        22000,         // SLP
        33.4622,       // G3
        33.8068,       // N3
        220.287,       // PPF
        0.205746,      // PZF
        127.052,       // P1F
        0.624709,      // P1Q
        15.4952,       // P1G
        259.176,       // P2F
        1.13639,       // P2Q
        -2.97657,      // P2G
        926.708,       // P3F
        0.62707,       // P3Q
        5.59351,       // P3G
        13220.2,       // HSF
        -0.258349,     // HSG
        7040.43,       // POF
        1.7667,        // POQ
        -28.6486,      // OUT
    };
    // mult : la valeur est un logarithme de facteur ; sinon elle s'ajoute (dB)
    struct Curve { int id; bool mult; const double* y; };
    struct Knob  { int n; const double* x; int nc; const Curve* c; };
    static constexpr double xSustain[] = { 0, 0.125, 0.25, 0.375, 0.5, 0.625, 0.75, 0.875, 1 };
    static constexpr double ySustain_G1[] = { -37.232, -28.942, -18.733, -9.4479, 0, 4.1149, 7.7739, 11.353, 14.837 };
    static constexpr Curve cSustain[] = { { G1, false, ySustain_G1 } };
    static constexpr Knob kSustain { 9, xSustain, 1, cSustain };
    static constexpr double xFilter[] = { 0, 0.031, 0.0625, 0.125, 0.25, 0.375, 0.5, 0.531, 0.5625, 0.625, 0.75, 1 };
    static constexpr double yFilter_TA[] = { 7.4276, 7.6914, 8.4309, 8.5075, 6.8763, 5.4495, 1.6942, -1.216, -1.9545, -1.8119, -1.5383, 0 };
    static constexpr double yFilter_TB[] = { -49.024, -42.176, -34.829, -21.585, -6.2683, -4.0868, -1.8521, 0.38155, 0.97814, -0.68234, 0.27526, 0 };
    static constexpr double yFilter_TLF[] = { -3.3237, -2.8753, -2.4727, -2.0687, -1.5232, -0.32678, -0.13549, 0.028218, 0.24838, 0.17119, 0.1523, 0 };
    static constexpr double yFilter_TLQ[] = { 0.4958, 0.17388, -0.22764, -0.33607, -0.46451, -1.2746, -0.67176, -0.19918, -0.0602, -0.12383, 0.060952, 0 };
    static constexpr double yFilter_LP3F[] = { -2.4812, -1.0185, -1.4071, -2.7864, -2.5924, -2.0812, -2.0476, -1.8186, -1.515, -0.96482, -0.28658, 0 };
    static constexpr double yFilter_SLP[] = { -0.60154, -1.0001, -1.3881, -1.9948, -1.9473, -1.4253, -1.4821, -1.5152, -1.3777, -0.99885, -1.0397, 0 };
    static constexpr double yFilter_PPF[] = { -0.28293, -0.29185, -0.28863, -0.12388, -0.2519, -0.21125, -0.23165, -0.51024, -0.26261, -0.21525, -0.072094, 0 };
    static constexpr double yFilter_G3[] = { 1.3053, 0.47675, -0.097534, 2.4223, 3.6875, 3.0815, 2.3827, 1.7077, 1.5666, 2.0849, 1.5461, 0 };
    static constexpr double yFilter_TILTL[] = { -1.9702, -0.44258, 1.094, -1.3919, -4.0453, -3.267, -0.9371, 0.56337, 1.5736, 2.0511, 2.1344, 0 };
    static constexpr double yFilter_TILTH[] = { -4.5657, -11.008, -12.326, -2.3488, -1.4271, -5.7796, -3.774, -2.9775, -3.8153, -2.9283, -2.8151, 0 };
    static constexpr Curve cFilter[] = { { TA, false, yFilter_TA }, { TB, false, yFilter_TB }, { TLF, true, yFilter_TLF }, { TLQ, true, yFilter_TLQ }, { LP3F, true, yFilter_LP3F }, { SLP, true, yFilter_SLP }, { PPF, true, yFilter_PPF }, { G3, false, yFilter_G3 }, { TILTL, false, yFilter_TILTL }, { TILTH, false, yFilter_TILTH } };
    static constexpr Knob kFilter { 12, xFilter, 10, cFilter };
    static constexpr double xScoop[] = { 0, 0.125, 0.25, 0.375, 0.5, 0.625, 0.75, 0.875, 0.9375, 1 };
    static constexpr double yScoop_TILTL[] = { -1.4085, -3.1098, -1.3049, -0.78589, 0, -1.184, -0.26827, -1.6221, 4.8013, 2.6901 };
    static constexpr double yScoop_TILTH[] = { 1.4286, -0.73049, -0.54517, 0.34638, 0, 1.7796, -3.3852, -1.6027, 0.87073, 5.37 };
    static constexpr double yScoop_TA[] = { -1.8723, -0.30757, -0.99248, -0.11054, 0, -0.76051, -1.2301, -2.7502, -2.5097, 0.71379 };
    static constexpr double yScoop_TB[] = { -4.1954, 0.24542, -1.6833, -0.13589, 0, 1.5959, -3.3609, 6.0536, 5.6698, 11.144 };
    static constexpr double yScoop_SLP[] = { 0.053188, 0.049772, 0.046267, 0.035718, 0, -0.39637, -0.94839, -1.5804, -1.9424, -2.5078 };
    static constexpr double yScoop_PPF[] = { 0.40353, -0.085456, 0.16943, 0.068754, 0, -0.69241, -1.5082, -4.4069, -5.1952, -5.9882 };
    static constexpr double yScoop_G3[] = { 2.7398, 1.2115, 1.2241, 0.20115, 0, 0.67647, 1.4203, 2.5703, 1.2976, -1.2744 };
    static constexpr double yScoop_LP3F[] = { 1.2031, 1.3947, 1.4045, 0.1158, 0, -1.1568, -1.153, -2.4558, -2.4534, -2.3737 };
    static constexpr double yScoop_TLF[] = { -0.25654, -0.026484, -0.10781, -0.024816, 0, 0.017357, -0.053453, 0.7275, 0.18349, -0.11137 };
    static constexpr double yScoop_POF[] = { 0.059201, -0.015559, -0.0023008, -0.032548, 0, -0.17267, -0.26103, -0.46614, -0.32674, 0.47389 };
    static constexpr double yScoop_P1G[] = { -7.5469, -5.8643, -3.1102, -1.5669, 0, -1.7753, -4.7136, -1.9102, -7.1566, -3.1306 };
    static constexpr double yScoop_P2G[] = { -1.1636, 0.14484, 0.72982, 0.69136, 0, 0.64032, -2.4652, 2.1267, -0.82122, 0.48727 };
    static constexpr double yScoop_P1F[] = { 0.15942, 0.11909, 0.085316, 0.0071346, 0, -0.046237, 0.14513, -0.183, -0.18912, -0.33728 };
    static constexpr double yScoop_OUT[] = { 0.32166, -0.69817, 0.29723, 0.088047, 0, -0.18206, 1.0626, -0.72285, 2.4394, 1.0739 };
    static constexpr double yScoop_HP3F[] = { -0.0034477, -0.048512, -0.038181, 0.0087593, 0, -0.019307, -0.1114, 0.0041974, 0.14172, 0.19831 };
    static constexpr Curve cScoop[] = { { TILTL, false, yScoop_TILTL }, { TILTH, false, yScoop_TILTH }, { TA, false, yScoop_TA }, { TB, false, yScoop_TB }, { SLP, true, yScoop_SLP }, { PPF, true, yScoop_PPF }, { G3, false, yScoop_G3 }, { LP3F, true, yScoop_LP3F }, { TLF, true, yScoop_TLF }, { POF, true, yScoop_POF }, { P1G, false, yScoop_P1G }, { P2G, false, yScoop_P2G }, { P1F, true, yScoop_P1F }, { OUTDB, false, yScoop_OUT }, { HP3F, true, yScoop_HP3F } };
    static constexpr Knob kScoop { 10, xScoop, 15, cScoop };
    static constexpr double xCrunch[] = { 0, 0.25, 0.5, 0.75, 1 };
    static constexpr double yCrunch_G1[] = { -4.2148, -1.7425, -0.58814, -0.56893, 0 };
    static constexpr double yCrunch_G2[] = { -4.2148, -1.7425, -0.58811, -0.56897, 0 };
    static constexpr double yCrunch_G3[] = { -0.19495, -2.9228, -2.9186, -1.1388, 0 };
    static constexpr double yCrunch_LP1F[] = { 0.03754, 0.025745, 0.019893, 0.013182, 0 };
    static constexpr double yCrunch_LP2F[] = { -0.39626, -0.30465, -0.14543, -0.11103, 0 };
    static constexpr double yCrunch_LP3F[] = { 1.344, 0.59001, 0.49956, 0.92094, 0 };
    static constexpr double yCrunch_TILTL[] = { -1.4054, -1.1448, -0.88467, -0.29106, 0 };
    static constexpr double yCrunch_TILTH[] = { 11.998, 9.1303, 4.8007, 2.4181, 0 };
    static constexpr double yCrunch_N2[] = { -1.6509, -0.70665, -0.42357, -0.33449, 0 };
    static constexpr double yCrunch_HP3F[] = { -0.26506, -0.21416, -0.14465, -0.066072, 0 };
    static constexpr Curve cCrunch[] = { { G1, false, yCrunch_G1 }, { G2, false, yCrunch_G2 }, { G3, false, yCrunch_G3 }, { LP1F, true, yCrunch_LP1F }, { LP2F, true, yCrunch_LP2F }, { LP3F, true, yCrunch_LP3F }, { TILTL, false, yCrunch_TILTL }, { TILTH, false, yCrunch_TILTH }, { N2, true, yCrunch_N2 }, { HP3F, true, yCrunch_HP3F } };
    static constexpr Knob kCrunch { 5, xCrunch, 10, cCrunch };
    static constexpr double xVoice[] = { 0, 1 };
    static constexpr double yVoice_G1[] = { 0, -4.9455 };
    static constexpr double yVoice_G2[] = { 0, -1.5005 };
    static constexpr double yVoice_G3[] = { 0, 13.298 };
    static constexpr double yVoice_HP1F[] = { 0, -0.7025 };
    static constexpr double yVoice_HP2F[] = { 0, -0.24087 };
    static constexpr double yVoice_HP3F[] = { 0, -0.27926 };
    static constexpr double yVoice_LP1F[] = { 0, -0.19404 };
    static constexpr double yVoice_LP2F[] = { 0, -0.32984 };
    static constexpr double yVoice_N1[] = { 0, 0.074619 };
    static constexpr double yVoice_N2[] = { 0, -1.3612 };
    static constexpr double yVoice_THF[] = { 0, 1.2852 };
    static constexpr double yVoice_TLF[] = { 0, 0.15632 };
    static constexpr double yVoice_TA[] = { 0, -4.8022 };
    static constexpr double yVoice_TILTL[] = { 0, -6.1657 };
    static constexpr double yVoice_TILTH[] = { 0, 16.097 };
    static constexpr double yVoice_PPF[] = { 0, -0.24546 };
    static constexpr double yVoice_LP3F[] = { 0, 0.75039 };
    static constexpr double yVoice_P1G[] = { 0, -1.7618 };
    static constexpr double yVoice_P3G[] = { 0, 0.48987 };
    static constexpr double yVoice_POF[] = { 0, 0.23815 };
    static constexpr double yVoice_TB[] = { 0, -15.696 };
    static constexpr Curve cVoice[] = { { G1, false, yVoice_G1 }, { G2, false, yVoice_G2 }, { G3, false, yVoice_G3 }, { HP1F, true, yVoice_HP1F }, { HP2F, true, yVoice_HP2F }, { HP3F, true, yVoice_HP3F }, { LP1F, true, yVoice_LP1F }, { LP2F, true, yVoice_LP2F }, { N1, true, yVoice_N1 }, { N2, true, yVoice_N2 }, { THF, true, yVoice_THF }, { TLF, true, yVoice_TLF }, { TA, false, yVoice_TA }, { TILTL, false, yVoice_TILTL }, { TILTH, false, yVoice_TILTH }, { PPF, true, yVoice_PPF }, { LP3F, true, yVoice_LP3F }, { P1G, false, yVoice_P1G }, { P3G, false, yVoice_P3G }, { POF, true, yVoice_POF }, { TB, false, yVoice_TB } };
    static constexpr Knob kVoice { 2, xVoice, 21, cVoice };
    static constexpr double xClip[] = { 0, 0.25, 0.5, 0.75, 1 };
    static constexpr double yClip_G1[] = { -6.8751, -4.9857, -3.4882, -1.3468, 0 };
    static constexpr double yClip_G2[] = { -6.8749, -4.9858, -3.4881, -1.3467, 0 };
    static constexpr double yClip_G3[] = { -5.604, -4.4879, -2.6414, -2.1301, 0 };
    static constexpr double yClip_LP1F[] = { 0.064387, 0.05083, 0.012029, 0.028449, 0 };
    static constexpr double yClip_LP2F[] = { 0.0039967, 0.0019031, 0.051037, 0.0046185, 0 };
    static constexpr double yClip_LP3F[] = { 0.61024, 0.58824, 0.2369, 0.72312, 0 };
    static constexpr double yClip_TILTL[] = { -0.43247, -0.4218, -0.24909, 0.31802, 0 };
    static constexpr double yClip_TILTH[] = { 5.5828, 4.4711, 3.2511, 0.89838, 0 };
    static constexpr double yClip_N2[] = { 0.070108, 0.67933, -0.056381, -0.38173, 0 };
    static constexpr double yClip_HP3F[] = { -0.019981, -0.025765, -0.0071875, -0.01934, 0 };
    static constexpr Curve cClip[] = { { G1, false, yClip_G1 }, { G2, false, yClip_G2 }, { G3, false, yClip_G3 }, { LP1F, true, yClip_LP1F }, { LP2F, true, yClip_LP2F }, { LP3F, true, yClip_LP3F }, { TILTL, false, yClip_TILTL }, { TILTH, false, yClip_TILTH }, { N2, true, yClip_N2 }, { HP3F, true, yClip_HP3F } };
    static constexpr Knob kClip { 5, xClip, 10, cClip };
    // LOUDNESS : niveau en dB par rapport a la position 5
    static constexpr double xLoud[] = { 0, 0.004, 0.03125, 0.0625, 0.09375, 0.125, 0.15625, 0.1875, 0.2, 0.21875, 0.25, 0.3125, 0.375, 0.4375, 0.46875, 0.5, 0.5625, 0.625, 0.75, 0.875, 1 };
    static constexpr double yLoud[] = { -83.99, -44.74, -41.3, -37.36, -33.41, -29.47, -25.52, -21.58, -20, -19.25, -18, -15.5, -13, -10.5, -9.25, 0, 1.5, 3, 6, 9, 12 };
    static constexpr int nLoud = 21;
} }
