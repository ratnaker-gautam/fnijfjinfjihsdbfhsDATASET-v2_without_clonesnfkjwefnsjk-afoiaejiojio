//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define WIDTH 50
#define HEIGHT 20
#define NUM_PARTICLES 5
#define GRAVITY 0.1

typedef struct {
    float x;
    float y;
    float vx;
    float vy;
} Particle;

void initialize_particles(Particle particles[], int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        particles[i].x = rand() % WIDTH;
        particles[i].y = 0; // Start all particles at the top
        particles[i].vx = (rand() % 100) / 100.0 - 0.5; // Random horizontal velocity
        particles[i].vy = (rand() % 50) / 100.0; // Random initial upward vertical velocity
    }
}

void update_particles(Particle particles[], int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        // Update position based on velocity
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;

        // Apply gravity
        particles[i].vy -= GRAVITY;

        // Bounce off the ground
        if (particles[i].y < 0) {
            particles[i].y = 0;
            particles[i].vy = -particles[i].vy * 0.8; // Dampen the bounce
        }
        
        // Bounce off the walls
        if (particles[i].x < 0 || particles[i].x >= WIDTH) {
            particles[i].vx = -particles[i].vx;
        }
    }
}

void draw_particles(const Particle particles[], int num_particles) {
    char screen[HEIGHT][WIDTH + 1];

    // Clear screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = ' ';
        }
        screen[i][WIDTH] = '\0';
    }

    // Draw particles
    for (int i = 0; i < num_particles; i++) {
        int x = (int)round(particles[i].x);
        int y = (int)round(particles[i].y);
        if (y >= 0 && y < HEIGHT && x >= 0 && x < WIDTH) {
            screen[HEIGHT - 1 - y][x] = '*'; // Invert y-axis for console output
        }
    }

    // Print the screen
    for (int i = 0; i < HEIGHT; i++) {
        printf("%s\n", screen[i]);
    }
    printf("\n");
}

int main() {
    Particle particles[NUM_PARTICLES];
    initialize_particles(particles, NUM_PARTICLES);

    while (1) {
        draw_particles(particles, NUM_PARTICLES);
        update_particles(particles, NUM_PARTICLES);
        usleep(100000); // Sleep for 100 milliseconds
        printf("\033[H\033[J"); // Clear console for next frame
    }

    return 0;
}