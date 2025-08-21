//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRAVITY 9.8
#define WALL_THICKNESS 0.5

typedef struct {
    float x, y, vx, vy;
} Particle;

int main() {
    srand(time(NULL));

    int num_particles = 100;
    Particle particles[num_particles];

    for (int i = 0; i < num_particles; i++) {
        particles[i].x = (float)rand() / RAND_MAX * 10 - 5;
        particles[i].y = (float)rand() / RAND_MAX * 10 - 5;
        particles[i].vx = (float)rand() / RAND_MAX * 2 - 1;
        particles[i].vy = (float)rand() / RAND_MAX * 2 - 1;
    }

    while (1) {
        for (int i = 0; i < num_particles; i++) {
            particles[i].x += particles[i].vx;
            particles[i].y += particles[i].vy;

            if (particles[i].x < 0 || particles[i].x > 10 ||
                    particles[i].y < 0 || particles[i].y > 10) {
                particles[i].vx = (float)rand() / RAND_MAX * 2 - 1;
                particles[i].vy = (float)rand() / RAND_MAX * 2 - 1;
            }

            if (particles[i].x <= WALL_THICKNESS && particles[i].x + particles[i].vx > WALL_THICKNESS) {
                particles[i].vx = -particles[i].vx;
            }
            if (particles[i].y <= WALL_THICKNESS && particles[i].y + particles[i].vy > WALL_THICKNESS) {
                particles[i].vy = -particles[i].vy;
            }
        }

        for (int i = 0; i < num_particles; i++) {
            printf("%.2f %.2f\n", particles[i].x, particles[i].y);
        }

        sleep(0.01);
    }

    return 0;
}