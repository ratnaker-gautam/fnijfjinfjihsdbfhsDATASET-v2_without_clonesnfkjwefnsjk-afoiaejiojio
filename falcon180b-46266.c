//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 512 // number of samples
#define Fs 44100 // sampling frequency
#define Fc 1000 // cutoff frequency
#define TWOPI (2 * M_PI)

int main() {
    double t, dt;
    int n;
    double fc_norm = Fc / Fs;
    double wc = TWOPI * fc_norm;
    double gain = 1 / (1 + exp(-10 * (wc - 1)));
    double b[2];
    double a[2];
    double y[N];
    double x[N];

    // generate input signal
    for (n = 0; n < N; n++) {
        x[n] = sin(2 * TWOPI * n / Fs);
    }

    // design lowpass filter
    b[0] = gain;
    b[1] = 0;
    a[0] = 1;
    a[1] = -gain;

    // apply filter
    for (n = 0; n < N; n++) {
        y[n] = 0;
        for (int i = 0; i < 2; i++) {
            y[n] += b[i] * x[(n - i) % N];
        }
        x[(n + 1) % N] = y[n];
    }

    // save output signal to file
    FILE *fp = fopen("output.txt", "w");
    fprintf(fp, "time\tsignal\n");
    for (n = 0; n < N; n++) {
        t = (double) n / Fs;
        fprintf(fp, "%f\t%f\n", t, x[n]);
    }
    fclose(fp);

    return 0;
}