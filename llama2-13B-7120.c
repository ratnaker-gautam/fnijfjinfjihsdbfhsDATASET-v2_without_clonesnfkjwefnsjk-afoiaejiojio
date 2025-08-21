//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRAVITY 9.8
#define WALL_THICKNESS 0.1
#define WALL_VELOCITY 5.0

typedef struct {
    float x, y, vx, vy;
} Particle;

Particle particles[100];
int num_particles = 0;

void init_particles() {
    for (int i = 0; i < 100; i++) {
        particles[i].x = (float)rand() / RAND_MAX * 10 - 5;
        particles[i].y = (float)rand() / RAND_MAX * 10 - 5;
        particles[i].vx = (float)rand() / RAND_MAX * 2 - 1;
        particles[i].vy = (float)rand() / RAND_MAX * 2 - 1;
        num_particles++;
    }
}

void update_particles() {
    for (int i = 0; i < num_particles; i++) {
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;
        if (particles[i].x < 0) {
            particles[i].x = 0;
            particles[i].vx = -particles[i].vx;
        } else if (particles[i].x > 10) {
            particles[i].x = 10;
            particles[i].vx = -particles[i].vx;
        }
        if (particles[i].y < 0) {
            particles[i].y = 0;
            particles[i].vy = -particles[i].vy;
        } else if (particles[i].y > 10) {
            particles[i].y = 10;
            particles[i].vy = -particles[i].vy;
        }
        particles[i].vx += GRAVITY;
        particles[i].vy += GRAVITY;
    }
}

void draw_particles() {
    for (int i = 0; i < num_particles; i++) {
        printf("%.2f,%.2f\n", particles[i].x, particles[i].y);
    }
}

int main() {
    srand(time(0));
    init_particles();
    update_particles();
    draw_particles();
    update_particles();
    draw_particles();
    return 0;
}