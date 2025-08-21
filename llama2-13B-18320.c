//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define GRAVITY 9.81 // m/s^2
#define WALL_THICKNESS 0.1 // m
#define BOUNCY_VELOCITY 5.0 // m/s

typedef struct {
    float x; // m
    float y; // m
    float vx; // m/s
    float vy; // m/s
} Particle;

Particle particles[10]; // Array to store particles
int numParticles = 0; // Number of particles

void initParticles() {
    for (int i = 0; i < 10; i++) {
        particles[i].x = (float)rand() / RAND_MAX * 10 - 5; // Initialize particle positions
        particles[i].y = (float)rand() / RAND_MAX * 10 - 5;
        particles[i].vx = (float)rand() / RAND_MAX * 2 - 1;
        particles[i].vy = (float)rand() / RAND_MAX * 2 - 1;
        numParticles++;
    }
}

void updateParticles() {
    for (int i = 0; i < numParticles; i++) {
        // Update particle position and velocity
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;
        particles[i].vx += GRAVITY;
        particles[i].vy += GRAVITY;
        
        // Check for wall collisions
        if (particles[i].x < WALL_THICKNESS) {
            particles[i].vx = -particles[i].vx;
        } else if (particles[i].x > 10 - WALL_THICKNESS) {
            particles[i].vx = -particles[i].vx;
        }
        if (particles[i].y < WALL_THICKNESS) {
            particles[i].vy = -particles[i].vy;
        } else if (particles[i].y > 10 - WALL_THICKNESS) {
            particles[i].vy = -particles[i].vy;
        }
        
        // Check for particle bouncing
        if (particles[i].vx * particles[i].vx + particles[i].vy * particles[i].vy < BOUNCY_VELOCITY * BOUNCY_VELOCITY) {
            particles[i].vx = BOUNCY_VELOCITY * sin(particles[i].vy / BOUNCY_VELOCITY * M_PI);
            particles[i].vy = BOUNCY_VELOCITY * cos(particles[i].vy / BOUNCY_VELOCITY * M_PI);
        }
    }
}

void drawParticles() {
    for (int i = 0; i < numParticles; i++) {
        printf("Particle %d: (%.2f, %.2f) vx: %.2f vy: %.2f\n", i, particles[i].x, particles[i].y, particles[i].vx, particles[i].vy);
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    initParticles();
    
    for (int i = 0; i < 1000; i++) {
        updateParticles();
        drawParticles();
        // Simulate 1 second of time
        sleep(1);
    }
    
    return 0;
}