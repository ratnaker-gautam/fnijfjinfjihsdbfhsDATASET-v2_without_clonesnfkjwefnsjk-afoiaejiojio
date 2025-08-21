//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define PI 3.14159265359
#define TIME_STEP 0.01
#define TOTAL_TIME 10.0
#define SPRING_CONSTANT 10.0  // N/m
#define MASS 1.0              // kg
#define INITIAL_DISPLACEMENT 1.0 // m

typedef struct {
    double position;
    double velocity;
    double acceleration;
    double time;
} Mass;

void initialize(Mass *m) {
    m->position = INITIAL_DISPLACEMENT; // Starting position
    m->velocity = 0.0;                   // Starting velocity
    m->acceleration = -SPRING_CONSTANT / MASS * m->position; // Hooke's law
    m->time = 0.0;                       // Start time
}

void update(Mass *m) {
    // Update position, velocity, and acceleration using simple Verlet integration
    m->position += m->velocity * TIME_STEP + 0.5 * m->acceleration * TIME_STEP * TIME_STEP;
    // Recalculate acceleration based on the new position
    m->acceleration = -SPRING_CONSTANT / MASS * m->position;
    m->velocity += 0.5 * (m->acceleration + (-SPRING_CONSTANT / MASS * m->position)) * TIME_STEP;
    m->time += TIME_STEP;
}

double calculate_kinetic_energy(Mass *m) {
    return 0.5 * MASS * m->velocity * m->velocity;
}

double calculate_potential_energy(Mass *m) {
    return 0.5 * SPRING_CONSTANT * m->position * m->position;
}

int main() {
    Mass oscillator;
    initialize(&oscillator);
    
    FILE *file = fopen("oscillator.dat", "w");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    fprintf(file, "# Time(s)\tPosition(m)\tVelocity(m/s)\tKinetic Energy(J)\tPotential Energy(J)\n");

    while (oscillator.time <= TOTAL_TIME) {
        double kinetic_energy = calculate_kinetic_energy(&oscillator);
        double potential_energy = calculate_potential_energy(&oscillator);
        fprintf(file, "%.2f\t%.4f\t%.4f\t%.4f\t%.4f\n", 
                oscillator.time, 
                oscillator.position, 
                oscillator.velocity, 
                kinetic_energy, 
                potential_energy);
        
        update(&oscillator);
        // Sleep for a short while to simulate real-time visualization (optional)
        usleep(100000);
    }

    fclose(file);
    printf("Simulation complete! Data written to 'oscillator.dat'.\n");
    return EXIT_SUCCESS;
}