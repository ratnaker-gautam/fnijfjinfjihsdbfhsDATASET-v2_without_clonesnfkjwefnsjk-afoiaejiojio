//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: mind-bending
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define GRAVITY 9.81 // Acceleration due to gravity
#define PI 3.14159265358979323846
#define TIME_STEP 0.01 // Simulation time step in seconds
#define TOTAL_TIME 10.0 // Total time to simulate in seconds
#define NUM_PARTICLES 5 // Number of particles

typedef struct {
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
    double radius;
    double mass;
} Particle;

void initialize_particles(Particle particles[], int num_particles) {
    srand(time(NULL));
    for (int i = 0; i < num_particles; i++) {
        particles[i].x = (double)(rand() % 100) / 10.0; // Random x position
        particles[i].y = (double)(rand() % 100) / 10.0; // Random y position
        particles[i].z = (double)(rand() % 100) / 10.0; // Random z position
        particles[i].vx = ((double)(rand() % 200) / 100.0) - 1.0; // Random x velocity
        particles[i].vy = ((double)(rand() % 200) / 100.0) - 1.0; // Random y velocity
        particles[i].vz = ((double)(rand() % 200) / 100.0) - 1.0; // Random z velocity
        particles[i].radius = (double)(rand() % 10 + 1) / 10.0; // Random radius
        particles[i].mass = ((double)(rand() % 100) + 1) / 10.0; // Random mass
    }
}

void update_particle(Particle *p) {
    p->vx += 0; // No x acceleration
    p->vy -= GRAVITY * TIME_STEP; // Gravity acting in negative y direction
    p->vz += 0; // No z acceleration
    
    p->x += p->vx * TIME_STEP;
    p->y += p->vy * TIME_STEP;
    p->z += p->vz * TIME_STEP;
    
    // Bounce off the "ground"
    if (p->y < p->radius) {
        p->y = p->radius;
        p->vy = -p->vy * 0.9; // Reverse velocity and lose energy on bounce
    }
}

void print_particle_state(Particle p) {
    printf("Particle - Position: (%.2f, %.2f, %.2f), Velocity: (%.2f, %.2f, %.2f), Mass: %.2f, Radius: %.2f\n",
           p.x, p.y, p.z, p.vx, p.vy, p.vz, p.mass, p.radius);
}

void simulate(Particle particles[], int num_particles) {
    double time_elapsed = 0.0;
    
    while (time_elapsed < TOTAL_TIME) {
        printf("Time: %.2f seconds\n", time_elapsed);
        for (int i = 0; i < num_particles; i++) {
            update_particle(&particles[i]);
            print_particle_state(particles[i]);
        }
        time_elapsed += TIME_STEP;
        printf("\n");
        usleep(500000); // Sleep for 500ms to simulate slower output
    }
}

int main() {
    Particle particles[NUM_PARTICLES];
    
    initialize_particles(particles, NUM_PARTICLES);
    simulate(particles, NUM_PARTICLES);
    
    return 0;
}