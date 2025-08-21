//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h> // for sleep function

#define TIME_STEP 0.01 // Time step for simulation
#define G 6.67430e-11 // Gravitational constant
#define SOLAR_MASS 1.989e30 // Mass of the Sun

typedef struct {
    double x, y, z; // Position
    double vx, vy, vz; // Velocity
    double mass; // Mass
} body_t;

void update_position(body_t *body) {
    body->x += body->vx * TIME_STEP;
    body->y += body->vy * TIME_STEP;
    body->z += body->vz * TIME_STEP;
}

void update_velocity(body_t *b1, body_t *b2) {
    double dx = b2->x - b1->x;
    double dy = b2->y - b1->y;
    double dz = b2->z - b1->z;
    double distance = sqrt(dx * dx + dy * dy + dz * dz);
    
    if (distance == 0) return; // Avoid division by zero

    double force = G * b1->mass * b2->mass / (distance * distance);
    double ax = force * dx / (distance * b1->mass);
    double ay = force * dy / (distance * b1->mass);
    double az = force * dz / (distance * b1->mass);

    b1->vx += ax * TIME_STEP;
    b1->vy += ay * TIME_STEP;
    b1->vz += az * TIME_STEP;
}

void print_position(body_t *body) {
    printf("Position -> x: %.2e, y: %.2e, z: %.2e\n", body->x, body->y, body->z);
}

int main() {
    // Initialize bodies in the solar system
    body_t sun = {0, 0, 0, 0, 0, 0, SOLAR_MASS}; // The Sun
    body_t earth = {1.496e11, 0, 0, 0, 29780, 0, 5.972e24}; // Earth
    body_t planets[] = {earth};
    int num_planets = sizeof(planets) / sizeof(planets[0]);

    printf("Starting Solar System Simulation...\n");

    for (int step = 0; step < 10000; step++) {
        for (int i = 0; i < num_planets; i++) {
            printf("Step %d, Planet %d: ", step, i);
            print_position(&planets[i]);
            
            // Update velocities based on gravity from the Sun
            update_velocity(&planets[i], &sun);

            // Update positions based on current velocity
            update_position(&planets[i]);
        }
        
        // A short delay to simulate real-time steps
        sleep(1); 
    }

    printf("Simulation Ended.\n");

    return 0;
}