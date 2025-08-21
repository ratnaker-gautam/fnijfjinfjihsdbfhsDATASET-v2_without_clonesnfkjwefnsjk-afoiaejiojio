//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the components
#define R 1000
#define C 0.000001
#define L 0.1

// Define the time step
#define T 0.0001

// Define the number of time steps
#define N 1000

// Define the initial conditions
double vc = 0.0;   // Capacitor voltage
double vl = 0.0;   // Inductor current
double vr = 0.0;   // Resistor voltage
double vt = 0.0;   // Total voltage

// Define the functions
void update_capacitor(double vc, double vr, double vt, double dt) {
    vc += (vc - vr) * dt;
    vt += vc * dt;
}

void update_inductor(double vl, double vr, double vt, double dt) {
    vl += (vl - vr) * dt;
    vt += vl * dt;
}

void update_resistor(double vr, double vt, double dt) {
    vr += (vt - vr) * dt;
    vt += vr * dt;
}

void update_total(double vc, double vl, double vr, double dt) {
    vt += (vc - vr) * dt;
    vt += (vl - vr) * dt;
}

// Define the main function
int main() {
    int i;
    double dt = T / N;

    for (i = 0; i < N; i++) {
        update_capacitor(vc, vr, vt, dt);
        update_inductor(vl, vr, vt, dt);
        update_resistor(vr, vt, dt);
        update_total(vc, vl, vr, dt);
        printf("%d %f %f %f %f\n", i, vc, vl, vr, vt);
    }

    return 0;
}