//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRAVITY 9.8
#define WALL_THICKNESS 0.5
#define WALL_VELOCITY 5.0

typedef struct {
    float x, y, vx, vy;
} Particle;

int main() {
    srand(time(NULL));

    // Initialize particles
    Particle particles[10];
    for (int i = 0; i < 10; i++) {
        particles[i].x = (float)rand() / RAND_MAX * 10.0 - 5.0;
        particles[i].y = (float)rand() / RAND_MAX * 10.0 - 5.0;
        particles[i].vx = (float)rand() / RAND_MAX * 2.0 - 1.0;
        particles[i].vy = (float)rand() / RAND_MAX * 2.0 - 1.0;
    }

    // Simulate particles
    for (int i = 0; i < 1000; i++) {
        for (int j = 0; j < 10; j++) {
            particles[j].x += particles[j].vx;
            particles[j].y += particles[j].vy;

            // Collision with walls
            if (particles[j].x < 0.0) {
                particles[j].x = 0.0;
                particles[j].vx = -particles[j].vx;
            } else if (particles[j].x > 10.0) {
                particles[j].x = 10.0;
                particles[j].vx = -particles[j].vx;
            }

            if (particles[j].y < 0.0) {
                particles[j].y = 0.0;
                particles[j].vy = -particles[j].vy;
            } else if (particles[j].y > 10.0) {
                particles[j].y = 10.0;
                particles[j].vy = -particles[j].vy;
            }

            // Gravity
            particles[j].vx += GRAVITY;
            particles[j].vy += GRAVITY;
        }
    }

    // Print final positions
    for (int j = 0; j < 10; j++) {
        printf("%.2f,%.2f\n", particles[j].x, particles[j].y);
    }

    return 0;
}