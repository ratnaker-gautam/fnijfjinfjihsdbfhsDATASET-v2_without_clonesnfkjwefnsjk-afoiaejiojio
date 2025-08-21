//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 9.81 // Gravitational constant in m/s^2
#define TIME_STEP 0.01 // Simulation time step in seconds
#define MAX_TIME 10.0 // Maximum time for simulation in seconds

typedef struct {
    double x; // Position in x
    double y; // Position in y
    double vx; // Velocity in x
    double vy; // Velocity in y
    double mass; // Mass
    char name[20]; // Name of the object
} Particle;

void initialize_particle(Particle *p, double x, double y, double vx, double vy, double mass, const char* name) {
    p->x = x;
    p->y = y;
    p->vx = vx;
    p->vy = vy;
    p->mass = mass;
    snprintf(p->name, sizeof(p->name), "%s", name);
}

void update_position(Particle *p) {
    p->x += p->vx * TIME_STEP;
    p->y += p->vy * TIME_STEP;
}

void apply_gravity(Particle *p) {
    p->vy -= G * TIME_STEP; // Gravity accelerates downward
}

void print_particle_state(const Particle *p, double time) {
    printf("Time: %.2f s | %s -> Position: (%.2f, %.2f) | Velocity: (%.2f, %.2f)\n", 
           time, p->name, p->x, p->y, p->vx, p->vy);
}

int main() {
    Particle ball;
    initialize_particle(&ball, 0.0, 10.0, 2.0, 0.0, 1.0, "Ball");

    double time;
    for (time = 0; time <= MAX_TIME; time += TIME_STEP) {
        apply_gravity(&ball);
        update_position(&ball);
        print_particle_state(&ball, time);
        usleep(100000); // Pause for 0.1 seconds for better viewing
    }

    return 0;
}