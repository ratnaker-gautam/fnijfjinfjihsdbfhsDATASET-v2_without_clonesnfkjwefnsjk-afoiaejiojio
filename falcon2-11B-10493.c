//Falcon2-11B DATASET v1.0 Category: Physics simulation ; Style: dynamic
#include <stdio.h>
#include <math.h>

#define PI 3.14159265

// Structure to hold particle properties
typedef struct {
    double mass;
    double x;
    double v;
    double a;
} Particle;

// Function to calculate the acceleration of a particle
double calculate_acceleration(Particle *particle, double dt) {
    return -particle->mass * particle->a;
}

// Function to calculate the velocity of a particle
double calculate_velocity(Particle *particle, double dt) {
    return particle->v + particle->a * dt;
}

// Function to calculate the position of a particle
double calculate_position(Particle *particle, double dt) {
    return particle->x + particle->v * dt;
}

// Function to update particle properties
void update_particle(Particle *particle, double dt) {
    particle->x = calculate_position(particle, dt);
    particle->v = calculate_velocity(particle, dt);
    particle->a = calculate_acceleration(particle, dt);
}

// Main function
int main() {
    // Define particle properties
    double mass = 1.0;
    double x = 0.0;
    double v = 0.0;
    double a = 0.0;

    // Define time step
    double dt = 0.01;

    // Create particle structure
    Particle particle;
    particle.mass = mass;
    particle.x = x;
    particle.v = v;
    particle.a = a;

    // Loop to simulate particle motion
    for (int i = 0; i < 100; i++) {
        // Update particle properties
        update_particle(&particle, dt);

        // Print particle properties
        printf("Time: %f\n", i * dt);
        printf("Mass: %f\n", particle.mass);
        printf("Position: %f\n", particle.x);
        printf("Velocity: %f\n", particle.v);
        printf("Acceleration: %f\n\n", particle.a);
    }

    return 0;
}