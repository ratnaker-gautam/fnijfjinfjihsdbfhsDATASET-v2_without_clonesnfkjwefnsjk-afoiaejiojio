//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 20
#define NUM_PARTICLES 5
#define GRAVITY 0.1

typedef struct {
    float x, y;     // Position
    float vx, vy;   // Velocity
    char symbol;    // Representing particle
} Particle;

void init_particles(Particle particles[], int num) {
    for(int i = 0; i < num; i++) {
        particles[i].x = rand() % WIDTH;
        particles[i].y = rand() % HEIGHT;
        particles[i].vx = (rand() % 100 / 50.0) - 1; // Random speed between -1 and 1
        particles[i].vy = (rand() % 100 / 50.0) - 1; // Random speed between -1 and 1
        particles[i].symbol = '*'; // Representation of the particle
    }
}

void update_particles(Particle particles[], int num) {
    for(int i = 0; i < num; i++) {
        // Update velocity with gravity
        particles[i].vy += GRAVITY;
        
        // Update position
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;

        // Collision with the ground
        if (particles[i].y >= HEIGHT) {
            particles[i].y = HEIGHT; // No going below ground
            particles[i].vy *= -0.7;  // Bounce back with energy loss
        }
        // Collision with walls
        if (particles[i].x < 0) {
            particles[i].x = 0;
            particles[i].vx *= -1; // Reflect
        }
        else if (particles[i].x >= WIDTH) {
            particles[i].x = WIDTH - 1;
            particles[i].vx *= -1; // Reflect
        }
    }
}

void draw(Particle particles[], int num) {
    char grid[HEIGHT][WIDTH + 1];

    // Clear grid
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = ' ';
        }
        grid[y][WIDTH] = '\0'; // Null-terminate each row
    }

    // Place particles
    for (int i = 0; i < num; i++) {
        int x = (int)particles[i].x;
        int y = (int)particles[i].y;
        if (y < HEIGHT) {
            grid[y][x] = particles[i].symbol; // Draw particle
        }
    }

    // Print grid
    for (int y = 0; y < HEIGHT; y++) {
        printf("%s\n", grid[y]);
    }
}

int main() {
    srand(time(NULL)); // Seed for randomness
    Particle particles[NUM_PARTICLES];
    init_particles(particles, NUM_PARTICLES);

    while (1) {
        system("clear"); // Clear the terminal
        update_particles(particles, NUM_PARTICLES);
        draw(particles, NUM_PARTICLES);
        usleep(100000); // Sleep for 100ms
    }

    return 0;
}