//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <omp.h>

#define PARTICLE_COUNT 1000000
#define TIME_STEP 0.01
#define PI 3.14159265358979323846
#define MAX_VELOCITY 2.0
#define GRAVITY -9.81

typedef struct {
    float position[3];
    float velocity[3];
} Particle;

void initialize_particles(Particle *particles) {
    for (int i = 0; i < PARTICLE_COUNT; i++) {
        particles[i].position[0] = (float)(rand() % 100);
        particles[i].position[1] = (float)(rand() % 100);
        particles[i].position[2] = (float)(rand() % 100);
        
        float angle = (float)(rand() % 360) * (PI / 180);
        particles[i].velocity[0] = cos(angle) * MAX_VELOCITY;
        particles[i].velocity[1] = sin(angle) * MAX_VELOCITY;
        particles[i].velocity[2] = (float)((rand() % 10) - 5); // Random vertical velocity
    }
}

void update_particles(Particle *particles) {
    #pragma omp parallel for
    for (int i = 0; i < PARTICLE_COUNT; i++) {
        particles[i].velocity[2] += GRAVITY * TIME_STEP; // Apply gravity
        for (int j = 0; j < 3; j++) {
            particles[i].position[j] += particles[i].velocity[j] * TIME_STEP; // Update position
        }
    }
}

void render_particles(Particle *particles) {
    for (int i = 0; i < PARTICLE_COUNT; i++) {
        printf("Particle %d: Position(%.2f, %.2f, %.2f) Velocity(%.2f, %.2f, %.2f)\n",
               i,
               particles[i].position[0],
               particles[i].position[1],
               particles[i].position[2],
               particles[i].velocity[0],
               particles[i].velocity[1],
               particles[i].velocity[2]);
    }
}

int main(void) {
    Particle *particles = (Particle *)malloc(PARTICLE_COUNT * sizeof(Particle));
    if (!particles) {
        fprintf(stderr, "Failed to allocate memory for particles.\n");
        return EXIT_FAILURE;
    }

    initialize_particles(particles);

    for (int frame = 0; frame < 10; frame++) { // Simulate for 10 frames
        update_particles(particles);
        printf("Frame %d:\n", frame);
        render_particles(particles);
    }

    free(particles);
    return EXIT_SUCCESS;
}