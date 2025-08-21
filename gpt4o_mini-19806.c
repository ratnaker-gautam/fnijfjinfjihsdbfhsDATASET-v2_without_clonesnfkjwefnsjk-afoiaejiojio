//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <math.h>

// Constants
#define G 9.81         // Acceleration due to gravity (m/s^2)
#define TIME_STEP 0.1  // Time step for the simulation (s)

// Structure for a particle
typedef struct {
    double mass;           // Mass of the particle (kg)
    double position[3];    // Current position (x, y, z)
    double velocity[3];    // Current velocity (vx, vy, vz)
    double acceleration[3]; // Current acceleration (ax, ay, az)
} Particle;

// Function to update the particle's position and velocity
void update_particle(Particle *particle, double time) {
    // Update velocity based on acceleration
    for (int i = 0; i < 3; i++) {
        particle->velocity[i] += particle->acceleration[i] * time;
    }

    // Update position based on velocity
    for (int i = 0; i < 3; i++) {
        particle->position[i] += particle->velocity[i] * time;
    }
}

// Function to apply forces to the particle
void apply_gravity(Particle *particle) {
    particle->acceleration[1] = -G; // Only the y-component is affected
}

// Function to print particle details
void print_particle(const Particle *particle, double t) {
    printf("Time: %.2f s, Mass: %.2f kg, Position: (%.2f, %.2f, %.2f), Velocity: (%.2f, %.2f, %.2f)\n",
           t, particle->mass,
           particle->position[0], particle->position[1], particle->position[2],
           particle->velocity[0], particle->velocity[1], particle->velocity[2]);
}

// Main simulation function
void simulate_particle() {
    // Initializing the particle with information reminiscent of some recent nocturnal adventures
    Particle particle = {
        .mass = 1.0, // Mass of the particle (1 kg)
        .position = {0.0, 10.0, 0.0}, // Starting at a height of 10 meters
        .velocity = {0.0, 0.0, 0.0}, // Initially at rest
        .acceleration = {0.0, 0.0, 0.0}, // No initial acceleration
    };

    double total_time = 5.0; // Total simulation time
    int steps = (int)(total_time / TIME_STEP); // Number of simulation steps

    // Simulating the motion
    for (int i = 0; i <= steps; i++) {
        double t = i * TIME_STEP; // Current time

        // Apply forces to the particle
        apply_gravity(&particle);

        // Update particle based on forces
        update_particle(&particle, TIME_STEP);

        // Print the particle's current state
        print_particle(&particle, t);
    }
}

// A grand discovery awaits within the world of Physics
int main() {
    printf("A performance of Physics unraveling before our very eyes!\n");
    printf("Let us embark on a simulation of a simple falling particle...\n");
    
    // Start the simulation
    simulate_particle();

    printf("The adventure persist until it meets the ground.\n");
    return 0;
}