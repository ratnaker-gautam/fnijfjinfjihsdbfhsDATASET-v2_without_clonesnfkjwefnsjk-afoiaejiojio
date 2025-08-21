//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: inquisitive
#include <stdio.h>
#include <math.h>

#define G 6.67430e-11 // Gravitational constant
#define M 0.1         // Mass of the pendulum bob
#define L 1.0         // Length of the pendulum
#define THETA_0 30.0  // Initial angle in degrees

typedef struct {
    double x; // position
    double v; // velocity
    double theta; // angle in radians
    double dtheta; // angle change in radians
} Particle;

Particle pendulum;

void update_position() {
    pendulum.x = L * sin(pendulum.theta);
    pendulum.v = -L * pendulum.dtheta * sqrt(M / (2 * G));
}

void update_angle() {
    pendulum.dtheta = (2 * M * G / L) * sin(pendulum.theta) + pendulum.dtheta;
    pendulum.theta += pendulum.dtheta;
}

void euler_step() {
    double dt = 0.001; // time step

    update_angle();
    pendulum.dtheta *= dt;
    pendulum.theta *= dt;

    update_position();
    pendulum.x *= dt;
    pendulum.v *= dt;
}

int main() {
    double time = 0.0;
    int steps = 100000;

    pendulum.theta = THETA_0 * M_PI / 180;
    pendulum.dtheta = 0.0;

    printf("Time\tX\tY\tTheta\n");

    for (int i = 0; i < steps; i++) {
        euler_step();
        double y = pendulum.x;

        printf("%.6f\t%.6f\t%.6f\t%.6f\n", time, pendulum.x, y, pendulum.theta * 180 / M_PI);
        time += 0.001;
    }

    return 0;
}