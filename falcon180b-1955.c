//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define G 6.674e-11
#define PI 3.14159265358979323846

// Function to calculate force between two objects
double force(double m1, double m2, double r) {
    return G * m1 * m2 / pow(r, 2);
}

// Function to calculate acceleration due to gravity
double gravity(double m1, double m2, double r) {
    return force(m1, m2, r) / m1;
}

// Function to calculate velocity
double velocity(double v0, double a, double t) {
    return v0 + a * t;
}

// Function to calculate position
double position(double v0, double a, double t) {
    return (v0 * t) + (0.5 * a * pow(t, 2));
}

// Function to calculate time of flight
double time_of_flight(double v0, double a, double r) {
    return (2 * r) / sqrt(v0 * v0 + 2 * a * r);
}

// Function to calculate maximum height
double max_height(double v0, double a, double r) {
    return (v0 * v0) / (2 * a * r);
}

// Function to calculate trajectory
void trajectory(double m1, double v0, double a, double r) {
    double t = 0;
    double v = v0;
    double h = 0;
    double x = 0;
    double y = 0;

    while (h < r) {
        printf("%.2f %.2f %.2f %.2f\n", t, v, h, x);
        t += 0.1;
        v = velocity(v0, a, t);
        h = position(v0, a, t) - r;
        x = position(v0, a, t);
        y = h;
    }
}

int main() {
    srand(time(NULL));
    double m1 = rand() % 1000000 + 1;
    double m2 = rand() % 1000000 + 1;
    double r = rand() % 1000000 + 1;
    double v0 = rand() % 1000000 + 1;
    double a = gravity(m1, m2, r);
    double t = time_of_flight(v0, a, r);
    printf("Mass of object 1: %.2f kg\n", m1);
    printf("Mass of object 2: %.2f kg\n", m2);
    printf("Distance between objects: %.2f m\n", r);
    printf("Gravitational force between objects: %.2f N\n", force(m1, m2, r));
    printf("Acceleration due to gravity: %.2f m/s^2\n", gravity(m1, m2, r));
    printf("Initial velocity: %.2f m/s\n", v0);
    printf("Acceleration: %.2f m/s^2\n", a);
    printf("Time of flight: %.2f s\n", t);
    printf("Maximum height: %.2f m\n", max_height(v0, a, r));
    printf("Trajectory:\n");
    trajectory(m1, v0, a, r);
    return 0;
}