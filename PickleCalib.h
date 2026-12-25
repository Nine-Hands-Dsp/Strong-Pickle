#pragma once
//==============================================================================
// STRONG PICKLE - valeurs du moteur : reglage de base et effet de chaque potard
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
    static constexpr double ySustain_G1[] = { -37.373, -28.269, -18.869, -9.4694, 0, 4.0017, 7.496, 11.31, 14.874 };
    static constexpr Curve cSustain[] = { { G1, false, ySustain_G1 } };
    static constexpr Knob kSustain { 9, xSustain, 1, cSustain };
    static constexpr double xFilter[] = { 0, 0.031, 0.0625, 0.125, 0.25, 0.375, 0.5, 0.531, 0.5625, 0.625, 0.75, 1 };
    static constexpr double yFilter_TA[] = { 6.202, 7.4237, 8.5168, 8.1732, 7.1205, 5.2778, 0.90467, -0.72071, -1.902, -1.8799, -1.5474, 0 };
    static constexpr double yFilter_TB[] = { -47.617, -41.646, -35.764, -25.137, -8.8586, -3.5104, -0.9128, -1.2697, 1.2461, -1.0273, 0.20697, 0 };
    static constexpr double yFilter_TLF[] = { -3.1883, -2.7943, -2.5084, -2.096, -1.4721, -0.3356, -0.11381, 0.13881, 0.3188, 0.15356, 0.16241, 0 };
    static constexpr double yFilter_TLQ[] = { 0.77318, 0.24594, -0.17552, -0.25662, -0.58713, -1.2235, -0.63404, -0.42437, -0.15776, -0.012002, 0.071846, 0 };
    static constexpr double yFilter_LP3F[] = { -2.5179, -1.5527, -1.2579, -2.3594, -2.6507, -1.9892, -1.9314, -1.5294, -1.4346, -1.1485, -0.67964, 0 };
    static constexpr double yFilter_SLP[] = { -1.6483, -1.8325, -1.8453, -1.8825, -1.9018, -1.4144, -1.4981, -1.3733, -1.3262, -0.87502, -0.90785, 0 };
    static constexpr double yFilter_PPF[] = { -0.36157, -0.36772, -0.24359, -0.15132, -0.31575, -0.1538, -0.20873, -0.20046, -0.26561, -0.16479, -0.091996, 0 };
    static constexpr double yFilter_G3[] = { 0.16321, 0.026762, 0.15734, 1.6514, 4.1901, 3.229, 1.9629, 0.71503, 1.8809, 2.0385, 1.4566, 0 };
    static constexpr double yFilter_TILTL[] = { -3.9963, -1.2178, 0.85302, -0.88078, -4.7919, -2.7425, 0.6844, 4.2258, 1.8905, 2.2875, 1.843, 0 };
    static constexpr double yFilter_TILTH[] = { -4.61, -11.531, -12.875, -5.707, -3.1634, -6.784, -5.387, -4.2286, -4.433, -2.8785, -1.8763, 0 };
    static constexpr Curve cFilter[] = { { TA, false, yFilter_TA }, { TB, false, yFilter_TB }, { TLF, true, yFilter_TLF }, { TLQ, true, yFilter_TLQ }, { LP3F, true, yFilter_LP3F }, { SLP, true, yFilter_SLP }, { PPF, true, yFilter_PPF }, { G3, false, yFilter_G3 }, { TILTL, false, yFilter_TILTL }, { TILTH, false, yFilter_TILTH } };
    static constexpr Knob kFilter { 12, xFilter, 10, cFilter };
    static constexpr double xScoop[] = { 0, 0.125, 0.25, 0.375, 0.5, 0.625, 0.75, 0.875, 0.9375, 1 };
    static constexpr double yScoop_TILTL[] = { -1.1725, -1.2286, -1.4038, -0.79637, 0, -2.767, -0.016937, -0.53783, 5.4953, 3.247 };
    static constexpr double yScoop_TILTH[] = { 0.98008, -0.26997, -1.7409, 1.1042, 0, 1.9369, -5.1633, -2.1074, 0.38917, 4.4172 };
    static constexpr double yScoop_TA[] = { -2.0106, -0.41177, -0.85041, -0.19644, 0, -0.78727, -1.3101, -2.7987, -1.8748, 0.33453 };
    static constexpr double yScoop_TB[] = { -3.3282, -1.3227, -0.52405, 0.056804, 0, 0.65825, -0.41565, 3.6325, 4.9507, 9.1028 };
    static constexpr double yScoop_SLP[] = { 0.063938, 0.051049, 0.036635, 0.019423, 0, -0.51666, -1.0322, -1.6419, -1.9591, -2.5001 };
    static constexpr double yScoop_PPF[] = { 0.2885, -0.037578, -0.058123, -0.077029, 0, -1.2207, -2.6332, -4.5609, -5.3045, -6.0374 };
    static constexpr double yScoop_G3[] = { 2.7785, 0.72853, 1.355, 0.075273, 0, 0.62222, 1.3862, 2.2836, 1.6792, -1.3716 };
    static constexpr double yScoop_LP3F[] = { 1.6224, 0.98793, 0.33716, -0.13623, 0, -1.1903, -0.587, -2.3997, -2.4919, -2.421 };
    static constexpr double yScoop_TLF[] = { -0.17408, -0.11785, 0.011644, -0.026247, 0, 0.080003, 0.010465, 0.64567, 0.098582, -0.11161 };
    static constexpr double yScoop_POF[] = { 0.053924, -0.050002, 0.028475, -0.044791, 0, 0.012981, -0.28699, -0.47675, -0.19561, 0.34154 };
    static constexpr double yScoop_P1G[] = { -8.4859, -6.2795, -4.4612, -2.2966, 0, -0.3313, -3.78, -2.7125, -8.2803, -3.5523 };
    static constexpr double yScoop_P2G[] = { -1.0665, -1.8471, -0.27725, -0.13678, 0, 0.18805, -3.6049, 1.5477, -2.0671, 0.82663 };
    static constexpr double yScoop_P1F[] = { 0.14491, 0.27541, 0.11122, 0.10877, 0, 0.033854, 0.15559, -0.14973, -0.2803, -0.32725 };
    static constexpr double yScoop_OUT[] = { 0.22978, 0.17734, 0.12475, -0.12569, 0, -1.114, 0.91434, -0.32285, 3.2223, 0.90492 };
    static constexpr double yScoop_HP3F[] = { 0.027186, -0.021444, -0.00521, -0.029811, 0, -0.006723, -0.056898, 0.027585, 0.13029, 0.20441 };
    static constexpr Curve cScoop[] = { { TILTL, false, yScoop_TILTL }, { TILTH, false, yScoop_TILTH }, { TA, false, yScoop_TA }, { TB, false, yScoop_TB }, { SLP, true, yScoop_SLP }, { PPF, true, yScoop_PPF }, { G3, false, yScoop_G3 }, { LP3F, true, yScoop_LP3F }, { TLF, true, yScoop_TLF }, { POF, true, yScoop_POF }, { P1G, false, yScoop_P1G }, { P2G, false, yScoop_P2G }, { P1F, true, yScoop_P1F }, { OUTDB, false, yScoop_OUT }, { HP3F, true, yScoop_HP3F } };
    static constexpr Knob kScoop { 10, xScoop, 15, cScoop };
    static constexpr double xCrunch[] = { 0, 0.25, 0.5, 0.75, 1 };
    static constexpr double yCrunch_G1[] = { -4.337, -1.8368, -0.73425, -0.47836, 0 };
    static constexpr double yCrunch_G2[] = { -4.3369, -1.8339, -0.73461, -0.47839, 0 };
    static constexpr double yCrunch_G3[] = { -0.1504, -3.0049, -2.9136, -1.054, 0 };
    static constexpr double yCrunch_LP1F[] = { 0.030938, 0.032562, 0.022997, -0.0042488, 0 };
    static constexpr double yCrunch_LP2F[] = { -0.39523, -0.28714, -0.16339, -0.06883, 0 };
    static constexpr double yCrunch_LP3F[] = { 2.469, 0.82751, 0.5638, 0.39382, 0 };
    static constexpr double yCrunch_TILTL[] = { -1.8763, -1.0222, -1.1788, -1.1665, 0 };
    static constexpr double yCrunch_TILTH[] = { 11.882, 8.6018, 5.2202, 2.1836, 0 };
    static constexpr double yCrunch_N2[] = { -1.3787, 0.35522, -0.53239, -0.25631, 0 };
    static constexpr double yCrunch_HP3F[] = { -0.29391, -0.21804, -0.16758, -0.090892, 0 };
    static constexpr Curve cCrunch[] = { { G1, false, yCrunch_G1 }, { G2, false, yCrunch_G2 }, { G3, false, yCrunch_G3 }, { LP1F, true, yCrunch_LP1F }, { LP2F, true, yCrunch_LP2F }, { LP3F, true, yCrunch_LP3F }, { TILTL, false, yCrunch_TILTL }, { TILTH, false, yCrunch_TILTH }, { N2, true, yCrunch_N2 }, { HP3F, true, yCrunch_HP3F } };
    static constexpr Knob kCrunch { 5, xCrunch, 10, cCrunch };
    static constexpr double xVoice[] = { 0, 1 };
    static constexpr double yVoice_G1[] = { 0, -4.9696 };
    static constexpr double yVoice_G2[] = { 0, -1.525 };
    static constexpr double yVoice_G3[] = { 0, 13.608 };
    static constexpr double yVoice_HP1F[] = { 0, -0.33423 };
    static constexpr double yVoice_HP2F[] = { 0, -0.2488 };
    static constexpr double yVoice_HP3F[] = { 0, -0.32769 };
    static constexpr double yVoice_LP1F[] = { 0, -0.20487 };
    static constexpr double yVoice_LP2F[] = { 0, -0.34475 };
    static constexpr double yVoice_N1[] = { 0, 0.074619 };
    static constexpr double yVoice_N2[] = { 0, -1.3612 };
    static constexpr double yVoice_THF[] = { 0, 1.2852 };
    static constexpr double yVoice_TLF[] = { 0, 0.20343 };
    static constexpr double yVoice_TA[] = { 0, -4.4795 };
    static constexpr double yVoice_TILTL[] = { 0, -6.1976 };
    static constexpr double yVoice_TILTH[] = { 0, 16.412 };
    static constexpr double yVoice_PPF[] = { 0, -0.29623 };
    static constexpr double yVoice_LP3F[] = { 0, 0.75039 };
    static constexpr double yVoice_P1G[] = { 0, -0.9992 };
    static constexpr double yVoice_P3G[] = { 0, 0.46533 };
    static constexpr double yVoice_POF[] = { 0, 0.2904 };
    static constexpr double yVoice_TB[] = { 0, -26.034 };
    static constexpr double yVoice_PZF[] = { 0, -0.42812 };
    static constexpr double yVoice_P2G[] = { 0, 0.19341 };
    static constexpr double yVoice_LP2Q[] = { 0, -0.11233 };
    static constexpr double yVoice_HSG[] = { 0, -3.5877 };
    static constexpr double yVoice_HSF[] = { 0, -0.031212 };
    static constexpr double yVoice_OUT[] = { 0, -0.26851 };
    static constexpr double yVoice_BIAS[] = { 0, 0.056177 };
    static constexpr double yVoice_HP1Q[] = { 0, -0.15321 };
    static constexpr double yVoice_HP2Q[] = { 0, -0.029532 };
    static constexpr double yVoice_HP3Q[] = { 0, -0.10633 };
    static constexpr double yVoice_POQ[] = { 0, 0.17746 };
    static constexpr double yVoice_TLQ[] = { 0, -0.084305 };
    static constexpr double yVoice_P1F[] = { 0, -0.015188 };
    static constexpr double yVoice_P3F[] = { 0, -0.026141 };
    static constexpr Curve cVoice[] = { { G1, false, yVoice_G1 }, { G2, false, yVoice_G2 }, { G3, false, yVoice_G3 }, { HP1F, true, yVoice_HP1F }, { HP2F, true, yVoice_HP2F }, { HP3F, true, yVoice_HP3F }, { LP1F, true, yVoice_LP1F }, { LP2F, true, yVoice_LP2F }, { N1, true, yVoice_N1 }, { N2, true, yVoice_N2 }, { THF, true, yVoice_THF }, { TLF, true, yVoice_TLF }, { TA, false, yVoice_TA }, { TILTL, false, yVoice_TILTL }, { TILTH, false, yVoice_TILTH }, { PPF, true, yVoice_PPF }, { LP3F, true, yVoice_LP3F }, { P1G, false, yVoice_P1G }, { P3G, false, yVoice_P3G }, { POF, true, yVoice_POF }, { TB, false, yVoice_TB }, { PZF, true, yVoice_PZF }, { P2G, false, yVoice_P2G }, { LP2Q, true, yVoice_LP2Q }, { HSG, false, yVoice_HSG }, { HSF, true, yVoice_HSF }, { OUTDB, false, yVoice_OUT }, { BIAS, false, yVoice_BIAS }, { HP1Q, true, yVoice_HP1Q }, { HP2Q, true, yVoice_HP2Q }, { HP3Q, true, yVoice_HP3Q }, { POQ, true, yVoice_POQ }, { TLQ, true, yVoice_TLQ }, { P1F, true, yVoice_P1F }, { P3F, true, yVoice_P3F } };
    static constexpr Knob kVoice { 2, xVoice, 35, cVoice };
    static constexpr double xClip[] = { 0, 0.25, 0.5, 0.75, 1 };
    static constexpr double yClip_G1[] = { -6.9002, -4.9305, -3.291, -1.3332, 0 };
    static constexpr double yClip_G2[] = { -6.9001, -4.9308, -3.2909, -1.3299, 0 };
    static constexpr double yClip_G3[] = { -5.621, -4.3989, -2.6006, -2.2513, 0 };
    static constexpr double yClip_LP1F[] = { 0.04414, 0.053341, 0.051275, -0.0020064, 0 };
    static constexpr double yClip_LP2F[] = { -0.02996, 0.050284, 0.061852, 0.041227, 0 };
    static constexpr double yClip_LP3F[] = { 0.9709, 0.26788, -0.029484, 0.79809, 0 };
    static constexpr double yClip_TILTL[] = { -0.81783, -0.95528, -0.51171, -0.42023, 0 };
    static constexpr double yClip_TILTH[] = { 5.9059, 3.8194, 2.8326, 0.33979, 0 };
    static constexpr double yClip_N2[] = { 0.51377, 0.71063, -0.43559, -0.046867, 0 };
    static constexpr double yClip_HP3F[] = { -0.058837, -0.055352, -0.039383, -0.027809, 0 };
    static constexpr Curve cClip[] = { { G1, false, yClip_G1 }, { G2, false, yClip_G2 }, { G3, false, yClip_G3 }, { LP1F, true, yClip_LP1F }, { LP2F, true, yClip_LP2F }, { LP3F, true, yClip_LP3F }, { TILTL, false, yClip_TILTL }, { TILTH, false, yClip_TILTH }, { N2, true, yClip_N2 }, { HP3F, true, yClip_HP3F } };
    static constexpr Knob kClip { 5, xClip, 10, cClip };
    // LOUDNESS : niveau en dB par rapport a la position 5
    static constexpr double xLoud[] = { 0, 0.004, 0.03125, 0.0625, 0.09375, 0.125, 0.15625, 0.1875, 0.2, 0.21875, 0.25, 0.3125, 0.375, 0.4375, 0.46875, 0.5, 0.5625, 0.625, 0.75, 0.875, 1 };
    static constexpr double yLoud[] = { -83.99, -44.74, -41.3, -37.36, -33.41, -29.47, -25.52, -21.58, -20, -19.25, -18, -15.5, -13, -10.5, -9.25, 0, 1.5, 3, 6, 9, 12 };
    static constexpr int nLoud = 21;
} }
