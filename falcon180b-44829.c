//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define NUM_PARTICLES 5000
#define GRAVITY 9.81
#define BOUNCE_FACTOR 0.8
#define DAMPING 0.95

typedef struct {
    int x, y;
    int vx, vy;
    int ax, ay;
} Particle;

void init_particles(Particle *particles) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % WIDTH;
        particles[i].y = rand() % HEIGHT;
        particles[i].vx = (rand() % 200) - 100;
        particles[i].vy = (rand() % 200) - 100;
        particles[i].ax = 0;
        particles[i].ay = 0;
    }
}

void update_particles(Particle *particles) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].ax += GRAVITY;
        particles[i].ay += GRAVITY;
        particles[i].vx += particles[i].ax;
        particles[i].vy += particles[i].ay;
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;

        if (particles[i].x < 0 || particles[i].x >= WIDTH) {
            particles[i].vx *= -BOUNCE_FACTOR;
        }
        if (particles[i].y < 0 || particles[i].y >= HEIGHT) {
            particles[i].vy *= -BOUNCE_FACTOR;
        }
    }
}

void draw_particles(Particle *particles) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        int x = particles[i].x;
        int y = particles[i].y;
        int r = (int) (255 * particles[i].vy / GRAVITY);
        int g = (int) (255 * particles[i].vx / GRAVITY);
        int b = (int) (255 * particles[i].ax / GRAVITY);
        printf("\033[38;2;%d;%d;%dm ", r, g, b);
        printf("\033[48;2;%d;%d;%dm ", r, g, b);
        printf("\033[38;2;255;255;255m.");
    }
}

int main() {
    srand(time(NULL));
    Particle particles[NUM_PARTICLES];
    init_particles(particles);

    while (1) {
        update_particles(particles);
        draw_particles(particles);
        system("clear");
        usleep(10000);
    }

    return 0;
}