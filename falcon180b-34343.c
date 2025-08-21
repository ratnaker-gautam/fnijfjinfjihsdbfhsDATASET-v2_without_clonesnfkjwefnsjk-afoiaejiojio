//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: funny
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <complex.h>

#define PI 3.14159265358979323846

void fft(double *x, int n) {
    int i, j, k;
    double t, w;
    double *even = malloc(n * sizeof(double));
    double *odd = malloc(n * sizeof(double));
    double *temp = malloc(n * sizeof(double));

    for (i = 0; i < n; i++) {
        even[i] = x[2 * i];
        odd[i] = x[2 * i + 1];
    }

    for (k = 1; k <= n; k *= 2) {
        for (j = 0; j < n; j += 2 * k) {
            for (i = 0; i < k; i++) {
                t = cos(PI / k * i);
                w = cos(2 * PI / k * i);
                temp[j] = even[j] + t * odd[j + k / 2];
                temp[j + k / 2] = even[j + k / 2] - t * odd[j];
                even[j] = even[j + k / 2];
                even[j + k / 2] = temp[j + k / 2];
                odd[j] = odd[j + k / 2] + w * temp[j];
                odd[j + k / 2] = odd[j + k / 2] - w * temp[j + k / 2];
            }
        }
    }

    for (i = 0; i < n; i++) {
        x[i] = even[i];
    }

    free(temp);
    free(even);
    free(odd);
}

int main() {
    int n;
    double *x;
    int i;

    printf("Enter the length of the signal: ");
    scanf("%d", &n);

    x = malloc(n * sizeof(double));

    printf("Enter the signal: ");
    for (i = 0; i < n; i++) {
        scanf("%lf", &x[i]);
    }

    fft(x, n);

    printf("The frequency domain representation of the signal is:\n");
    for (i = 0; i < n; i++) {
        printf("%lf ", x[i]);
    }

    free(x);

    return 0;
}