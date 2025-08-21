//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 9.80665 // Gravity constant (m/s^2)
#define DT 0.01 // Time step (s)
#define THRESHOLD 0.001 // Distance threshold for collision detection (m)

typedef struct {
    double mass; // Mass (kg)
    double radius; // Radius (m)
    double x; // X-coordinate (m)
    double y; // Y-coordinate (m)
    double vx; // X-velocity (m/s)
    double vy; // Y-velocity (m/s)
} Particle;

int main() {
    // Create a list of particles
    Particle particles[] = {
        {1.0, 0.1, 0.0, 0.0, 0.0, 0.0}, // Particle 1
        {1.0, 0.1, 1.0, 0.0, 0.0, 0.0}, // Particle 2
        {1.0, 0.1, 2.0, 0.0, 0.0, 0.0}  // Particle 3
    };

    // Main simulation loop
    while (1) {
        // Update the forces on each particle
        for (int i = 0; i < 3; i++) {
            for (int j = i + 1; j < 3; j++) {
                // Calculate the distance between the particles
                double dx = particles[i].x - particles[j].x;
                double dy = particles[i].y - particles[j].y;
                double dist = sqrt(dx * dx + dy * dy);

                // Calculate the force between the particles
                double force = G * particles[i].mass * particles[j].mass / (dist * dist);

                // Apply the force to each particle
                particles[i].vx += force * dx / dist * DT;
                particles[i].vy += force * dy / dist * DT;
                particles[j].vx -= force * dx / dist * DT;
                particles[j].vy -= force * dy / dist * DT;
            }
        }

        // Update the positions and velocities of each particle
        for (int i = 0; i < 3; i++) {
            particles[i].x += particles[i].vx * DT;
            particles[i].y += particles[i].vy * DT;
        }

        // Check for collisions between particles
        for (int i = 0; i < 3; i++) {
            for (int j = i + 1; j < 3; j++) {
                // Calculate the distance between the particles
                double dx = particles[i].x - particles[j].x;
                double dy = particles[i].y - particles[j].y;
                double dist = sqrt(dx * dx + dy * dy);

                // Check if the particles have collided
                if (dist < particles[i].radius + particles[j].radius) {
                    // Calculate the collision response
                    double impact_x = (particles[i].x - particles[j].x) / dist;
                    double impact_y = (particles[i].y - particles[j].y) / dist;
                    double impact_vx = (particles[i].vx - particles[j].vx) / dist;
                    double impact_vy = (particles[i].vy - particles[j].vy) / dist;
                    double impact_speed = sqrt(impact_vx * impact_vx + impact_vy * impact_vy);

                    // Exchange the velocities of the particles
                    particles[i].vx -= 2 * impact_x * impact_vx * impact_speed * DT;
                    particles[i].vy -= 2 * impact_y * impact_vy * impact_speed * DT;
                    particles[j].vx += 2 * impact_x * impact_vx * impact_speed * DT;
                    particles[j].vy += 2 * impact_y * impact_vy * impact_speed * DT;
                }
            }
        }

        // Print the positions of each particle
        for (int i = 0; i < 3; i++) {
            printf("Particle %d: x = %f, y = %f\n", i + 1, particles[i].x, particles[i].y);
        }

        // Check for user input
        char input;
        scanf("%c", &input);
        if (input == 'q') {
            break;
        }
    }

    return 0;
}