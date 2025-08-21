//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1000
#define M 1000
#define PI 3.14159

int main() {
    int i, j;
    double x[N], y[M], z[N];
    FILE *fp1, *fp2, *fp3;

    // Generate two signals
    for (i = 0; i < N; i++) {
        x[i] = sin(2 * PI * i / N);
    }

    for (i = 0; i < M; i++) {
        y[i] = sin(2 * PI * i / M);
    }

    // Open input and output files
    fp1 = fopen("input1.txt", "w");
    fp2 = fopen("input2.txt", "w");
    fp3 = fopen("output.txt", "w");

    // Write input signals to files
    for (i = 0; i < N; i++) {
        fprintf(fp1, "%f\n", x[i]);
    }

    for (i = 0; i < M; i++) {
        fprintf(fp2, "%f\n", y[i]);
    }

    // Perform convolution
    for (i = 0; i < N + M - 1; i++) {
        z[i] = 0;
        for (j = 0; j < M - i; j++) {
            z[i] += x[j] * y[i - j];
        }
    }

    // Write output signal to file
    for (i = 0; i < N + M - 1; i++) {
        fprintf(fp3, "%f\n", z[i]);
    }

    // Close files
    fclose(fp1);
    fclose(fp2);
    fclose(fp3);

    return 0;
}