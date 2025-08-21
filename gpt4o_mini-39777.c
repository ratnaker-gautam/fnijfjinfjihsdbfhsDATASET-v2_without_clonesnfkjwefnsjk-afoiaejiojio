//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20
#define NUM_PARTICLES 10
#define G 0.1 // Gravitational constant

typedef struct {
    double x, y; // position
    double vx, vy; // velocity
    double mass; // mass
} Particle;

Particle particles[NUM_PARTICLES];
char screen[HEIGHT][WIDTH + 1];

void initializeParticles() {
    srand(time(NULL));
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % WIDTH;
        particles[i].y = rand() % HEIGHT;
        particles[i].vx = (rand() % 200 - 100) / 100.0; // Random velocity between -1 and 1
        particles[i].vy = (rand() % 200 - 100) / 100.0; 
        particles[i].mass = (rand() % 10 + 1) / 10.0; // Random mass between 0.1 and 1.0
    }
}

void updateParticles() {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        double fx = 0, fy = 0;

        for (int j = 0; j < NUM_PARTICLES; j++) {
            if (i != j) {
                double dx = particles[j].x - particles[i].x;
                double dy = particles[j].y - particles[i].y;
                double dist = sqrt(dx * dx + dy * dy);
                if (dist > 0) {
                    double force = G * particles[i].mass * particles[j].mass / (dist * dist);
                    fx += force * (dx / dist);
                    fy += force * (dy / dist);
                }
            }
        }

        // Update velocity with calculated force
        particles[i].vx += fx / particles[i].mass;
        particles[i].vy += fy / particles[i].mass;

        // Update position with velocity
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;

        // Boundary conditions
        if (particles[i].x < 0 || particles[i].x >= WIDTH) {
            particles[i].vx *= -1; // Reflect
        }
        if (particles[i].y < 0 || particles[i].y >= HEIGHT) {
            particles[i].vy *= -1; // Reflect
        }
    }
}

void render() {
    // Clear screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = ' ';
        }
        screen[i][WIDTH] = '\0';
    }
    
    // Draw particles
    for (int i = 0; i < NUM_PARTICLES; i++) {
        int x = (int)particles[i].x;
        int y = (int)particles[i].y;

        if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
            screen[y][x] = '*';
        }
    }
    
    // Print screen
    system("clear"); // Clear the terminal
    for (int i = 0; i < HEIGHT; i++) {
        printf("%s\n", screen[i]);
    }
}

int main() {
    initializeParticles();

    while (1) {
        render();
        updateParticles();
        usleep(100000); // Sleep for 0.1 seconds
    }

    return 0;
}