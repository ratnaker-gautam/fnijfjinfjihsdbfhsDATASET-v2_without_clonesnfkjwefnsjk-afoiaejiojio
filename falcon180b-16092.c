//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define PI 3.14159265358979323846
#define N 1024

typedef struct {
    int id;
    double freq;
    double amp;
    double phase;
} Signal;

void init_signal(Signal *sig, int id, double freq, double amp, double phase) {
    sig->id = id;
    sig->freq = freq;
    sig->amp = amp;
    sig->phase = phase;
}

double compute_signal(Signal *sig, double t) {
    return sig->amp * cos(2 * PI * sig->freq * t + sig->phase);
}

void mix_signals(double *out, Signal *in1, Signal *in2) {
    int i;
    for(i=0; i<N; i++) {
        out[i] = compute_signal(in1, i/N) + compute_signal(in2, i/N);
    }
}

void filter_signal(double *out, Signal *in, double cutoff) {
    int i;
    double b[3] = {1.0, -2.0, 1.0};
    double a[3] = {1.0, -2.0 * cos(2 * PI * cutoff * N), 1.0};
    double y[3] = {0.0, 0.0, 0.0};
    for(i=0; i<N; i++) {
        y[0] += b[0] * in->amp * cos(2 * PI * in->freq * i/N + in->phase);
        y[1] += b[1] * in->amp * cos(2 * PI * in->freq * i/N + in->phase);
        y[2] += b[2] * in->amp * cos(2 * PI * in->freq * i/N + in->phase);
        out[i] = (a[0] * y[0] + a[1] * y[1] + a[2] * y[2]) / 3.0;
    }
}

void main() {
    int i;
    Signal sig1, sig2;
    double out[N];

    // Initialize signals
    init_signal(&sig1, 1, 440, 0.5, 0.0);
    init_signal(&sig2, 2, 880, 0.3, 0.0);

    // Mix signals
    mix_signals(out, &sig1, &sig2);

    // Filter signal
    filter_signal(out, &sig1, 200);

    // Print signal
    for(i=0; i<N; i++) {
        printf("%f\n", out[i]);
    }
}