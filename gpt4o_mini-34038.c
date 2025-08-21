//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 20
#define NUM_PARTICLES 10
#define TIME_STEP 0.1
#define GRAVITY 0.1

typedef struct {
    float x, y;
    float vx, vy;
} Particle;

void initialize_particles(Particle particles[]) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % WIDTH;
        particles[i].y = rand() % HEIGHT;
        particles[i].vx = (float)(rand() % 20 - 10) / 10; // Random velocity between -2.0 and 2.0
        particles[i].vy = (float)(rand() % 20 - 10) / 10; // Random velocity between -2.0 and 2.0
    }
}

void update_particles(Particle particles[]) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].vx += 0; // No horizontal acceleration
        particles[i].vy += GRAVITY; // Apply gravity
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;

        // Bounce off walls
        if (particles[i].x < 0 || particles[i].x >= WIDTH) {
            particles[i].vx = -particles[i].vx; // Reflect velocity
        }
        
        // Bounce off the floor/ceiling
        if (particles[i].y < 0 || particles[i].y >= HEIGHT) {
            particles[i].vy = -particles[i].vy; // Reflect velocity
        }

        // Ensure particles stay within bounds
        if (particles[i].x < 0) particles[i].x = 0;
        if (particles[i].x >= WIDTH) particles[i].x = WIDTH - 1;
        if (particles[i].y < 0) particles[i].y = 0;
        if (particles[i].y >= HEIGHT) particles[i].y = HEIGHT - 1;
    }
}

void draw(Particle particles[]) {
    char screen[HEIGHT][WIDTH];

    // Clear the screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = ' ';
        }
    }

    // Draw particles
    for (int i = 0; i < NUM_PARTICLES; i++) {
        int x = (int)(particles[i].x);
        int y = (int)(particles[i].y);
        if (y < HEIGHT && x < WIDTH) {
            screen[y][x] = '*'; // Particle representation
        }
    }

    // Print the screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(screen[i][j]);
        }
        putchar('\n');
    }
}

int main() {
    Particle particles[NUM_PARTICLES];
    srand(time(NULL)); // Initialize random seed
    initialize_particles(particles);

    // Main simulation loop
    while (1) {
        draw(particles);
        update_particles(particles);
        usleep((int)(TIME_STEP * 1000000)); // Convert seconds to microseconds
        system("clear"); // Clear the terminal screen for the next frame
    }

    return 0;
}