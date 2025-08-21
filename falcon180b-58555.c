//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024

int main() {
    int i;
    double x[N], y[N], z[N];
    double w = 2*M_PI/N;

    // Generating a sine wave
    for (i=0; i<N; i++) {
        x[i] = sin(i*w);
    }

    // Generating a cosine wave
    for (i=0; i<N; i++) {
        y[i] = cos(i*w);
    }

    // Multiplying the two waves
    for (i=0; i<N; i++) {
        z[i] = x[i]*y[i];
    }

    // Performing FFT on the multiplied wave
    for (i=0; i<N; i++) {
        z[i] = z[i]*exp(-2*M_PI*i*w*N/log(2.0));
    }

    // Inverse FFT to get the original wave
    for (i=0; i<N; i++) {
        z[i] = z[i]*N/log(2.0);
    }

    // Printing the results
    printf("Original wave:\n");
    for (i=0; i<N; i++) {
        printf("%lf ", x[i]);
    }
    printf("\n");

    printf("Cosine wave:\n");
    for (i=0; i<N; i++) {
        printf("%lf ", y[i]);
    }
    printf("\n");

    printf("Multiplied wave:\n");
    for (i=0; i<N; i++) {
        printf("%lf ", z[i]);
    }
    printf("\n");

    return 0;
}