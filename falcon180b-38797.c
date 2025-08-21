//Falcon-180B DATASET v1.0 Category: Audio processing ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define PI 3.14159265358979323846

typedef struct {
    double freq;
    double gain;
    double phase;
} Oscillator;

typedef struct {
    double freq;
    double gain;
    double phase;
    Oscillator *osc;
} Filter;

double oscillator(Oscillator *osc, double t) {
    double s = sin(osc->phase);
    osc->phase += osc->freq * t;
    if (osc->phase >= 2 * PI) {
        osc->phase -= 2 * PI;
    }
    return s * osc->gain;
}

double filter(Filter *flt, double t, double in) {
    double s = in;
    if (flt->osc) {
        s += oscillator(flt->osc, t);
    }
    return s * flt->gain;
}

int main() {
    Oscillator osc1 = {
       .freq = 440,
       .gain = 0.5,
       .phase = 0
    };
    Oscillator osc2 = {
       .freq = 880,
       .gain = 0.3,
       .phase = 0
    };
    Filter flt = {
       .freq = 1000,
       .gain = 0.8,
       .phase = 0,
       .osc = &osc1
    };
    double t = 0;
    while (t < 5) {
        double s1 = oscillator(&osc1, t);
        double s2 = oscillator(&osc2, t);
        double f = filter(&flt, t, s1 + s2);
        printf("%f\n", f);
        t += 1 / SAMPLE_RATE;
    }
    return 0;
}