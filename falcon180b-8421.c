//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024
#define Fs 44100
#define PI 3.14159265358979323846

int main() {
    // declare variables
    double x[N], y[N], t[N], window[N], sum = 0;
    int i, j, k, n;

    // generate sine wave
    for (i = 0; i < N; i++) {
        t[i] = (double)i / Fs;
        x[i] = sin(2 * PI * 440 * t[i]);
    }

    // apply window function
    for (i = 0; i < N; i++) {
        window[i] = 0.5 - 0.5 * cos(2 * PI * i / (N - 1));
    }

    // multiply window function with signal
    for (i = 0; i < N; i++) {
        y[i] = x[i] * window[i];
        sum += y[i];
    }

    // calculate average
    sum /= N;

    // normalize signal
    for (i = 0; i < N; i++) {
        y[i] = (y[i] - sum) / (2 * 0.5);
    }

    // write output file
    FILE *fp;
    fp = fopen("output.txt", "w");

    for (i = 0; i < N; i++) {
        fprintf(fp, "%.6f\n", y[i]);
    }

    fclose(fp);

    return 0;
}