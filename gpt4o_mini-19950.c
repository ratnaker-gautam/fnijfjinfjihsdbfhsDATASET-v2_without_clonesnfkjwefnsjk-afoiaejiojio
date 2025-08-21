//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 20
#define GRAVITY 9.81
#define TIME_STEP 0.1
#define MAX_PARTICLES 100

typedef struct {
    double x, y; // Position
    double vx, vy; // Velocity
    char symbol; // Display symbol
} Particle;

void initialize_particle(Particle *p, double x, double y, double vx, double vy, char symbol) {
    p->x = x;
    p->y = y;
    p->vx = vx;
    p->vy = vy;
    p->symbol = symbol;
}

void update_particle(Particle *p) {
    // Update velocity with gravity
    p->vy -= GRAVITY * TIME_STEP;
    
    // Update position
    p->x += p->vx * TIME_STEP;
    p->y += p->vy * TIME_STEP;

    // Bounce off the ground
    if (p->y <= 0) {
        p->y = -p->y; // Reflect particle off the ground
        p->vy = -p->vy; // Reverse vertical velocity
    }
}

void render(Particle particles[], int num_particles) {
    char screen[HEIGHT][WIDTH + 1]; // +1 for null terminator
    memset(screen, ' ', sizeof(screen));
    
    for (int i = 0; i < num_particles; i++) {
        int x = (int)(particles[i].x);
        int y = (int)(particles[i].y);
        
        if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
            screen[HEIGHT - 1 - y][x] = particles[i].symbol; 
        }
    }
    
    // Print the screen
    for (int i = 0; i < HEIGHT; i++) {
        screen[i][WIDTH] = '\0'; // Null terminate each row
        printf("%s\n", screen[i]);
    }
}

int main() {
    Particle particles[MAX_PARTICLES];
    int num_particles = 0;

    // Initialize particles
    for (int i = 0; i < 5; i++) {
        initialize_particle(&particles[num_particles++], rand() % WIDTH, rand() % HEIGHT + 10, 
                           (rand() % 20 - 10) / 5.0, (rand() % 15 + 5) / 5.0, '*');
    }

    // Simulation loop
    while (1) {
        printf("\033[H\033[J"); // Clear screen

        // Update and render particles
        for (int i = 0; i < num_particles; i++) {
            update_particle(&particles[i]);
        }
        render(particles, num_particles);
        
        usleep(100000); // Sleep for 0.1 seconds
    }

    return 0;
}