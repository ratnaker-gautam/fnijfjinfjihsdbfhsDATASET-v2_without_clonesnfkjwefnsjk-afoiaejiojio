//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

int main() {

    int n;
    printf("Enter the length of the signal: ");
    scanf("%d", &n);

    float x[n];
    printf("Enter the signal values: ");
    for (int i = 0; i < n; i++) {
        scanf("%f", &x[i]);
    }

    float y[n];
    for (int i = 0; i < n; i++) {
        y[i] = 0;
    }

    float h[n];
    for (int i = 0; i < n; i++) {
        h[i] = 1;
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (j == i) {
                h[j] = 0;
            } else if (j == i - 1) {
                h[j] = 3;
            } else if (j == i + 1) {
                h[j] = -6;
            } else {
                h[j] = 0;
            }
        }
        for (int k = 0; k < n; k++) {
            y[k] += h[k] * x[i];
        }
    }

    printf("The convolved signal is: ");
    for (int i = 0; i < n; i++) {
        printf("%f ", y[i]);
    }

    return 0;
}