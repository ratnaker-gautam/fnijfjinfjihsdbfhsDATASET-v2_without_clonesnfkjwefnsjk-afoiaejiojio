//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.674e-11 // gravitational constant

// function for calculating the distance between two points
double distance(double x1, double y1, double x2, double y2) {
    return sqrt(pow(x2-x1, 2) + pow(y2-y1, 2));
}

// function for calculating the force between two objects
double force(double m1, double m2, double d) {
    return G*m1*m2/pow(d, 2);
}

// function for updating the position and velocity of an object
void update(double* x, double* v, double a, double dt) {
    *x += *v*dt + 0.5*a*pow(dt, 2);
    *v += a*dt;
}

// function for simulating the motion of objects
void simulate(double* x1, double* v1, double m1, double* x2, double* v2, double m2, double dt) {
    // calculate the distance between the two objects
    double d = distance(*x1, *v1, *x2, *v2);

    // calculate the force between the two objects
    double F = force(m1, m2, d);

    // calculate the acceleration of the first object
    double a1 = F/m1;

    // calculate the acceleration of the second object
    double a2 = -F/m2;

    // update the position and velocity of the first object
    update(x1, v1, a1, dt);

    // update the position and velocity of the second object
    update(x2, v2, a2, dt);
}

int main() {
    // initialize the positions and velocities of the objects
    double x1 = 0, y1 = 0, vx1 = 1, vy1 = 0;
    double x2 = 10, y2 = 0, vx2 = -1, vy2 = 0;

    // initialize the masses of the objects
    double m1 = 1, m2 = 2;

    // initialize the time step
    double dt = 0.01;

    // simulate the motion of the objects for 10 seconds
    for (int i = 0; i < 1000; i++) {
        simulate(&x1, &vx1, m1, &x2, &vx2, m2, dt);

        // print the positions of the objects
        printf("t = %f, x1 = %f, y1 = %f, x2 = %f, y2 = %f\n", i*dt, x1, 0, x2, 0);
    }

    return 0;
}