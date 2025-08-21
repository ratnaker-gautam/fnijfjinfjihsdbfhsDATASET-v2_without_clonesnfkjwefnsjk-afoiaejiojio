//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 100
#define WIDTH 100
#define NUM_PARTICLES 1000
#define PARTICLE_SIZE 2

typedef struct {
    int x, y, dir;
} Particle;

void init_particles(Particle particles[]) {
    int i;
    for (i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % HEIGHT;
        particles[i].y = rand() % WIDTH;
        particles[i].dir = rand() % 4;
    }
}

void move_particles(Particle particles[]) {
    int i;
    for (i = 0; i < NUM_PARTICLES; i++) {
        int new_x = particles[i].x + (particles[i].dir == 0? -1 : particles[i].dir == 1? 1 : 0);
        int new_y = particles[i].y + (particles[i].dir == 2? -1 : particles[i].dir == 3? 1 : 0);

        if (new_x >= 0 && new_x < HEIGHT && new_y >= 0 && new_y < WIDTH) {
            particles[i].x = new_x;
            particles[i].y = new_y;
        } else {
            particles[i].x = rand() % HEIGHT;
            particles[i].y = rand() % WIDTH;
            particles[i].dir = rand() % 4;
        }
    }
}

void draw_particles(Particle particles[]) {
    int i;
    for (i = 0; i < NUM_PARTICLES; i++) {
        int x = particles[i].x * PARTICLE_SIZE;
        int y = particles[i].y * PARTICLE_SIZE;

        switch (particles[i].dir) {
            case 0:
                printf(" . ");
                break;
            case 1:
                printf(". ");
                break;
            case 2:
                printf(". ");
                break;
            case 3:
                printf("  ");
                break;
        }
    }
}

int main() {
    srand(time(NULL));

    Particle particles[NUM_PARTICLES];
    init_particles(particles);

    while (1) {
        system("clear");
        draw_particles(particles);
        printf("\n");

        move_particles(particles);

        usleep(100000);
    }

    return 0;
}