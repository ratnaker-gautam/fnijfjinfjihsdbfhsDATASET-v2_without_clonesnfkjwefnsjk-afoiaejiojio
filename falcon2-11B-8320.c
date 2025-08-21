//Falcon2-11B DATASET v1.0 Category: Digital signal processing ; Style: minimalist
#include <stdio.h>
#include <math.h>

void fft(double* x, int n) {
    int i;
    double w;

    w = 1.0 / (double) n;

    for (i = 0; i < n; i++) {
        x[i] = x[i] * w;
    }

    for (i = 0; i < n; i++) {
        double temp;
        int j;

        for (j = 0; j < n; j++) {
            double product;

            if (i == j) {
                product = 1.0;
            } else {
                product = 0.0;
            }

            x[j] = x[j] + product * x[i];
        }

        temp = x[0];
        for (j = 1; j < n; j++) {
            x[j] = x[j] - temp * x[j - 1];
            temp = temp * x[n - j];
        }
    }
}

int main() {
    double x[] = {1.0, 2.0, 3.0, 4.0, 5.0};
    int n = 5;

    printf("Input signal:\n");
    for (int i = 0; i < n; i++) {
        printf("%f\n", x[i]);
    }

    fft(x, n);

    printf("FFT of the signal:\n");
    for (int i = 0; i < n; i++) {
        printf("%f\n", x[i]);
    }

    return 0;
}