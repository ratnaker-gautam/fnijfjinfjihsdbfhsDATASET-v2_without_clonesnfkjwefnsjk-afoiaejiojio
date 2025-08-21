//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define N 1000

int main() {
    double x[N], y[N], z[N];
    double theta, phi;
    int i, j;

    for (i = 0; i < N; i++) {
        theta = 2 * PI * i / N;
        for (j = 0; j < N; j++) {
            phi = 2 * PI * j / N;
            x[i*N+j] = sin(theta) * cos(phi);
            y[i*N+j] = sin(theta) * sin(phi);
            z[i*N+j] = cos(theta);
        }
    }

    printf("Enter the rotation angle (in degrees): ");
    scanf("%lf", &theta);

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            x[i*N+j] = x[i*N+j] * cos(theta) - y[i*N+j] * sin(theta);
            y[i*N+j] = x[i*N+j] * sin(theta) + y[i*N+j] * cos(theta);
        }
    }

    printf("Enter the scaling factor: ");
    scanf("%lf", &theta);

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            x[i*N+j] = x[i*N+j] * theta;
            y[i*N+j] = y[i*N+j] * theta;
            z[i*N+j] = z[i*N+j] * theta;
        }
    }

    printf("Enter the translation vector: ");
    scanf("%lf %lf %lf", &theta, &theta, &theta);

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            x[i*N+j] = x[i*N+j] + theta;
            y[i*N+j] = y[i*N+j] + theta;
            z[i*N+j] = z[i*N+j] + theta;
        }
    }

    return 0;
}