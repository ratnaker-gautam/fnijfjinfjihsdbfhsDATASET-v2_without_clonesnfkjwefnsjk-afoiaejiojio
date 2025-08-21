//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    int i, j, k, n;
    double x[100], y[100], h[100], a[100], b[100];

    // Initialize arrays
    for(i=0; i<100; i++) {
        x[i] = i;
        y[i] = sin(x[i]);
    }

    // Calculate coefficients
    for(i=0; i<100; i++) {
        for(j=0; j<100; j++) {
            if(i==j) {
                a[i] = 1;
            }
            else {
                a[i] = 0;
            }
        }
        for(k=0; k<100; k++) {
            h[k] = 0;
            for(j=0; j<100; j++) {
                h[k] += a[j] * y[k-j];
            }
        }
        for(j=0; j<100; j++) {
            b[j] = h[j];
        }
        for(k=0; k<100; k++) {
            for(j=0; j<100; j++) {
                a[j] += h[k] * b[j-k];
            }
        }
    }

    // Print coefficients
    for(i=0; i<100; i++) {
        printf("a[%d] = %lf\n", i, a[i]);
    }

    // Calculate filter output
    for(i=0; i<100; i++) {
        y[i] = 0;
        for(j=0; j<100; j++) {
            y[i] += a[j] * x[i-j];
        }
    }

    // Print filter output
    for(i=0; i<100; i++) {
        printf("y[%d] = %lf\n", i, y[i]);
    }

    return 0;
}