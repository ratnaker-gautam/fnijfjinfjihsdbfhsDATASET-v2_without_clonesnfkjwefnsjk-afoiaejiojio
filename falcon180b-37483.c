//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 256
#define PI 3.14159265358979323846

void fft(double x[], int n) {
    int i, j, k;
    double w, tr, ti, ur, ui, temp;
    double *even = (double*) malloc(sizeof(double) * n/2);
    double *odd = (double*) malloc(sizeof(double) * n/2);

    for (i = 0; i < n/2; i++) {
        even[i] = x[2*i];
        odd[i] = x[2*i+1];
    }

    for (i = 0; i < n/2; i++) {
        for (j = 0; j < n/2; j++) {
            tr = cos(2*PI*i*j/n);
            ti = sin(2*PI*i*j/n);
            ur = tr*even[j] - ti*odd[j];
            ui = tr*odd[j] + ti*even[j];
            even[j] = ur;
            odd[j] = ui;
        }
    }

    for (i = 0; i < n/2; i++) {
        x[2*i] = even[i];
        x[2*i+1] = odd[i];
    }

    free(even);
    free(odd);
}

int main() {
    int i;
    double x[N];

    for (i = 0; i < N; i++) {
        x[i] = sin(2*PI*i/N);
    }

    fft(x, N);

    for (i = 0; i < N; i++) {
        printf("%f ", x[i]);
    }

    return 0;
}