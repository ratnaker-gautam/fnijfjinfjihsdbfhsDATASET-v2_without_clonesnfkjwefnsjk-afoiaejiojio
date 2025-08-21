//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define NUM_PARTICLES 5000

typedef struct particle {
    int x, y;
    int vx, vy;
} particle_t;

void init_particles(particle_t *particles) {
    int i;
    for (i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % WIDTH;
        particles[i].y = rand() % HEIGHT;
        particles[i].vx = (rand() % 3) - 1;
        particles[i].vy = (rand() % 3) - 1;
    }
}

void draw_particles(particle_t *particles) {
    int i;
    for (i = 0; i < NUM_PARTICLES; i++) {
        printf("*");
    }
    printf("\n");
}

void update_particles(particle_t *particles) {
    int i;
    for (i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;

        if (particles[i].x < 0 || particles[i].x >= WIDTH || particles[i].y < 0 || particles[i].y >= HEIGHT) {
            particles[i].vx = (rand() % 3) - 1;
            particles[i].vy = (rand() % 3) - 1;
            particles[i].x = rand() % WIDTH;
            particles[i].y = rand() % HEIGHT;
        }
    }
}

int main() {
    srand(time(NULL));

    particle_t particles[NUM_PARTICLES];
    init_particles(particles);

    while (1) {
        system("clear");
        draw_particles(particles);
        usleep(100000); // 100ms
        update_particles(particles);
    }

    return 0;
}