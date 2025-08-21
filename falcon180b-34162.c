//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.1415926535897
#define N 1024
#define Fs 44100

int main() {

    // Initializing arrays
    double x[N];
    double y[N];
    double h[N];

    // Initializing filter coefficients
    double a = (2.0 * PI * 5000.0) / Fs;
    double b = 0.0;
    double c = -1.0;
    double d = 1.0;

    // Initializing filter coefficients
    for (int i = 0; i < N; i++) {
        h[i] = ((a * cos(2.0 * PI * i / N)) - 1.0) / (1.0 - c);
    }

    // Initializing input signal
    for (int i = 0; i < N; i++) {
        x[i] = sin(2.0 * PI * i / N);
    }

    // Filtering input signal
    for (int i = 0; i < N; i++) {
        y[i] = 0.0;
        for (int j = 0; j < N; j++) {
            y[i] += h[j] * x[i - j];
        }
    }

    // Plotting input and output signals
    FILE *fp;
    fp = fopen("input_signal.txt", "w");
    for (int i = 0; i < N; i++) {
        fprintf(fp, "%f\n", x[i]);
    }
    fclose(fp);

    fp = fopen("output_signal.txt", "w");
    for (int i = 0; i < N; i++) {
        fprintf(fp, "%f\n", y[i]);
    }
    fclose(fp);

    return 0;
}