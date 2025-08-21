//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define N_PARTICLES 100
#define WIDTH 80
#define HEIGHT 40
#define TIME_STEP 0.01

typedef struct {
    double x, y, vx, vy;
} particle_t;

void init_particles(particle_t *particles) {
    for (size_t i = 0; i < N_PARTICLES; i++) {
        particles[i].x = (double) rand() / RAND_MAX * WIDTH;
        particles[i].y = (double) rand() / RAND_MAX * HEIGHT;
        particles[i].vx = 2.0 * (double) rand() / RAND_MAX - 1.0;
        particles[i].vy = 2.0 * (double) rand() / RAND_MAX - 1.0;
    }
}

void print_particles(const particle_t *particles) {
    for (size_t i = 0; i < N_PARTICLES; i++) {
        printf("P%ld: (%.2f, %.2f) v: (%.2f, %.2f)\n", i + 1, particles[i].x, particles[i].y, particles[i].vx, particles[i].vy);
    }
}

void update_particles(particle_t *particles) {
    for (size_t i = 0; i < N_PARTICLES; i++) {
        double x_new = particles[i].x + particles[i].vx * TIME_STEP + 0.5 * particles[i].vx * TIME_STEP * TIME_STEP;
        double y_new = particles[i].y + particles[i].vy * TIME_STEP + 0.5 * particles[i].vy * TIME_STEP * TIME_STEP;

        particles[i].x = x_new;
        particles[i].y = y_new;
        particles[i].vx += particles[i].vx * TIME_STEP;
        particles[i].vy += particles[i].vy * TIME_STEP;
    }
}

int main(void) {
    srand(time(NULL));

    particle_t particles[N_PARTICLES];

    printf("Initial state:\n");
    init_particles(particles);
    print_particles(particles);

    for (size_t i = 0; i < 100; i++) {
        update_particles(particles);
    }

    printf("\nFinal state:\n");
    print_particles(particles);

    return EXIT_SUCCESS;
}

/*
 * And that, my dear friends, is how you write a particle simulation in C,
 * with a bit of Torvaldsian flair. Let's hope it doesn't lead to a kernel panic!
 */