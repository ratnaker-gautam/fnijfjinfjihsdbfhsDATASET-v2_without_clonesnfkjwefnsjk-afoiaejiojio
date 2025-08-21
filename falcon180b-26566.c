//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846

// Define the circuit parameters
#define R1 1000
#define R2 2000
#define C1 0.000001
#define V1 5.0
#define V2 0.0

double calc_resistance(double r1, double r2) {
    return (r1 + r2) / (r1 * r2);
}

double calc_capacitance(double c1, double c2) {
    return c1 + c2;
}

double calc_current(double v1, double v2, double r) {
    return (v1 - v2) / r;
}

double calc_voltage(double v1, double v2, double r, double c) {
    return (v1 - v2) * c / (r * c) + v1;
}

int main() {
    double r1 = R1;
    double r2 = R2;
    double c1 = C1;
    double v1 = V1;
    double v2 = V2;
    double t = 0.0;
    double dt = 0.0001;
    double r = calc_resistance(r1, r2);
    double c = calc_capacitance(c1, 0.0);
    double i = calc_current(v1, v2, r);
    double v = calc_voltage(v1, v2, r, c);

    while (t < 0.1) {
        t += dt;
        v = calc_voltage(v1, v2, r, c);
        printf("%f\n", v);
    }

    return 0;
}