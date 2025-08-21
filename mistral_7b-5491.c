//MISTRAL-7B DATASET v1.0 Category: Geometric algorithms ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define N 100000

double mean(double *arr, int size) {
    double sum = 0;
    int i;
    for (i = 0; i < size; i++) sum += arr[i];
    return sum / size;
}

double variance(double *arr, int size) {
    double m = mean(arr, size);
    double sum = 0;
    int i;
    for (i = 0; i < size; i++) sum += pow(arr[i] - m, 2);
    return sum / (size - 1);
}

void generate_points(double *x, double *y, int size) {
    int i;
    srand(time(NULL));
    for (i = 0; i < size; i++) {
        x[i] = (double)rand() / RAND_MAX * 10;
        y[i] = sqrt(pow(10, 2 - ((double)rand() / RAND_MAX * 2)));
    }
}

int main() {
    double x[N], y[N];
    double mx, my, mr;
    int i;

    generate_points(x, y, N);

    mx = mean(x, N);
    my = mean(y, N);
    mr = variance(x, N);

    printf("Mean of x: %f, Mean of y: %f, Variance of x: %f\n", mx, my, mr);

    for (i = 0; i < N; i++) {
        printf("Point %d: (%f, %f)\n", i + 1, x[i], y[i]);
    }

    return 0;
}