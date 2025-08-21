//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 9.81          // Gravitational constant (m/s^2)
#define TIME_STEP 0.01  // Time step for the simulation (seconds)
#define MAX_PARTICLES 100

typedef struct {
    float x, y;       // Position
    float vx, vy;     // Velocity
    float radius;     // Radius (for collision detection)
} Particle;

void initialize_particles(Particle particles[], int count) {
    for (int i = 0; i < count; i++) {
        particles[i].x = rand() % 80 + 10;  // Random x position
        particles[i].y = rand() % 20 + 10;  // Random y position
        particles[i].vx = (rand() % 500 - 250) / 100.0; // Random x velocity
        particles[i].vy = (rand() % 500 - 250) / 100.0; // Random y velocity
        particles[i].radius = 1.0; // Set a default radius
    }
}

void update_particles(Particle particles[], int count) {
    for (int i = 0; i < count; i++) {
        particles[i].x += particles[i].vx * TIME_STEP;
        particles[i].y += particles[i].vy * TIME_STEP;
        
        // Apply gravity
        particles[i].vy -= G * TIME_STEP;

        // Boundary conditions
        if (particles[i].y <= 0) {
            particles[i].y = 0;          // Bounce off the ground
            particles[i].vy *= -0.8;     // Reverse velocity with damping
        }
        if (particles[i].x <= 0 || particles[i].x >= 100) {
            particles[i].vx *= -1;       // Reverse velocity on x boundary
        }
    }
}

void detect_collisions(Particle particles[], int count) {
    for (int i = 0; i < count; i++) {
        for (int j = i + 1; j < count; j++) {
            float dx = particles[j].x - particles[i].x;
            float dy = particles[j].y - particles[i].y;
            float distance = sqrt(dx * dx + dy * dy);
            if (distance <= (particles[i].radius + particles[j].radius)) {
                // Basic elastic collision
                float nx = dx / distance; // Normal x
                float ny = dy / distance; // Normal y

                // Calculate relative velocity
                float relVelX = particles[j].vx - particles[i].vx;
                float relVelY = particles[j].vy - particles[i].vy;
                float relVelDotNormal = relVelX * nx + relVelY * ny;

                // Only resolve if they are moving towards each other
                if (relVelDotNormal < 0) {
                    // Update velocities
                    particles[i].vx -= relVelDotNormal * nx;
                    particles[i].vy -= relVelDotNormal * ny;
                    particles[j].vx += relVelDotNormal * nx;
                    particles[j].vy += relVelDotNormal * ny;

                    // Separate particles
                    float overlap = (particles[i].radius + particles[j].radius) - distance;
                    particles[i].x -= overlap / 2 * nx;
                    particles[i].y -= overlap / 2 * ny;
                    particles[j].x += overlap / 2 * nx;
                    particles[j].y += overlap / 2 * ny;
                }
            }
        }
    }
}

void render_particles(Particle particles[], int count) {
    system("clear"); // Clear the terminal
    for (int i = 0; i < count; i++) {
        printf("Particle %d: Position(%.2f, %.2f) Velocity(%.2f, %.2f)\n",
            i, particles[i].x, 100 - particles[i].y, particles[i].vx, particles[i].vy);
    }
}

int main() {
    srand(time(NULL));
    Particle particles[MAX_PARTICLES];
    int particle_count = 10;

    initialize_particles(particles, particle_count);

    while (1) {
        update_particles(particles, particle_count);
        detect_collisions(particles, particle_count);
        render_particles(particles, particle_count);
        
        usleep(100000); // Sleep for 100ms
    }

    return 0;
}