//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <unistd.h>
#include <termios.h>

#define WIDTH 80
#define HEIGHT 24
#define MAX_PARTICLES 1000
#define PARTICLE_SIZE 2

typedef struct {
    double x, y;
    double vx, vy;
    double mass;
} Particle;

Particle particles[MAX_PARTICLES];
int num_particles = 0;

void init_particle(Particle *p) {
    p->x = rand() % WIDTH;
    p->y = rand() % HEIGHT;
    p->vx = (rand() % 200) / 100.0 - 1.0;
    p->vy = (rand() % 200) / 100.0 - 1.0;
    p->mass = rand() % 100 + 1;
}

void update_particle(Particle *p, double dt) {
    p->x += p->vx * dt;
    p->y += p->vy * dt;

    // Bounce off walls
    if (p->x < 0 || p->x > WIDTH) {
        p->vx = -p->vx;
    }
    if (p->y < 0 || p->y > HEIGHT) {
        p->vy = -p->vy;
    }

    // Gravity
    p->vy += 9.8 * dt;
}

void draw_particle(Particle *p) {
    int x = round(p->x);
    int y = round(p->y);

    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        putchar('*');
    }
}

void clear_screen() {
    printf("\033[2J");
    printf("\033[0;0H");
}

int main() {
    srand(time(NULL));

    // Initialize particles
    for (int i = 0; i < MAX_PARTICLES; i++) {
        init_particle(&particles[i]);
    }

    // Main loop
    while (1) {
        // Update particles
        for (int i = 0; i < num_particles; i++) {
            update_particle(&particles[i], 0.01);
        }

        // Draw particles
        clear_screen();
        for (int i = 0; i < num_particles; i++) {
            draw_particle(&particles[i]);
        }

        // Sleep for a bit
        usleep(10000);
    }

    return 0;
}