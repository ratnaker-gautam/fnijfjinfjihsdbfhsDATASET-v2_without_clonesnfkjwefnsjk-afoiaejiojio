//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_PARTICLES 100
#define WIDTH 800
#define HEIGHT 600
#define TIME_STEP 0.1
#define GRAVITY 9.81

typedef struct {
    double x, y;      // Position
    double vx, vy;    // Velocity
    double ax, ay;    // Acceleration
} Particle;

Particle particles[MAX_PARTICLES];
int particleCount = 0;

void initParticle(double x, double y) {
    if (particleCount < MAX_PARTICLES) {
        particles[particleCount].x = x;
        particles[particleCount].y = y;
        particles[particleCount].vx = 0;
        particles[particleCount].vy = 0;
        particles[particleCount].ax = 0;
        particles[particleCount].ay = 0;
        particleCount++;
    } else {
        printf("Maximum particles reached!\n");
    }
}

void applyForce(int index, double fx, double fy) {
    if (index >= 0 && index < particleCount) {
        particles[index].ax += fx;
        particles[index].ay += fy;
    }
}

void updateParticles() {
    for (int i = 0; i < particleCount; i++) {
        particles[i].vx += particles[i].ax * TIME_STEP;
        particles[i].vy += particles[i].ay * TIME_STEP;
        
        particles[i].x += particles[i].vx * TIME_STEP;
        particles[i].y += particles[i].vy * TIME_STEP;

        // Reset acceleration for the next frame
        particles[i].ax = 0;
        particles[i].ay = 0;

        // Apply gravity
        applyForce(i, 0, -GRAVITY);
        
        // Boundary conditions
        if (particles[i].y < 0) {
            particles[i].y = 0;
            particles[i].vy *= -0.8; // Bounce effect
        }
        if (particles[i].x < 0 || particles[i].x > WIDTH) {
            particles[i].vx *= -1; // Reverse direction on x boundary
        }
    }
}

void printParticles() {
    printf("Current Particle States:\n");
    for (int i = 0; i < particleCount; i++) {
        printf("Particle %d: Position(%.2f, %.2f) Velocity(%.2f, %.2f)\n",
               i, particles[i].x, particles[i].y,
               particles[i].vx, particles[i].vy);
    }
}

int main() {
    srand(time(0));
    
    // Create some initial particles
    for (int i = 0; i < 10; i++) {
        initParticle(rand() % WIDTH, rand() % (HEIGHT / 2)); // Spawn above the ground
    }

    // Simulation loop
    for (int frame = 0; frame < 100; frame++) {
        printf("\nFrame %d:\n", frame);
        updateParticles();
        printParticles();
        
        // Simulate a brief delay to visualize the frames
        struct timespec req = {0, 50000000}; // 50 milliseconds
        nanosleep(&req, NULL);
    }

    return 0;
}