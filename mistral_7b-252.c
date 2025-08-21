//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_PARTICLES 10
#define WINDOW_WIDTH 640
#define WINDOW_HEIGHT 480

typedef struct {
    double x, y, vx, vy, ax, ay;
} Particle;

void initialize_particles(Particle particles[]) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = WINDOW_WIDTH / 2 + (double)rand() / RAND_MAX * (WINDOW_WIDTH / 2);
        particles[i].y = WINDOW_HEIGHT / 2 + (double)rand() / RAND_MAX * (WINDOW_HEIGHT / 2);
        particles[i].vx = (double)rand() / RAND_MAX * 2 - 1;
        particles[i].vy = (double)rand() / RAND_MAX * 2 - 1;
        particles[i].ax = 0;
        particles[i].ay = 0;
    }
}

void update_particles(Particle particles[]) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        double old_x = particles[i].x;
        double old_y = particles[i].y;

        particles[i].x += particles[i].vx + 0.5 * particles[i].ax;
        particles[i].y += particles[i].vy + 0.5 * particles[i].ay;

        particles[i].ax = 0;
        particles[i].ay = 0;

        for (int j = 0; j < NUM_PARTICLES; j++) {
            if (&particles[i] != &particles[j]) {
                double dx = particles[i].x - particles[j].x;
                double dy = particles[i].y - particles[j].y;
                double distance = sqrt(dx * dx + dy * dy);

                if (distance > 0.01) {
                    double force_magnitude = 1 / distance;
                    particles[i].ax += dx * force_magnitude;
                    particles[i].ay += dy * force_magnitude;

                    particles[j].ax -= dx * force_magnitude;
                    particles[j].ay -= dy * force_magnitude;
                }
            }
        }

        particles[i].vx += 0.5 * particles[i].ax;
        particles[i].vy += 0.5 * particles[i].ay;

        particles[i].ax = 0;
        particles[i].ay = 0;

        particles[i].x += 0.5 * particles[i].vx;
        particles[i].y += 0.5 * particles[i].vy;

        particles[i].x += 0.5 * particles[i].vx;
        particles[i].y += 0.5 * particles[i].vy;

        particles[i].vx += particles[i].ax;
        particles[i].vy += particles[i].ay;

        particles[i].x += 0.5 * particles[i].vx;
        particles[i].y += 0.5 * particles[i].vy;

        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;

        if (particles[i].x < 0 || particles[i].x > WINDOW_WIDTH ||
            particles[i].y < 0 || particles[i].y > WINDOW_HEIGHT) {
            particles[i].x = old_x;
            particles[i].y = old_y;
        }
    }
}

int main() {
    srand(time(NULL));

    Particle particles[NUM_PARTICLES];

    initialize_particles(particles);

    for (int i = 0; i < 1000; i++) {
        update_particles(particles);
    }

    return 0;
}