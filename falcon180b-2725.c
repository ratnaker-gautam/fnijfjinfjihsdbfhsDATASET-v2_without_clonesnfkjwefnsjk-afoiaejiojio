//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define constants
#define G 6.674e-11
#define PI 3.14159265358979323846

// Define structures
typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double mass;
} body;

// Define functions
void add_force(body *b, double fx, double fy, double fz) {
    b->ax += fx / b->mass;
    b->ay += fy / b->mass;
    b->az += fz / b->mass;
}

void update_velocity(body *b, double dt) {
    b->vx += b->ax * dt;
    b->vy += b->ay * dt;
    b->vz += b->az * dt;
}

void update_position(body *b, double dt) {
    b->x += b->vx * dt;
    b->y += b->vy * dt;
    b->z += b->vz * dt;
}

double distance(body *b1, body *b2) {
    double dx = b2->x - b1->x;
    double dy = b2->y - b1->y;
    double dz = b2->z - b1->z;
    return sqrt(dx*dx + dy*dy + dz*dz);
}

double force(body *b1, body *b2) {
    double dx = b2->x - b1->x;
    double dy = b2->y - b1->y;
    double dz = b2->z - b1->z;
    double r = distance(b1, b2);
    return G * b1->mass * b2->mass / (r*r);
}

// Define main function
int main() {
    // Initialize bodies
    body earth = {0, 0, 0, 0, 0, 0, 5.972e24};
    body moon = {384400, 0, 0, 0, 0, 0, 7.348e22};

    // Set time step
    double dt = 0.01;

    // Simulate
    int i;
    for(i = 0; i < 1000; i++) {
        // Calculate forces
        double fx, fy, fz;
        fx = force(&earth, &moon) * dt;
        fy = 0;
        fz = 0;
        add_force(&moon, fx, fy, fz);

        // Update velocity and position
        update_velocity(&moon, dt);
        update_position(&moon, dt);
    }

    // Print results
    printf("Moon's final position: (%lf, %lf, %lf)\n", moon.x, moon.y, moon.z);

    return 0;
}