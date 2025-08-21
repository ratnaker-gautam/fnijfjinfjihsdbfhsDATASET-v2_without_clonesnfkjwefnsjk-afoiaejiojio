//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1000
#define PI 3.14159265358979323846

int main() {
    double x[N], y[N];
    int i, j;

    for (i = 0; i < N; i++) {
        x[i] = (double)i / N * 2 * PI;
        y[i] = sin(x[i]);
    }

    printf("Enter the number of terms to be used in Fourier series approximation: ");
    scanf("%d", &j);

    double a0 = 0, a1 = 0, b1 = 0, a2 = 0, b2 = 0;

    for (i = 0; i < N; i++) {
        a0 += y[i];
        a1 += y[i] * cos(x[i]);
        b1 += y[i] * sin(x[i]);
        a2 += y[i] * cos(2 * x[i]);
        b2 += y[i] * sin(2 * x[i]);
    }

    double a, b;

    if (j == 1) {
        a = a0;
        b = 0;
    } else if (j == 2) {
        a = a0 + a1 * cos(x[0]) + b1 * sin(x[0]);
        b = a1 * sin(x[0]) - b1 * cos(x[0]);
    } else {
        a = a0 + a1 * cos(x[0]) + b1 * sin(x[0]) + a2 * cos(2 * x[0]) + b2 * sin(2 * x[0]);
        b = a1 * sin(x[0]) - b1 * cos(x[0]) + 2 * a2 * sin(2 * x[0]) - 2 * b2 * cos(2 * x[0]);
    }

    printf("Fourier series approximation of the given function is:\n");
    printf("a_0 = %lf\n", a0);
    printf("a_1 = %lf\n", a1);
    printf("b_1 = %lf\n", b1);
    printf("a_2 = %lf\n", a2);
    printf("b_2 = %lf\n", b2);
    printf("Approximation using %d terms:\n", j);
    printf("y(x) = %lf + %lf*sin(x)\n", a, b);

    return 0;
}