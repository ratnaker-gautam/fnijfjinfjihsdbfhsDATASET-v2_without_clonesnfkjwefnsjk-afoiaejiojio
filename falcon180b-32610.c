//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define SIZE 1000
#define GRAVITY 9.8
#define DT 0.01

int main() {
    int i, j;
    double x[SIZE], v[SIZE], f[SIZE];
    double dt = DT, t = 0.0;

    // Initialize particles
    for (i = 0; i < SIZE; i++) {
        x[i] = (double)i / (SIZE - 1) * 2.0 - 1.0;
        v[i] = 0.0;
    }

    // Simulate
    while (1) {
        for (i = 0; i < SIZE - 1; i++) {
            f[i] = GRAVITY;
        }
        for (i = 1; i < SIZE - 1; i++) {
            f[i] -= 0.5 * (x[i+1] - 2.0 * x[i] + x[i-1]) * DT * DT;
        }
        for (i = 0; i < SIZE; i++) {
            v[i] += f[i] * DT;
            x[i] += v[i] * DT;
            if (x[i] > 1.0) {
                x[i] = 2.0 - x[i];
                v[i] = -v[i];
            } else if (x[i] < -1.0) {
                x[i] = -2.0 + x[i];
                v[i] = -v[i];
            }
        }
        t += dt;
        if (t >= 10.0) break;
    }

    // Output results
    for (i = 0; i < SIZE; i++) {
        printf("%lf %lf\n", x[i], v[i]);
    }

    return 0;
}