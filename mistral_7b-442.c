//MISTRAL-7B DATASET v1.0 Category: Digital signal processing ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define PI 3.14159265358979323846

typedef struct {
    float b[3];
    float a[3];
    float y1;
    float y2;
} filter;

void butterworth_coeffs(float cutoff_freq, float *b, float *a, int order) {
    float w, zero, pole;

    w = 2 * PI * cutoff_freq;
    zero = -2 * sinf(PI * (order / 2.0));
    pole = cosf(PI * (order / 2.0));

    a[0] = 1.0;
    b[0] = 1.0 / (1.0 + zero * (0.5 * (1.0 + pole)) + pole * (0.5 * (1.0 - pole)));
    a[1] = -2 * (zero * a[0] + 2 * pole * b[0]);
    b[1] = b[0];

    for (int i = 2; i < order + 1; i++) {
        a[i] = a[i - 1] + zero * a[i - 1];
        b[i] = b[i - 1] + zero * b[i - 1];
    }
}

int main(void) {
    int i, N = 1024;
    float sample_rate = 8000.0;
    float input[N], output[N];
    filter filt;
    float cutoff_freq = 1000.0 / sample_rate;

    for (i = 0; i < N; i++) {
        input[i] = sinf((2 * PI * i) / sample_rate);
    }

    butterworth_coeffs(cutoff_freq, filt.b, filt.a, 3);

    for (i = 0; i < N; i++) {
        filt.y1 = filt.y2;
        filt.y2 = input[i];
        output[i] = filt.b[0] * filt.y2 + filt.b[1] * filt.y1 + filt.b[2] * input[i - 1];
        filt.y1 = filt.y2;
    }

    for (i = 0; i < N; i++) {
        printf("%.6f\n", output[i]);
    }

    return 0;
}