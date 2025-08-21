//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20
#define MAX_PARTICLES 100
#define GRAVITY 0.2

typedef struct {
    float x, y;   // Position
    float vx, vy; // Velocity
    char symbol;  // Representation on the screen
} Particle;

void initialize_particle(Particle *p, char symbol) {
    p->x = rand() % WIDTH; // Random X position
    p->y = rand() % HEIGHT; // Random Y position
    p->vx = (rand() % 20 - 10) / 10.0; // Random horizontal velocity
    p->vy = (rand() % 20 - 10) / 10.0; // Random vertical velocity
    p->symbol = symbol;
}

void update_particle(Particle *p) {
    // Update velocity with gravity
    p->vy += GRAVITY;

    // Update position
    p->x += p->vx;
    p->y += p->vy;

    // Bounce off walls
    if (p->x >= WIDTH) {
        p->x = WIDTH - 1;
        p->vx *= -0.9; // Lose some energy
    }
    if (p->x < 0) {
        p->x = 0;
        p->vx *= -0.9;
    }
    if (p->y >= HEIGHT) {
        p->y = HEIGHT - 1;
        p->vy *= -0.9;
    }
    if (p->y < 0) {
        p->y = 0;
        p->vy *= -0.9;
    }
}

void draw_frame(Particle *particles, int num_particles) {
    char screen[HEIGHT][WIDTH];
    
    // Clear screen
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            screen[y][x] = ' ';
        }
    }

    // Draw particles
    for (int i = 0; i < num_particles; i++) {
        int x = (int)particles[i].x;
        int y = (int)particles[i].y;
        if (y >= 0 && y < HEIGHT && x >= 0 && x < WIDTH) {
            screen[y][x] = particles[i].symbol;
        }
    }

    // Print the frame
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(screen[y][x]);
        }
        putchar('\n');
    }
    fflush(stdout);
}

int main() {
    Particle particles[MAX_PARTICLES];
    int num_particles = 10;
    char symbols[] = {'*', 'o', '@', '#', '+'};

    // Seed random number generator
    srand(time(NULL));

    // Initialize particles
    for (int i = 0; i < num_particles; i++) {
        initialize_particle(&particles[i], symbols[i % 5]);
    }

    // Simulation loop
    while (1) {
        draw_frame(particles, num_particles);
        for (int i = 0; i < num_particles; i++) {
            update_particle(&particles[i]);
        }
        usleep(100000); // Sleep for 100ms
    }

    return 0;
}