//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define N 1024

void fft(double x[], int n) {
    int i, j, k, m, l;
    double w, wk, wr, theta;
    double even[n/2], odd[n/2];

    for(i=0; i<n; i++) {
        even[i] = x[i];
    }

    for(i=0; i<n/2; i++) {
        odd[i] = 0;
    }

    for(i=0; i<n/2; i++) {
        for(j=0; j<n; j++) {
            if(j%2 == 0) {
                w = cos(2*M_PI*i*j/n);
                even[j] += w*odd[i];
            } else {
                w = sin(2*M_PI*i*j/n);
                odd[i] += w*even[j];
            }
        }
    }

    for(i=0; i<n/2; i++) {
        x[i] = even[i];
        x[i+n/2] = odd[i];
    }
}

int main() {
    int i, n;
    double x[N];

    printf("Enter the number of samples: ");
    scanf("%d", &n);

    printf("Enter the samples:\n");
    for(i=0; i<n; i++) {
        scanf("%lf", &x[i]);
    }

    fft(x, n);

    printf("The frequency domain representation is:\n");
    for(i=0; i<n; i++) {
        printf("%lf + %lfi\n", creal(x[i]), cimag(x[i]));
    }

    return 0;
}