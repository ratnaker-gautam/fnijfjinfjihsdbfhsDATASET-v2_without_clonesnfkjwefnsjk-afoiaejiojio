//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 100
#define HEIGHT 50
#define NUM_PARTICLES 1000

struct Particle {
    int x, y;
    int vx, vy;
};

void init_particles(struct Particle particles[]) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % WIDTH;
        particles[i].y = rand() % HEIGHT;
        particles[i].vx = rand() % 5 - 2;
        particles[i].vy = rand() % 5 - 2;
    }
}

void update_particles(struct Particle particles[], int dt) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x += particles[i].vx * dt;
        particles[i].y += particles[i].vy * dt;

        if (particles[i].x < 0) {
            particles[i].x = WIDTH - 1;
        } else if (particles[i].x >= WIDTH) {
            particles[i].x = 0;
        }

        if (particles[i].y < 0) {
            particles[i].y = HEIGHT - 1;
        } else if (particles[i].y >= HEIGHT) {
            particles[i].y = 0;
        }
    }
}

void draw_particles(struct Particle particles[]) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        printf("*");
    }
}

int main() {
    srand(time(NULL));

    struct Particle particles[NUM_PARTICLES];
    init_particles(particles);

    while (1) {
        system("clear");
        draw_particles(particles);
        printf("\n");

        update_particles(particles, 10);

        usleep(16666);
    }

    return 0;
}