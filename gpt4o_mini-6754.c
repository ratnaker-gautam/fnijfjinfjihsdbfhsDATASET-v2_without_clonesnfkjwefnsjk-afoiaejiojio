//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: inquisitive
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <unistd.h>

#define G 9.81      // acceleration due to gravity (m/s^2)
#define MASS 1.0    // mass of the object (kg)
#define SPRING_CONST 10.0 // spring constant (N/m)
#define TIME_STEP 0.01 // time increment (s)
#define TOTAL_TIME 10.0 // total time of simulation (s)

typedef struct {
    double position;   // position (m)
    double velocity;   // velocity (m/s)
    double acceleration; // acceleration (m/s^2)
} Particle;

void initialize_particle(Particle *p) {
    p->position = 1.0;      // initial position (m)
    p->velocity = 0.0;      // initial velocity (m/s)
    p->acceleration = 0.0;  // initial acceleration (m/s^2)
}

double compute_force(double position) {
    return -SPRING_CONST * position; // Hooke's law: F = -kx
}

void update_particle(Particle *p) {
    p->acceleration = compute_force(p->position) / MASS; // F = ma -> a = F/m
    p->velocity += p->acceleration * TIME_STEP; // update velocity
    p->position += p->velocity * TIME_STEP; // update position
}

void print_state(double time, Particle *p) {
    printf("Time: %.2f s | Position: %.2f m | Velocity: %.2f m/s | Acceleration: %.2f m/s^2\n",
           time, p->position, p->velocity, p->acceleration);
}

int main() {
    Particle particle;
    initialize_particle(&particle);
    
    printf("Simple Harmonic Oscillator Simulation\n");
    printf("------------------------------------------------------------\n");
    
    for (double time = 0.0; time <= TOTAL_TIME; time += TIME_STEP) {
        print_state(time, &particle);
        update_particle(&particle);
        usleep(100000); // sleep for 100 milliseconds to visualize the output
    }

    printf("Simulation complete.\n");
    return 0;
}