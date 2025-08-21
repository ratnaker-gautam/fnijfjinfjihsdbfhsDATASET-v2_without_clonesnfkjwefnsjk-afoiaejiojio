//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1000000
#define PI 3.14159265358979323846

double x[N], y[N], z[N];
int n = N;

void init() {
    for (int i = 0; i < n; i++) {
        x[i] = rand() % 100;
        y[i] = rand() % 100;
        z[i] = rand() % 100;
    }
}

void sort() {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (x[j] + y[j] + z[j] > x[j + 1] + y[j + 1] + z[j + 1]) {
                double temp = x[j];
                x[j] = x[j + 1];
                x[j + 1] = temp;

                temp = y[j];
                y[j] = y[j + 1];
                y[j + 1] = temp;

                temp = z[j];
                z[j] = z[j + 1];
                z[j + 1] = temp;
            }
        }
    }
}

void calc_distance() {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            double dx = x[j] - x[j + 1];
            double dy = y[j] - y[j + 1];
            double dz = z[j] - z[j + 1];
            double dist = sqrt(dx * dx + dy * dy + dz * dz);

            printf("Distance between (%d, %d, %d) and (%d, %d, %d) is %.6f\n", x[j], y[j], z[j], x[j + 1], y[j + 1], z[j + 1], dist);
        }
    }
}

int main() {
    init();
    sort();
    calc_distance();

    return 0;
}