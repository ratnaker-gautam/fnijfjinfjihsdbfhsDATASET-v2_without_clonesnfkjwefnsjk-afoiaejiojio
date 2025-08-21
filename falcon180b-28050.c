//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 1000 // number of samples
#define fs 44100 // sampling frequency
#define fc 1000 // cutoff frequency
#define Ts 1/fs // sampling interval

int main() {
    // generate input signal
    double t[N];
    for (int i = 0; i < N; i++) {
        t[i] = i*Ts;
    }
    double x[N];
    for (int i = 0; i < N; i++) {
        x[i] = sin(2*M_PI*1000*t[i]) + sin(2*M_PI*2000*t[i]);
    }

    // create filter coefficients
    double b[3] = {1, -2, 1};
    double a[3] = {1, -2*cos(2*M_PI*fc*Ts), 1};

    // filter input signal
    double y[N];
    for (int i = 0; i < N; i++) {
        double sum = 0;
        for (int j = 0; j < 3; j++) {
            sum += b[j]*x[i-j];
        }
        y[i] = sum;
    }

    // plot input and output signals
    FILE *fp = fopen("signal.dat", "w");
    for (int i = 0; i < N; i++) {
        fprintf(fp, "%f %f\n", t[i], x[i]);
    }
    fclose(fp);

    fp = fopen("filtered_signal.dat", "w");
    for (int i = 0; i < N; i++) {
        fprintf(fp, "%f %f\n", t[i], y[i]);
    }
    fclose(fp);

    return 0;
}