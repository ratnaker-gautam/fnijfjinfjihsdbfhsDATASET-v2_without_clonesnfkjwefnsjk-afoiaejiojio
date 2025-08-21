//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>

#define WIDTH 800
#define HEIGHT 600
#define DT 0.01

typedef struct {
    double x, y;
    double vx, vy;
    double mass;
    double radius;
    char *color;
} Particle;

Particle particles[100];
int numParticles = 0;

void addParticle(double x, double y, double vx, double vy, double mass, double radius, char *color) {
    particles[numParticles].x = x;
    particles[numParticles].y = y;
    particles[numParticles].vx = vx;
    particles[numParticles].vy = vy;
    particles[numParticles].mass = mass;
    particles[numParticles].radius = radius;
    particles[numParticles].color = color;
    numParticles++;
}

void updateParticles() {
    // Calculate the forces on each particle
    for (int i = 0; i < numParticles; i++) {
        for (int j = i + 1; j < numParticles; j++) {
            double dx = particles[j].x - particles[i].x;
            double dy = particles[j].y - particles[i].y;
            double r = sqrt(dx * dx + dy * dy);

            // Calculate the force magnitude
            double f = (particles[i].mass * particles[j].mass) / (r * r);

            // Calculate the force direction
            double angle = atan2(dy, dx);

            // Apply the force to each particle
            particles[i].vx += f * cos(angle) * DT / particles[i].mass;
            particles[i].vy += f * sin(angle) * DT / particles[i].mass;
            particles[j].vx -= f * cos(angle) * DT / particles[j].mass;
            particles[j].vy -= f * sin(angle) * DT / particles[j].mass;
        }
    }

    // Update the positions of each particle
    for (int i = 0; i < numParticles; i++) {
        particles[i].x += particles[i].vx * DT;
        particles[i].y += particles[i].vy * DT;
    }
}

void drawParticles() {
    // Clear the screen
    system("clear");

    // Draw each particle
    for (int i = 0; i < numParticles; i++) {
        // Set the particle color
        printf("\e[38;2;%d;%d;%dm", (int)(255 * particles[i].color[0]), (int)(255 * particles[i].color[1]), (int)(255 * particles[i].color[2]));

        // Draw the particle
        printf("○");

        // Reset the particle color
        printf("\e[0m");
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Add some particles to the simulation
    addParticle(WIDTH / 2, HEIGHT / 2, 0, 0, 10, 10, "red");
    addParticle(WIDTH / 2 + 100, HEIGHT / 2, 0, 0, 20, 10, "blue");
    addParticle(WIDTH / 2 - 100, HEIGHT / 2, 0, 0, 15, 10, "green");

    // Run the simulation loop
    while (1) {
        // Update the particles
        updateParticles();

        // Draw the particles
        drawParticles();

        // Sleep for a bit
        usleep(10000);
    }

    return 0;
}