//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 512 // number of samples
#define FS 44100 // sampling frequency
#define PI 3.14159265358979323846

int main() {
    float x[N], y[N]; // input and output arrays
    float h[N]; // impulse response of filter
    float theta; // angle of rotation
    int i, j;

    // generate input signal
    for (i = 0; i < N; i++) {
        x[i] = sin(2*PI*50*i/FS); // 50 Hz sine wave
    }

    // design low-pass filter
    for (i = 0; i < N; i++) {
        h[i] = 0.0;
    }
    for (i = 0; i < 10; i++) {
        theta = 2*PI*i/N;
        for (j = 0; j < N; j++) {
            h[j] += sin(theta*j)*sin(theta*j);
        }
    }
    for (i = 0; i < N; i++) {
        h[i] /= 10.0;
    }

    // apply filter
    for (i = 0; i < N; i++) {
        y[i] = 0.0;
        for (j = 0; j < N; j++) {
            y[i] += x[j]*h[N-1-abs(i-j)];
        }
    }

    // plot input and output signals
    printf("Time (s)  Signal\n");
    for (i = 0; i < N; i++) {
        printf("%f %f\n", i/(FS*N), x[i]);
    }
    printf("\n");
    for (i = 0; i < N; i++) {
        printf("%f %f\n", i/(FS*N), y[i]);
    }

    return 0;
}