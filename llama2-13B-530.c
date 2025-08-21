//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define GRAVITY 9.8
#define WALL_THICKNESS 0.1

typedef struct {
    double x;
    double y;
    double vx;
    double vy;
} Particle;

int main() {
    int num_particles = 100;
    Particle particles[num_particles];

    for (int i = 0; i < num_particles; i++) {
        particles[i].x = (double)rand() / RAND_MAX * 10 - 5;
        particles[i].y = (double)rand() / RAND_MAX * 10 - 5;
        particles[i].vx = (double)rand() / RAND_MAX * 2 - 1;
        particles[i].vy = (double)rand() / RAND_MAX * 2 - 1;
    }

    while (1) {
        for (int i = 0; i < num_particles; i++) {
            particles[i].x += particles[i].vx;
            particles[i].y += particles[i].vy;

            if (particles[i].x < 0 || particles[i].x > 10 ||
                    particles[i].y < 0 || particles[i].y > 10) {
                particles[i].vx = -particles[i].vx;
                particles[i].vy = -particles[i].vy;
            }

            if (particles[i].x + particles[i].vx > WALL_THICKNESS) {
                particles[i].vx = -particles[i].vx;
            }

            if (particles[i].y + particles[i].vy > WALL_THICKNESS) {
                particles[i].vy = -particles[i].vy;
            }

            if (particles[i].x - particles[i].vx < WALL_THICKNESS) {
                particles[i].vx = -particles[i].vx;
            }

            if (particles[i].y - particles[i].vy < WALL_THICKNESS) {
                particles[i].vy = -particles[i].vy;
            }
        }

        for (int i = 0; i < num_particles; i++) {
            printf("%.2f %.2f %.2f %.2f\n", particles[i].x, particles[i].y, particles[i].vx, particles[i].vy);
        }

        if (num_particles == 0) {
            break;
        }

        sleep(0.01);
    }

    return 0;
}