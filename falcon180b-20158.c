//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024 // number of samples

int main() {
    int i;
    double x[N], y[N], z[N];
    double theta = M_PI/4; // phase shift angle
    double w = 2*M_PI/N; // angular frequency

    // generate signal with frequency 10 Hz
    for (i = 0; i < N; i++) {
        x[i] = sin(10*w*i + theta);
    }

    // apply FFT to the signal
    for (i = 0; i < N/2; i++) {
        y[i] = x[i];
        z[i] = 0;
    }
    for (i = 0; i < N/2; i++) {
        y[i+N/2] = x[i];
        z[i+N/2] = 0;
    }
    for (i = 0; i < N/2; i++) {
        for (int j = 0; j < N/2; j++) {
            int k = i*N/2 + j;
            y[k] = y[k] + w*z[i]*z[j];
            z[k] = z[k] + w*y[i]*z[j] - w*y[j]*z[i];
        }
    }

    // compute magnitude and phase of FFT
    for (i = 0; i < N/2; i++) {
        y[i] = sqrt(y[i]*y[i] + z[i]*z[i]);
        z[i] = atan2(z[i], y[i]);
    }

    // plot magnitude and phase spectra
    printf("Magnitude spectrum:\n");
    for (i = 0; i < N/2; i++) {
        printf("%d %f\n", i, y[i]);
    }
    printf("Phase spectrum:\n");
    for (i = 0; i < N/2; i++) {
        printf("%d %f\n", i, z[i]);
    }

    return 0;
}