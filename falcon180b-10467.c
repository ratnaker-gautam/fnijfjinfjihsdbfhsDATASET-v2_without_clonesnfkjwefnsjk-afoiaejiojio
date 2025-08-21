//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define PI 3.14159265358979323846

void fft(int n, double x[], double y[], int isign) {
    int i, j, k, l, m, n2, n4, n8;
    double theta, w, wpi, wr, wpr, vi, vp;

    n2 = n / 2;
    n4 = n / 4;
    n8 = n / 8;

    theta = PI / n;
    w = cos(theta);
    wpr = -1.0 * sin(theta);

    for (i = 0; i < n; i++) {
        y[i] = x[i];
    }

    for (m = 1; m < n; m *= 2) {
        for (i = 0; i < n; i += m * 2) {
            for (j = 0; j < m; j++) {
                l = i + j;
                vi = y[l];
                vp = y[l + m];
                y[l] = vi + vp;
                y[l + m] = vi - vp;
            }
        }
        for (i = 0; i < n; i += m * 2) {
            for (j = 0; j < m / 2; j++) {
                l = i + j;
                theta = (j * theta);
                w = cos(theta);
                wr = wpr * w;
                vi = y[l];
                vp = y[l + m / 2];
                y[l] = vi + vp * wr;
                y[l + m / 2] = vi - vp * wr;
            }
        }
    }

    if (isign == -1) {
        for (i = 0; i < n; i++) {
            y[i] /= n;
        }
    }
}

int main() {
    int n, i;
    double x[100], y[100];

    printf("Enter the number of samples: ");
    scanf("%d", &n);

    printf("Enter the signal values: ");
    for (i = 0; i < n; i++) {
        scanf("%lf", &x[i]);
    }

    fft(n, x, y, -1);

    printf("The frequency spectrum is:\n");
    for (i = 0; i < n; i++) {
        printf("%lf ", y[i]);
    }

    return 0;
}