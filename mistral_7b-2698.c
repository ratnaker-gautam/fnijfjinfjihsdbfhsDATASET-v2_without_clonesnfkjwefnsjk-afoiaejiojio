//MISTRAL-7B DATASET v1.0 Category: Digital signal processing ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 10
#define A0 0.6
#define A1 0.2
#define A2 0.1
#define B1 0.5
#define B2 0.5

typedef struct {
    float y[N];
    float b[N];
    float a[N];
} filter;

void filter_init(filter *f) {
    int i;

    for (i = 0; i < N; i++) {
        f->a[i] = 1.0;
        f->b[i] = 0.0;
    }

    f->a[0] = A0;
    f->a[1] = A1;
    f->a[2] = A2;
}

void filter_process(filter *f, float x) {
    int i;
    float y = x;

    for (i = N - 1; i >= 0; i--) {
        y = y * f->a[i] + f->b[i] * x;
        f->y[i] = y;
        x = x - B1 * y;
    }

    f->y[0] = y;
}

int main() {
    int i;
    float fs = 1000.0;
    float T = 1.0 / fs;
    filter f;

    filter_init(&f);

    for (i = 0; i < 20; i++) {
        float x = (float) sin(2 * M_PI * 5.0 * T * i);
        filter_process(&f, x);

        printf("%f, ", f.y[0]);
    }

    printf("\n");

    return 0;
}