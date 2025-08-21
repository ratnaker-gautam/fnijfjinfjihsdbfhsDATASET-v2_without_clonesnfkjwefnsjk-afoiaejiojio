//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 1024
#define PI 3.14159265358979323846
#define TWOPI 6.28318530717958647693

void DFT(double x[], int n, int isign) {
    int i, k, m, j;
    double w, wk, wr, theta, t;
    double *v;
    v = (double*)malloc((n/2)*sizeof(double));
    for (i=0; i<n/2; i++) {
        v[i] = 0.0;
    }
    for (i=0; i<n; i++) {
        theta = 2.0*PI*i/n;
        w = cos(theta);
        wk = cos(2.0*PI*k/n);
        wr = cos(2.0*PI*i/n);
        v[k] += x[i]*wk;
    }
    for (i=0; i<n; i++) {
        x[i] = 0.0;
        for (k=0; k<n/2; k++) {
            x[i] += v[k]*cos(2.0*PI*k*i/n);
        }
    }
    free(v);
}

int main() {
    int i, n;
    double x[N], y[N];
    printf("Enter the number of samples (less than %d): ", N);
    scanf("%d", &n);
    printf("Enter the samples:\n");
    for (i=0; i<n; i++) {
        scanf("%lf", &x[i]);
    }
    DFT(x, n, 1);
    printf("The frequency domain representation of the signal is:\n");
    for (i=0; i<n/2; i++) {
        y[i] = x[i]*sqrt(n);
        printf("%lf + %lfi\n", creal(y[i]), cimag(y[i]));
    }
    return 0;
}