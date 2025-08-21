//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define N 100

float x[N];
float y[N];

void generate_signal() {
    for (int i = 0; i < N; i++) {
        x[i] = sin(2 * PI * i / N);
        y[i] = x[i] + 0.5 * sin(4 * PI * i / N);
    }
}

void print_signal() {
    for (int i = 0; i < N; i++) {
        printf("%f ", y[i]);
    }
    printf("\n");
}

void fft(float x[], float y[], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == j) {
                y[i] = x[i] * n;
            } else if (i > j) {
                y[i] = y[i] + x[j] * cos(2 * PI * j * i / n);
            } else {
                y[i] = y[i] + x[j] * cos(2 * PI * i * j / n);
            }
        }
    }
}

void ifft(float x[], float y[], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            y[i] = y[i] + x[j] * cos(2 * PI * j * i / n);
        }
        y[i] = y[i] / n;
    }
}

int main() {
    generate_signal();
    print_signal();

    fft(x, y, N);
    printf("FFT:\n");
    print_signal();

    ifft(y, x, N);
    printf("IFFT:\n");
    print_signal();

    return 0;
}