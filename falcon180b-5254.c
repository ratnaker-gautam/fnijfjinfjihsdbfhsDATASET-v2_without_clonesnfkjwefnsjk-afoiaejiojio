//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define N 1000 //Number of samples

int main() {

    //Generate signal
    double x[N];
    for (int i = 0; i < N; i++) {
        x[i] = sin(2*PI*i/N);
    }

    //Apply window function
    double w[N];
    for (int i = 0; i < N; i++) {
        w[i] = 0.5*(1-cos(2*PI*i/N));
    }
    for (int i = 0; i < N; i++) {
        x[i] *= w[i];
    }

    //Compute FFT
    double X[N/2+1];
    for (int i = 0; i < N/2; i++) {
        double sum = 0;
        for (int j = 0; j < N; j++) {
            sum += x[j]*cos(2*PI*i*j/N);
        }
        X[i] = sum;
    }
    X[N/2] = 0;
    for (int i = 0; i < N/2; i++) {
        X[N/2+i] = X[i];
    }

    //Compute power spectrum
    double P[N/2];
    for (int i = 0; i < N/2; i++) {
        P[i] = X[i]*conj(X[i]);
    }

    //Print results
    printf("Original signal:\n");
    for (int i = 0; i < N; i++) {
        printf("%f ", x[i]);
    }
    printf("\n");

    printf("Windowed signal:\n");
    for (int i = 0; i < N; i++) {
        printf("%f ", x[i]);
    }
    printf("\n");

    printf("FFT:\n");
    for (int i = 0; i < N/2+1; i++) {
        printf("%f ", X[i]);
    }
    printf("\n");

    printf("Power spectrum:\n");
    for (int i = 0; i < N/2; i++) {
        printf("%f ", P[i]);
    }
    printf("\n");

    return 0;
}