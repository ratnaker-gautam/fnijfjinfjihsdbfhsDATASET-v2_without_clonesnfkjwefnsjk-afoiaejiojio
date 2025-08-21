//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational Constant

// Function to calculate gravitational force
double calc_grav_force(double m1, double m2, double d) {
    return G * m1 * m2 / pow(d, 2);
}

// Function to calculate velocity
double calc_vel(double v0, double a, double t) {
    return v0 + a * t;
}

// Function to calculate position
double calc_pos(double v0, double a, double t) {
    return v0 * t + 0.5 * a * pow(t, 2);
}

// Function to calculate acceleration due to gravity
double calc_accel(double m1, double m2, double d) {
    return G * m1 * m2 / pow(d, 3);
}

int main() {
    double m1, m2, d, t, v0, a, f;
    printf("Enter mass of first object: ");
    scanf("%lf", &m1);
    printf("Enter mass of second object: ");
    scanf("%lf", &m2);
    printf("Enter distance between objects: ");
    scanf("%lf", &d);

    // Calculate initial velocity and acceleration
    v0 = 0;
    a = calc_grav_force(m1, m2, d) / m1;

    // Calculate position and velocity over time
    for (t = 0; t <= 10; t += 0.1) {
        printf("t = %lf\n", t);
        printf("v = %lf\n", calc_vel(v0, a, t));
        printf("p = %lf\n\n", calc_pos(v0, a, t));
    }

    // Calculate force between objects
    f = calc_grav_force(m1, m2, d);
    printf("Force between objects: %lf\n", f);

    return 0;
}