//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant

// Function to calculate the force between two bodies
double force(double m1, double m2, double r) {
    return G * m1 * m2 / pow(r, 2);
}

// Function to update the positions and velocities of the bodies
void update(double *pos, double *vel, double dt, double *acc) {
    for (int i = 0; i < 3; i++) {
        vel[i] += acc[i] * dt;
        pos[i] += vel[i] * dt;
    }
}

// Function to calculate the acceleration due to gravity for each body
void gravity(double *pos1, double *pos2, double *acc1, double *acc2) {
    double r[3];
    for (int i = 0; i < 3; i++) {
        r[i] = pos2[i] - pos1[i];
    }
    double r_mag = sqrt(pow(r[0], 2) + pow(r[1], 2) + pow(r[2], 2));
    for (int i = 0; i < 3; i++) {
        acc1[i] = force(1, 1, r_mag) * r[i] / r_mag;
        acc2[i] = -acc1[i];
    }
}

int main() {
    double pos1[3] = {0, 0, 0}; // Position of the first body
    double vel1[3] = {0, 0, 0}; // Velocity of the first body
    double acc1[3] = {0, 0, 0}; // Acceleration of the first body
    double pos2[3] = {1, 0, 0}; // Position of the second body
    double vel2[3] = {0, 0, 0}; // Velocity of the second body
    double acc2[3] = {0, 0, 0}; // Acceleration of the second body
    double dt = 0.01; // Time step

    while (1) {
        gravity(pos1, pos2, acc1, acc2);
        update(pos1, vel1, dt, acc1);
        update(pos2, vel2, dt, acc2);
        printf("Position of the first body: (%lf, %lf, %lf)\n", pos1[0], pos1[1], pos1[2]);
        printf("Velocity of the first body: (%lf, %lf, %lf)\n", vel1[0], vel1[1], vel1[2]);
        printf("Acceleration of the first body: (%lf, %lf, %lf)\n", acc1[0], acc1[1], acc1[2]);
        printf("Position of the second body: (%lf, %lf, %lf)\n", pos2[0], pos2[1], pos2[2]);
        printf("Velocity of the second body: (%lf, %lf, %lf)\n", vel2[0], vel2[1], vel2[2]);
        printf("Acceleration of the second body: (%lf, %lf, %lf)\n", acc2[0], acc2[1], acc2[2]);
        printf("\n");
    }

    return 0;
}