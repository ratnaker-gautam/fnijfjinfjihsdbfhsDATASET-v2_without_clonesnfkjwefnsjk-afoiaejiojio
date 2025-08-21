//MISTRAL-7B DATASET v1.0 Category: Digital signal processing ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024
#define PI M_PI

typedef struct {
    float re;
    float im;
} complex;

complex h[N];

void init_h(float fs, float q) {
    float w, a, b0, b1, b2;
    int i;

    for (i = 0; i < N; i++) {
        w = 2 * PI * i / fs;
        a = 1.0 + q * cos(w);
        b0 = 1.0 / (a + q * sin(w) * sin(w));
        b1 = -2.0 * q * sin(w) / (a + q * sin(w) * sin(w));
        b2 = b0;
        h[i].re = b0;
        h[i].im = b1;
    }
}

void filter(float input[], float output[], float fs, int len) {
    complex x, y;
    int i;

    for (i = 0; i < len; i++) {
        x.re = input[i];
        x.im = 0.0;
        y.re = h[i].re * x.re - h[i].im * x.im;
        y.im = h[i].re * x.im + h[i].im * x.re;
        output[i] = y.re;
    }
}

int main() {
    int i;
    float input[N], output[N];
    float fs = 8000.0;
    float q = 0.2;

    init_h(fs, q);

    for (i = 0; i < N; i++) {
        input[i] = sin(2 * PI * i / fs);
    }

    filter(input, output, fs, N);

    for (i = 0; i < N; i++) {
        printf("%f\n", output[i]);
    }

    return EXIT_SUCCESS;
}