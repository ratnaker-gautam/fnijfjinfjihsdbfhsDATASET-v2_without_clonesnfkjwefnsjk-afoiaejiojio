//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define NUM_PARTICLES 100
#define GRAVITY 0.05
#define TIME_STEP 0.02
#define MAX_SPEED 2.0

typedef struct {
    double x, y;
    double vx, vy;
    double mass;
} Particle;

Particle particles[NUM_PARTICLES];

void initialize_particles() {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % WIDTH;
        particles[i].y = rand() % HEIGHT;
        particles[i].vx = (rand() % 100) / 50.0 - 1;    // Random speed between -1 & 1
        particles[i].vy = (rand() % 100) / 50.0 - 1;    // Random speed between -1 & 1
        particles[i].mass = (rand() % 10) + 1;           // Random mass between 1 & 10
    }
}

void update_particles() {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        // Apply gravity
        particles[i].vy += GRAVITY * particles[i].mass * TIME_STEP;

        // Update position
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;

        // Boundary collision handling
        if (particles[i].x < 0 || particles[i].x > WIDTH) {
            particles[i].vx *= -1;
            particles[i].x = (particles[i].x < 0) ? 0 : WIDTH;
        }
        if (particles[i].y < 0 || particles[i].y > HEIGHT) {
            particles[i].vy *= -1;
            particles[i].y = (particles[i].y < 0) ? 0 : HEIGHT;
        }

        // Collision with other particles
        for (int j = 0; j < NUM_PARTICLES; j++) {
            if (i != j) {
                double dx = particles[j].x - particles[i].x;
                double dy = particles[j].y - particles[i].y;
                double distance = sqrt(dx * dx + dy * dy);
                if (distance < 10) { // Assuming radius of particles is 5
                    // Elastic collision response
                    double angle = atan2(dy, dx);
                    double speed_i = sqrt(particles[i].vx * particles[i].vx + particles[i].vy * particles[i].vy);
                    double speed_j = sqrt(particles[j].vx * particles[j].vx + particles[j].vy * particles[j].vy);
                    
                    particles[i].vx = speed_j * cos(angle);
                    particles[i].vy = speed_j * sin(angle);
                    particles[j].vx = speed_i * cos(angle + M_PI);
                    particles[j].vy = speed_i * sin(angle + M_PI);
                }
            }
        }
    }
}

void print_particles() {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        printf("Particle %d: Position=(%.2f, %.2f), Velocity=(%.2f, %.2f), Mass=%.2f\n",
            i, particles[i].x, particles[i].y, particles[i].vx, particles[i].vy, particles[i].mass);
    }
}

int main() {
    srand(time(NULL));
    initialize_particles();

    while (1) {
        printf("\033[H\033[J"); // Clear terminal
        update_particles();      // Move the particles
        print_particles();       // Display the state
        usleep(20000);          // Slow down simulation
    }

    return 0;
}