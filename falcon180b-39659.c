//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1000
#define Fs 44100
#define PI 3.14159265358979323846

int main() {
    int i;
    double x[N], y[N], sum = 0.0;
    FILE *fp;

    // generate a sine wave
    for (i = 0; i < N; i++) {
        x[i] = sin(2 * PI * 440 * i / Fs);
    }

    // apply a low-pass filter
    double b[] = {1, -1, 1};
    double a[] = {1, -1.98, 0.98};
    for (i = 0; i < N; i++) {
        sum = 0.0;
        for (int j = 0; j < 3; j++) {
            sum += b[j] * y[i - j];
        }
        y[i] = (x[i] - sum) / a[0];
    }

    // save the filtered signal to a file
    fp = fopen("filtered_signal.txt", "w");
    for (i = 0; i < N; i++) {
        fprintf(fp, "%f\n", y[i]);
    }
    fclose(fp);

    // compute the power spectral density
    double P[N/2];
    for (i = 0; i < N/2; i++) {
        sum = 0.0;
        for (int j = 0; j < N; j++) {
            sum += x[j] * cos(2 * PI * i * j / N);
        }
        P[i] = 2.0 * sum / N;
    }

    // save the power spectral density to a file
    fp = fopen("psd.txt", "w");
    for (i = 0; i < N/2; i++) {
        fprintf(fp, "%f\n", P[i]);
    }
    fclose(fp);

    return 0;
}