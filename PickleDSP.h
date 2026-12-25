#pragma once
//==============================================================================
// STRONG PICKLE (NINE HANDS | DSP) - moteur audio, sans dependance JUCE (testable hors plugin).
// Fuzz a trois etages d'ecretage. Structure :
//  IN -> [OCTAVE] -> [sur-echantillonnage x4]
//     -> passe-haut 2 x 2e ordre, passe-bas 2e ordre, correction       (grave et aigu retires avant la fuzz)
//     -> SUSTAIN -> 1er ecretage, legerement asymetrique
//     -> passe-haut, passe-bas 2e ordre, correction -> CRUNCH / CLIP -> 2e ecretage
//     -> tone stack FILTER (branche passe-bas + branche passe-haut)
//     -> SCOOP / VOICE 1 ou 2 (bascule grave / aigu, passe-bas raide) -> 3e ecretage, franc
//     -> passe-bas de sortie partiel (l'aigu de l'ecretage reste) -> [decimation]
//     -> egalisation, SCOOP, coupe-bas raide -> LOUDNESS -> OUT (polarite inversee)
// Les valeurs sont dans PickleCalib.h.
// OCTAVE : dephaseur (gains 1 et 0,78) et deux diodes Schottky : redressement double alternance, la frequence double, puis la
// fuzz l'ecrete. Inverseur : haut = Fat (liaison 15 nF), milieu = off, bas = Bright (liaison 1 nF).
//==============================================================================

#include <cmath>
#include <vector>
#include <algorithm>
#include <cstring>
#include <utility>

namespace pickle
{
    constexpr double pi = 3.14159265358979323846;

    inline float clampf (float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }
    inline float dbToGain (float db) { return std::pow (10.0f, db * 0.05f); }

    //--------------------------------------------------------------------------
    struct Biquad
    {
        double b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0;
        double z1 = 0, z2 = 0;

        void set (double nb0, double nb1, double nb2, double na0, double na1, double na2)
        {
            b0 = nb0 / na0; b1 = nb1 / na0; b2 = nb2 / na0; a1 = na1 / na0; a2 = na2 / na0;
        }
        void lowpass (double sr, double fc, double q = 0.7071)
        {
            fc = std::min (std::max (fc, 10.0), sr * 0.45);
            const double w = 2 * pi * fc / sr, c = std::cos (w), al = std::sin (w) / (2 * q);
            set ((1 - c) / 2, 1 - c, (1 - c) / 2, 1 + al, -2 * c, 1 - al);
        }
        void highpass (double sr, double fc, double q = 0.7071)
        {
            fc = std::min (std::max (fc, 5.0), sr * 0.45);
            const double w = 2 * pi * fc / sr, c = std::cos (w), al = std::sin (w) / (2 * q);
            set ((1 + c) / 2, -(1 + c), (1 + c) / 2, 1 + al, -2 * c, 1 - al);
        }
        void peak (double sr, double fc, double q, double db)
        {
            fc = std::min (std::max (fc, 10.0), sr * 0.45);
            const double A = std::pow (10.0, db / 40.0);
            const double w = 2 * pi * fc / sr, c = std::cos (w), al = std::sin (w) / (2 * q);
            set (1 + al * A, -2 * c, 1 - al * A, 1 + al / A, -2 * c, 1 - al / A);
        }
        void lowShelf (double sr, double fc, double db, double s = 0.8)
        {
            fc = std::min (std::max (fc, 10.0), sr * 0.45);
            const double A = std::pow (10.0, db / 40.0);
            const double w = 2 * pi * fc / sr, c = std::cos (w), sn = std::sin (w);
            const double al = sn / 2 * std::sqrt ((A + 1 / A) * (1 / s - 1) + 2), sa = 2 * std::sqrt (A) * al;
            set (A * ((A + 1) - (A - 1) * c + sa), 2 * A * ((A - 1) - (A + 1) * c), A * ((A + 1) - (A - 1) * c - sa),
                 (A + 1) + (A - 1) * c + sa, -2 * ((A - 1) + (A + 1) * c), (A + 1) + (A - 1) * c - sa);
        }
        void highShelf (double sr, double fc, double db, double s = 0.8)
        {
            fc = std::min (std::max (fc, 10.0), sr * 0.45);
            const double A = std::pow (10.0, db / 40.0);
            const double w = 2 * pi * fc / sr, c = std::cos (w), sn = std::sin (w);
            const double al = sn / 2 * std::sqrt ((A + 1 / A) * (1 / s - 1) + 2), sa = 2 * std::sqrt (A) * al;
            set (A * ((A + 1) + (A - 1) * c + sa), -2 * A * ((A - 1) + (A + 1) * c), A * ((A + 1) + (A - 1) * c - sa),
                 (A + 1) - (A - 1) * c + sa, 2 * ((A - 1) - (A + 1) * c), (A + 1) - (A - 1) * c - sa);
        }
        inline float process (float xf) noexcept
        {
            const double x = xf;
            const double y = b0 * x + z1;
            z1 = b1 * x - a1 * y + z2;
            z2 = b2 * x - a2 * y;
            return (float) y;
        }
        void reset() { z1 = z2 = 0; }
    };

    struct OnePole   // passe-bas / passe-haut du 1er ordre
    {
        float a = 0, z = 0;
        void setLP (double sr, double fc) { a = (float) std::exp (-2 * pi * fc / sr); }
        inline float lp (float x) noexcept { z = x + a * (z - x); return z; }
        inline float hp (float x) noexcept { z = x + a * (z - x); return x - z; }
        void reset() { z = 0; }
    };

    // Lissage a 2 poles (deux 1er ordre en cascade) : pas de marche d'escalier
    struct Smooth2
    {
        float c = 0.01f, s1 = 0, s2 = 0;
        void setTime (double sr, double ms) { c = (float) (1.0 - std::exp (-1.0 / (ms * 0.001 * sr))); }
        void reset (float v) { s1 = s2 = v; }
        inline float next (float target) noexcept { s1 += (target - s1) * c; s2 += (s1 - s2) * c; return s2; }
        bool settled (float target) const { return std::abs (s2 - target) < 1.0e-5f && std::abs (s1 - target) < 1.0e-5f; }
    };

    //--------------------------------------------------------------------------
    // Sur-echantillonnage x4 : filtre RIF a phase lineaire (sinc fenetre de Kaiser)
    // en polyphase pour la montee et la descente.
    struct Oversampler4
    {
        static constexpr int factor = 4;
        static constexpr int taps = 128;          // multiple de 4
        float h[taps] {};
        float hist[taps * 2] {};                  // ligne a retard (entree x4) doublee pour lecture contigue
        int   pos = 0;
        float upHist[taps / factor * 2] {};
        int   upPos = 0;

        static double bessel0 (double x)
        {
            double s = 1, t = 1;
            for (int k = 1; k < 30; ++k) { t *= (x / (2 * k)) * (x / (2 * k)); s += t; }
            return s;
        }

        void design()
        {
            const double fc = 0.5 / factor * 0.90;   // coupure ~ 0,45 x Fs d'origine
            const double beta = 8.6;
            double sum = 0;
            for (int n = 0; n < taps; ++n)
            {
                const double m = n - (taps - 1) * 0.5;
                const double x = 2 * fc * m;
                const double sinc = std::abs (x) < 1e-12 ? 1.0 : std::sin (pi * x) / (pi * x);
                const double r = 2.0 * n / (taps - 1) - 1.0;
                const double w = bessel0 (beta * std::sqrt (std::max (0.0, 1 - r * r))) / bessel0 (beta);
                h[n] = (float) (2 * fc * sinc * w);
                sum += h[n];
            }
            for (auto& v : h) v = (float) (v / sum);
            reset();
        }
        void reset()
        {
            std::fill (std::begin (hist), std::end (hist), 0.0f);
            std::fill (std::begin (upHist), std::end (upHist), 0.0f);
            pos = upPos = 0;
        }
        // latence totale (montee + descente) en echantillons a la frequence d'origine
        // (la decimation rend l'echantillon de la derniere phase : 3/4 d'echantillon de moins)
        static double latency() { return (taps - 1) / (double) factor - (factor - 1) / (double) factor; }

        // 1 echantillon -> 4 echantillons
        inline void up (float x, float* out) noexcept
        {
            constexpr int L = taps / factor;
            upPos = (upPos + L - 1) % L;
            upHist[upPos] = x; upHist[upPos + L] = x;
            const float* hp = upHist + upPos;
            for (int ph = 0; ph < factor; ++ph)
            {
                float acc = 0;
                for (int k = 0; k < L; ++k)
                    acc += h[k * factor + ph] * hp[k];
                out[ph] = acc * factor;
            }
        }
        // 4 echantillons -> 1 echantillon
        inline float down (const float* in) noexcept
        {
            for (int i = 0; i < factor; ++i)
            {
                pos = (pos + taps - 1) % taps;
                hist[pos] = in[i]; hist[pos + taps] = in[i];
            }
            const float* hp = hist + pos;
            float acc = 0;
            for (int k = 0; k < taps; ++k)
                acc += h[k] * hp[k];
            return acc;
        }
    };

    //--------------------------------------------------------------------------

    //--------------------------------------------------------------------------
}   // namespace pickle (outils)

#include "PickleCalib.h"
namespace pickle
{
    struct Params
    {
        float loudness = 5.0f, sustain = 5.0f, filter = 5.0f;   // 0..10 comme sur la pedale
        float crunch = 5.0f, scoop = 5.0f;                      // petits potards 0..10
        float voice = 0.0f, clip = 10.0f;                       // VOICE : 0 = position 1, 10 = position 2 ; CLIP 0..10
        int   octave = 0;                                       // 0 off, 1 Fat, 2 Bright
        bool  active = true;
        int   gate = 1;                                         // noise gate : 0 = off, 1 leger (defaut, v1.9.1), 2 moyen, 3 fort
    };

    // interpolation cubique monotone (Fritsch-Carlson) : passe par tous les points mesures, sans depassement
    // e : ecart ajoute a la courbe, dose par q (position 2 de VOICE)
    inline double pchip (const double* x, const double* yy, int n, double t, const double* e = nullptr, double q = 0.0)
    {
        const bool two = e != nullptr && q > 0.0;
        struct Y { const double *a, *b; double q; double operator[] (int k) const { return b != nullptr ? a[k] + q * b[k] : a[k]; } } y { yy, two ? e : nullptr, q };
        if (t <= x[0]) return y[0];
        if (t >= x[n - 1]) return y[n - 1];
        int i = 0; while (i < n - 2 && t > x[i + 1]) ++i;
        auto h = [&] (int k) { return x[k + 1] - x[k]; };
        auto d = [&] (int k) { return (y[k + 1] - y[k]) / h (k); };
        auto m = [&] (int k)
        {
            if (k == 0) return d (0);
            if (k == n - 1) return d (n - 2);
            const double a = d (k - 1), b = d (k);
            if (a * b <= 0.0) return 0.0;
            const double w1 = 2 * h (k) + h (k - 1), w2 = h (k) + 2 * h (k - 1);
            return (w1 + w2) / (w1 / a + w2 / b);
        };
        const double H = h (i), s = (t - x[i]) / H, s2 = s * s, s3 = s2 * s;
        return y[i] * (2 * s3 - 3 * s2 + 1) + H * m (i) * (s3 - 2 * s2 + s) + y[i + 1] * (3 * s2 - 2 * s3) + H * m (i + 1) * (s3 - s2);
    }

    // etage d'ecretage : genou regle par n (petit = doux, grand = franc), sortie bornee a +-1
    struct Clip
    {
        float n = 3.0f, inv = 1.0f / 3.0f;
        void set (double nn) { n = (float) std::min (30.0, std::max (1.0, nn)); inv = 1.0f / n; }
        inline float operator() (float x) const noexcept
        {
            const float a = std::abs (x);
            if (a < 1.0e-6f) return x;
            if (a > 60.0f) return x > 0 ? 1.0f : -1.0f;
            // |x| > 1 : forme equivalente, sans debordement de la puissance
            const float y = a <= 1.0f ? a * std::pow (1.0f + std::pow (a, n), -inv)
                                      : std::pow (1.0f + std::pow (a, -n), -inv);
            return x > 0 ? y : -y;
        }
    };

    //--------------------------------------------------------------------------
    // Coefficients d'un reglage : calcules une fois, partages par les deux canaux
    struct Voicing
    {
        enum { preHP1, preHP2, preLP, prePk, midHP, midLP, midPk, toneLP, tiltLo, tiltHi, lp6a, lp6b, lp6c, lpOut, postLP, eqHi, numOs };
        enum { scoopHP, eq1, eq2, eq3, sub1, sub2, sub3, sub4, numPost };
        Biquad os[numOs], post[numPost];
        float g1 = 1, g2 = 1, g3 = 1, ta = 0, b1 = 0, b1Out = 0, bias = 0, b3 = 0, b3Out = 0, mix = 0, out = 1;
        Clip c1, c2, c3;

        static void firstOrder (Biquad& b, double sr, double fZero, double fPole)      // (s + wz) / (s + wp)
        {
            const double kz = std::tan (pi * std::min (fZero, sr * 0.45) / sr), kp = std::tan (pi * std::min (fPole, sr * 0.45) / sr);
            b.set (1 + kz, kz - 1, 0, 1 + kp, kp - 1, 0);
        }
        static void lowpass1 (Biquad& b, double sr, double f)
        {
            const double k = std::tan (pi * std::min (f, sr * 0.45) / sr);
            b.set (k, k, 0, 1 + k, k - 1, 0);
        }

        void update (double sr, double srO, double sus, double fil, double cru, double scp, double voi, double clp)
        {
            double v[cal::numIds];
            for (int i = 0; i < cal::numIds; ++i) v[i] = cal::base[i] + voi * cal::voice2[i];
            const std::pair<const cal::Knob*, double> ks[] = { { &cal::kSustain, sus }, { &cal::kFilter, fil }, { &cal::kCrunch, cru },
                                                               { &cal::kScoop, scp }, { &cal::kClip, clp } };
            double slp = 0.0;
            for (auto& [k, x] : ks)
                for (int c = 0; c < k->nc; ++c)
                {
                    const double d = pchip (k->x, k->c[c].y, k->n, x, k->c[c].d, voi);
                    if (k->c[c].id == cal::SLP) slp = std::min (slp, d);   // passe-bas raide : le plus bas des potards l'emporte
                    else v[k->c[c].id] += d;
                }
            v[cal::SLP] += slp;
            for (int i = 0; i < cal::numIds; ++i)
            {
                v[i] = std::min (cal::hi[i], std::max (cal::lo[i], v[i]));
                if (cal::isLog[i]) v[i] = std::exp (v[i]);
            }
            using namespace cal;
            auto lim = [srO] (double f) { return std::min (srO * 0.45, std::max (20.0, f)); };
            os[preHP1].highpass (srO, v[HP1F], v[HP1Q]);  os[preHP2].highpass (srO, v[HP2F], v[HP2Q]);
            os[preLP].lowpass (srO, lim (v[LP1F]), v[LP1Q]);
            os[midHP].highpass (srO, v[HP3F], v[HP3Q]);   os[midLP].lowpass (srO, lim (v[LP2F]), v[LP2Q]);
            os[prePk].peak (srO, lim (v[PKF]), v[PKQ], v[PKG]);  os[midPk].peak (srO, lim (v[PMF]), v[PMQ], v[PMG]);
            // branche passe-haut du tone stack fondue dans toneHP (process) ; branche passe-bas : 2e ordre
            os[toneLP].lowpass (srO, lim (v[TLF]), v[TLQ]);
            const double k = std::tan (pi * std::min (v[THF], srO * 0.45) / srO); thB = 1.0 / (1 + k); thA = (k - 1) / (1 + k);
            tb = std::pow (10.0, v[TB] / 20);
            shelf (os[tiltLo], srO, v[TILTLF], v[TILTL], false); shelf (os[tiltHi], srO, v[TILTHF], v[TILTH], true);
            const double fl = lim (v[SLP]);
            os[lp6a].lowpass (srO, fl, 0.5177); os[lp6b].lowpass (srO, fl, 0.7071); os[lp6c].lowpass (srO, fl, 1.9319);
            lowpass1 (os[lpOut], srO, lim (v[LP3F]));
            os[postLP].lowpass (srO, lim (v[POF]), v[POQ]);
            g1 = (float) std::pow (10.0, v[G1] / 20); g2 = (float) std::pow (10.0, v[G2] / 20); g3 = (float) std::pow (10.0, v[G3] / 20);
            ta = (float) std::pow (10.0, v[TA] / 20);
            c1.set (v[N1]); c2.set (v[N2]); c3.set (v[N3]);
            b1 = (float) v[B1]; b1Out = c1 (b1); bias = (float) v[BIAS]; b3 = (float) v[B3]; b3Out = c3 (b3);
            mix = (float) (1.0 / (1.0 + std::exp (-v[MIX3])));
            firstOrder (post[scoopHP], sr, v[PZF], v[PPF]);
            post[eq1].peak (sr, v[P1F], v[P1Q], v[P1G]); post[eq2].peak (sr, v[P2F], v[P2Q], v[P2G]); post[eq3].peak (sr, v[P3F], v[P3Q], v[P3G]);
            shelf (os[eqHi], srO, v[HSF], v[HSG], true);
            post[sub1].highpass (sr, v[HOF], v[HOQ1]); post[sub2].highpass (sr, v[HOF], v[HOQ2]);
            post[sub3].highpass (sr, v[HOF], v[HOQ3]); post[sub4].highpass (sr, v[HOF], v[HOQ4]);
            out = -(float) std::pow (10.0, v[OUTDB] / 20);        // polarite de sortie inversee
        }
        double thB = 1, thA = 0, tb = 1;

        static void shelf (Biquad& b, double sr, double f, double db, bool high)
        {
            if (high) b.highShelf (sr, f, db, 1.0); else b.lowShelf (sr, f, db, 1.0);
        }
    };

    //--------------------------------------------------------------------------
    class Channel
    {
    public:
        void prepare (double sampleRate)
        {
            sr = sampleRate; srO = sr * Oversampler4::factor;
            os.design();
            reset();
            dcIn.setLP (sr, 4.0); dcOct.setLP (srO, 12.0); octLp.lowpass (srO, 9000.0, 0.7);
        }
        void reset()
        {
            os.reset(); thX = thY = 0;
            for (auto& s : st) s = {};
            for (auto& s : sp) s = {};
            dcIn.reset(); dcOct.reset(); octLp.reset();
        }
        // OCTAVE : 0 off, 1 Fat, 2 Bright. Condensateur de liaison apres le redresseur 15 nF (Fat) ou 1 nF (Bright)
        // sur ~100 k -> passe-haut a ~106 Hz ou ~1,6 kHz.
        void setOctave (int mode)
        {
            octave = mode > 0;
            dcOct.setLP (srO, mode == 2 ? 1.0 / (2 * pi * 100e3 * 1e-9) : 1.0 / (2 * pi * 100e3 * 15e-9));
            dcOct.z = 0.0f; octLp.reset();
        }

        // une diode Schottky sur la charge commune : demi-alternance au genou doux (k)
        static inline float diodeHalf (float u) noexcept
        {
            constexpr float k = 0.05f;
            return 0.5f * (u + std::sqrt (u * u + k * k)) - 0.5f * k;
        }
        // redresseur double alternance : dephaseur + 2 diodes Schottky (genou doux, seuil vf)
        static inline float octaveUp (float v) noexcept
        {
            constexpr float g1 = 1.0f, g2 = 0.78f, vf = 0.10f;
            return diodeHalf (g1 * v - vf) + diodeHalf (-g2 * v - vf);
        }

        inline float process (float x, const Voicing& v) noexcept
        {
            float up[Oversampler4::factor];
            if (! octave) os.up (x, up);
            else
            {
                os.up (dcIn.hp (x) * octIn, up);                       // etage d'entree (~ x10) devant le redresseur
                for (auto& u : up) u = octLp.process (dcOct.hp (octaveUp (u))) * (octGain / octIn);
            }
            for (auto& u : up)
            {
                double s = run (v, Voicing::prePk, run (v, Voicing::preLP, run (v, Voicing::preHP2, run (v, Voicing::preHP1, u))));
                s = v.c1 ((float) s * v.g1 + v.b1) - v.b1Out;
                s = run (v, Voicing::midPk, run (v, Voicing::midLP, run (v, Voicing::midHP, s)));
                s = v.c2 ((float) s * v.g2 + v.bias);                  // la composante continue decentre le 3e etage
                const double hp = v.thB * (s - thX) - v.thA * thY; thX = s; thY = hp;
                s = v.ta * run (v, Voicing::toneLP, s) + v.tb * hp;
                for (int k = Voicing::tiltLo; k <= Voicing::lpOut; ++k) s = run (v, k, s);
                const float c = v.c3 ((float) s * v.g3 + v.b3) - v.b3Out;
                u = (float) run (v, Voicing::eqHi, run (v, Voicing::postLP, c) * (1.0f - v.mix) + c * v.mix);
            }
            double y = os.down (up);
            for (int k = 0; k < Voicing::numPost; ++k) y = step (v.post[k], sp[k], y);
            return (float) y * v.out;
        }

    private:
        struct State { double z1 = 0, z2 = 0; };
        static inline double step (const Biquad& c, State& s, double x) noexcept
        {
            const double y = c.b0 * x + s.z1;
            s.z1 = c.b1 * x - c.a1 * y + s.z2;
            s.z2 = c.b2 * x - c.a2 * y;
            return y;
        }
        inline double run (const Voicing& v, int k, double x) noexcept { return step (v.os[k], st[k], x); }

        double sr = 48000.0, srO = 192000.0, thX = 0, thY = 0;
        bool octave = false;
        static constexpr float octIn = 10.0f, octGain = 2.4f;     // le redressement perd du niveau : remis au niveau de la fuzz sans octave
        OnePole dcIn, dcOct;
        Biquad octLp;
        Oversampler4 os;
        State st[Voicing::numOs], sp[Voicing::numPost];
    };

    //--------------------------------------------------------------------------
    class Engine
    {
    public:
        static constexpr int maxChannels = 2;

        void prepare (double sampleRate, int numChannels)
        {
            sr = sampleRate;
            nCh = std::min (maxChannels, std::max (1, numChannels));
            for (auto& c : ch) c.prepare (sr);
            for (auto* s : { &sLoud, &sSus, &sFil, &sCru, &sScp, &sVoi, &sClp })
                s->setTime (sr, 14.0);
            sScp.setTime (sr, 28.0);       // SCOOP deplace beaucoup le grave et l'aigu : plus lent, aucun clic
            sActive.setTime (sr, 3.0);
            sVoice.setTime (sr, 4.0);
            first = true; dirty = true; outGain = 0.0f;
            counter = 0;
            gateDetHP.highpass (sr, 110.0, 0.707);
            gateEnv = 0.0f; gateGain = 1.0f; gateOpen = true; gateHold = 0;
            gateRelEnv = (float) std::exp (-1.0 / (0.030 * sr));
            gateAtt    = (float) (1.0 - std::exp (-1.0 / (0.0008 * sr)));
            gateRel    = (float) (1.0 - std::exp (-1.0 / (0.150 * sr)));
            gateHoldLen = (int) (0.080 * sr);
            std::memset (dryLine, 0, sizeof (dryLine));
            dryPos = 0;
            dryDelay = latencyInt();
        }

        static double latencySamples() { return Oversampler4::latency(); }
        static int latencyInt() { return (int) std::lround (Oversampler4::latency()); }

        // LOUDNESS : 0 = coupe
        static float loudnessDb (float knob) { return (float) pchip (cal::xLoud, cal::yLoud, cal::nLoud, knob01 (knob)); }
        static float knob01 (float knob) { return clampf (knob / 10.0f, 0.0f, 1.0f); }

        void process (float* const* io, int numSamples, const Params& p)
        {
            if (first)
            {
                sLoud.reset (p.loudness); sSus.reset (p.sustain); sFil.reset (p.filter);
                sCru.reset (p.crunch); sScp.reset (p.scoop); sVoi.reset (p.voice); sClp.reset (p.clip);
                sActive.reset (p.active ? 1.0f : 0.0f); sVoice.reset (1.0f);
                curOct = p.octave; first = false;
                for (auto& c : ch) c.setOctave (curOct);
                counter = 0; dirty = true;
            }

            for (int i = 0; i < numSamples; ++i)
            {
                // inverseur OCTAVE : court fondu (le circuit change d'un coup, comme un vrai inverseur, sans clic)
                if (p.octave != curOct)
                {
                    const float m = sVoice.next (0.0f);
                    if (m < 0.002f)
                    {
                        curOct = p.octave; sVoice.reset (0.0f);
                        for (auto& c : ch) c.setOctave (curOct);
                    }
                }
                else
                    sVoice.next (1.0f);

                const float ld  = sLoud.next (p.loudness);
                const float su  = sSus.next (p.sustain);
                const float fi  = sFil.next (p.filter);
                const float cr  = sCru.next (p.crunch), sc = sScp.next (p.scoop);
                const float vo  = sVoi.next (p.voice),  cl = sClp.next (p.clip);
                const float act = sActive.next (p.active ? 1.0f : 0.0f);
                // filtres et gains : recalcules tous les 8 echantillons, seulement pendant qu'un potard bouge
                if ((counter++ & 7) == 0)
                {
                    const float now[6] = { su, fi, cr, sc, vo, cl };
                    for (int k = 0; k < 6; ++k) if (std::abs (now[k] - used[k]) > 1.0e-4f) dirty = true;
                    if (dirty)
                    {
                        std::copy (now, now + 6, used); dirty = false;
                        voicing.update (sr, sr * Oversampler4::factor, knob01 (su), knob01 (fi), knob01 (cr), knob01 (sc), knob01 (vo), knob01 (cl));
                    }
                    loudGain = dbToGain (loudnessDb (ld) + (curOct == 1 ? octTrim : (curOct == 2 ? octTrimBright : 0.0f)));
                }
                outGain += (loudGain - outGain) * 0.05f;        // pas de marche entre deux calculs
                const float out = outGain * sVoice.s2;

                float gg = 1.0f;
                if (p.gate > 0)
                {
                    const float mono = nCh > 1 ? 0.5f * (io[0][i] + io[1][i]) : io[0][i];
                    const float d = std::abs ((float) gateDetHP.process (mono));
                    gateEnv = std::max (d, gateEnv * gateRelEnv);
                    static const float openDb[4] = { -200.0f, -74.0f, -66.0f, -56.0f };
                    const float thrOpen = dbToGain (openDb[std::min (3, p.gate)]), thrClose = thrOpen * 0.5f;
                    if (gateEnv > thrOpen)       { gateOpen = true; gateHold = gateHoldLen; }
                    else if (gateEnv < thrClose) { if (gateHold > 0) --gateHold; else gateOpen = false; }
                    const float tg = gateOpen ? 1.0f : 0.0f;
                    gateGain += (tg - gateGain) * (tg > gateGain ? gateAtt : gateRel);
                    gg = gateGain * gateGain;
                }
                else { gateGain = 1.0f; gateOpen = true; }

                for (int c = 0; c < nCh; ++c)
                {
                    const float x = io[c][i];
                    const float wet = ch[c].process (x, voicing) * out * gg;
                    float* dl = dryLine[c];
                    dl[dryPos] = x;
                    const float dry = dl[(dryPos + dryLen - dryDelay) % dryLen];
                    io[c][i] = safety (dry + (wet - dry) * act);
                }
                dryPos = (dryPos + 1) % dryLen;
            }
        }

        float octTrim = 0.0f;       // OCTAVE Fat : meme volume percu qu'en fuzz seule (tests)
        float octTrimBright = 0.7f; // OCTAVE Bright

    private:
        static inline float safety (float x) noexcept
        {
            const float ax = std::abs (x);
            if (ax < 0.95f) return x;
            return std::copysign (0.95f + 0.05f * std::tanh ((ax - 0.95f) / 0.05f), x);
        }

        float gateEnv = 0.0f, gateGain = 1.0f, gateRelEnv = 0.999f, gateAtt = 0.03f, gateRel = 0.0002f;
        bool  gateOpen = true; int gateHold = 0, gateHoldLen = 3840;
        Biquad gateDetHP;

        double sr = 48000.0;
        int nCh = 2;
        static constexpr int dryLen = 64;
        float dryLine[maxChannels][dryLen] {};
        int dryPos = 0, dryDelay = 32;
        Channel ch[maxChannels];
        Smooth2 sLoud, sSus, sFil, sCru, sScp, sVoi, sClp, sActive, sVoice;
        Voicing voicing;
        float used[6] {}, loudGain = 1.0f, outGain = 0.0f;
        bool dirty = true;
        int curOct = 0;
        bool first = true;
        unsigned counter = 0;
    };
}
