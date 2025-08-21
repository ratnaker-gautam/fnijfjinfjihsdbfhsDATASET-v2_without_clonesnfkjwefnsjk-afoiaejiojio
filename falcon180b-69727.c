//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define N 1000000
#define PI 3.14159265358979323846

double x[N], y[N], z[N];
double sum = 0.0;

void init() {
    int i;
    for (i = 0; i < N; i++) {
        x[i] = rand() % 1000;
        y[i] = rand() % 1000;
        z[i] = rand() % 1000;
    }
}

void dot_product(double a[], double b[], double c[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        c[i] = a[i] * b[i];
    }
}

void cross_product(double a[], double b[], double c[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        c[i] = a[i + 1] * b[i] - a[i] * b[i + 1];
    }
}

void calculate_distance(double x[], double y[], double z[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        double d = sqrt(x[i] * x[i] + y[i] * y[i] + z[i] * z[i]);
        sum += d;
    }
}

int main() {
    int i;
    double start, end;

    init();

    start = clock();
    calculate_distance(x, y, z, N);
    end = clock();

    printf("Distance covered by %d points: %lf\n", N, sum);
    printf("Time taken: %lf seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

    return 0;
}