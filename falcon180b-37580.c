//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define NUM_PARTICLES 50

typedef struct {
    int x, y;
    int vx, vy;
} Particle;

void init_particles(Particle particles[]) {
    int i;
    for (i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % WIDTH;
        particles[i].y = rand() % HEIGHT;
        particles[i].vx = rand() % 5 - 2;
        particles[i].vy = rand() % 5 - 2;
    }
}

void move_particles(Particle particles[]) {
    int i;
    for (i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;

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

void draw_particles(Particle particles[]) {
    int i;
    for (i = 0; i < NUM_PARTICLES; i++) {
        printf("*");
    }
}

int main() {
    srand(time(NULL));
    Particle particles[NUM_PARTICLES];
    init_particles(particles);

    while (1) {
        system("clear");
        move_particles(particles);
        draw_particles(particles);
        usleep(100000);
    }

    return 0;
}