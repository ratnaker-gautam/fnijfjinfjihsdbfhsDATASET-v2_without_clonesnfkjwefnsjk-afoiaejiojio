//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant

typedef struct {
    float x;
    float y;
    float z;
    float mass;
} Planet;

void calculate_acceleration(Planet *p1, Planet *p2, float *ax, float *ay, float *az) {
    float dx = p2->x - p1->x;
    float dy = p2->y - p1->y;
    float dz = p2->z - p1->z;
    float r = sqrt(dx * dx + dy * dy + dz * dz);
    float r_3 = pow(r, 3);
    *ax = -G * p2->mass * dx / r_3;
    *ay = -G * p2->mass * dy / r_3;
    *az = -G * p2->mass * dz / r_3;
}

int main() {
    // Initialize the planets
    Planet p1 = {0.0, 0.0, 0.0, 1.0}; // Earth
    Planet p2 = {1.0, 0.0, 0.0, 0.1}; // Moon

    // Initialize the time step
    float dt = 1.0;

    // Run the simulation
    for (int i = 0; i < 1000; i++) {
        // Calculate the acceleration of p1 due to p2
        float ax1, ay1, az1;
        calculate_acceleration(&p1, &p2, &ax1, &ay1, &az1);

        // Calculate the acceleration of p2 due to p1
        float ax2, ay2, az2;
        calculate_acceleration(&p2, &p1, &ax2, &ay2, &az2);

        // Update the velocities of p1 and p2
        p1.x += ax1 * dt;
        p1.y += ay1 * dt;
        p1.z += az1 * dt;
        p2.x += ax2 * dt;
        p2.y += ay2 * dt;
        p2.z += az2 * dt;

        // Print the positions of p1 and p2
        printf("p1: (%f, %f, %f)\n", p1.x, p1.y, p1.z);
        printf("p2: (%f, %f, %f)\n", p2.x, p2.y, p2.z);
    }

    return 0;
}