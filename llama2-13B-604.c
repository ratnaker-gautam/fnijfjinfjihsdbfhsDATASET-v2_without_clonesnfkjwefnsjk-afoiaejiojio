//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define GRAVITY 9.8
#define DT 0.01

typedef struct {
    double x, y, vx, vy;
} Particle;

int main() {
    srand(time(NULL));
    
    // Initialize particles
    Particle particles[10];
    for (int i = 0; i < 10; i++) {
        particles[i].x = (double)rand() / RAND_MAX;
        particles[i].y = (double)rand() / RAND_MAX;
        particles[i].vx = (double)rand() / RAND_MAX;
        particles[i].vy = (double)rand() / RAND_MAX;
    }
    
    // Simulation loop
    for (int i = 0; i < 1000; i++) {
        for (int j = 0; j < 10; j++) {
            // Update positions
            particles[j].x += particles[j].vx * DT;
            particles[j].y += particles[j].vy * DT;
            
            // Apply gravity
            particles[j].vx += GRAVITY * DT;
            particles[j].vy += GRAVITY * DT;
            
            // Check for collisions
            if (particles[j].x < 0 || particles[j].x > 10 ||
                    particles[j].y < 0 || particles[j].y > 10) {
                particles[j].vx = 0;
                particles[j].vy = 0;
            }
        }
        
        // Print positions
        for (int j = 0; j < 10; j++) {
            printf("Particle %d: (%.2f, %.2f) vx: %.2f, vy: %.2f\n",
                   j, particles[j].x, particles[j].y, particles[j].vx, particles[j].vy);
        }
        
        // Sleep for a bit
        sleep(1);
    }
    
    return 0;
}