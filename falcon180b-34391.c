//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024

void FFT(double x[], int n, int isign)
{
    int i, j, k, l, m, mmax, istart, istep;
    double wtemp, wr, wpr, wpi, wi, theta;
    double *v = (double*)malloc(sizeof(double) * N);

    istart = 0;
    istep = 1;

    for (l = 1; l < n; l += 2) {
        theta = (double)l * M_PI / n;
        wtemp = cos(theta);
        wpr = -2.0 * wtemp * wtemp;
        wpi = sin(theta);
        for (m = 0; m < l; m++) {
            i = istart + m;
            j = istart + l - m;
            v[m] = x[i] + x[j];
            v[l - m] = x[i] - x[j];
        }
        for (m = 0; m < l; m++) {
            i = istart + m;
            x[i] = v[m];
        }
        for (m = 0; m < l / 2; m++) {
            i = istart + m;
            j = istart + l - m - 1;
            x[i] += wpr * v[m] + wpi * v[l - m - 1];
            x[j] -= wpr * v[m] - wpi * v[l - m - 1];
        }
    }
}

int main()
{
    double x[N], y[N];
    int i, n;

    for (i = 0; i < N; i++) {
        x[i] = 0.0;
        y[i] = 0.0;
    }

    printf("Enter the number of samples: ");
    scanf("%d", &n);

    printf("Enter the signal values: ");
    for (i = 0; i < n; i++) {
        scanf("%lf", &x[i]);
    }

    FFT(x, n, -1);

    printf("Frequency domain representation: ");
    for (i = 0; i < n; i++) {
        printf("%lf ", x[i]);
    }

    return 0;
}