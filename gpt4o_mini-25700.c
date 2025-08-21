//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_PARTICLES 5
#define GRAVITY_CONSTANT 0.1
#define TIME_STEP 100000

typedef struct {
    float x;
    float y;
    float vx;
    float vy;
} Particle;

Particle particles[NUM_PARTICLES];

void init_particles() {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % WIDTH;
        particles[i].y = rand() % HEIGHT;
        particles[i].vx = ((float)rand() / RAND_MAX - 0.5) * 2;
        particles[i].vy = ((float)rand() / RAND_MAX - 0.5) * 2;
    }
}

void update_particles() {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        float fx = 0;
        float fy = 0;
        
        for (int j = 0; j < NUM_PARTICLES; j++) {
            if (i != j) {
                float dx = particles[j].x - particles[i].x;
                float dy = particles[j].y - particles[i].y;
                float distance = sqrt(dx * dx + dy * dy) + 1; // avoid division by zero

                // Calculate the gravitational force
                float force = GRAVITY_CONSTANT / (distance * distance);
                fx += force * (dx / distance);
                fy += force * (dy / distance);
            }
        }
        
        particles[i].vx += fx;
        particles[i].vy += fy;

        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;

        // Keep particles within bounds
        if (particles[i].x < 0 || particles[i].x >= WIDTH) particles[i].vx = -particles[i].vx;
        if (particles[i].y < 0 || particles[i].y >= HEIGHT) particles[i].vy = -particles[i].vy;
    }
}

void draw_world() {
    char grid[HEIGHT][WIDTH];
    
    // Clear the grid
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = ' ';
        }
    }

    // Place particles on the grid
    for (int i = 0; i < NUM_PARTICLES; i++) {
        int x = (int)(particles[i].x);
        int y = (int)(particles[i].y);
        if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
            grid[y][x] = 'O'; // Particle representation
        }
    }

    // Print the grid
    printf("\033[H\033[J"); // Clear screen
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(grid[y][x]);
        }
        putchar('\n');
    }
    fflush(stdout);
}

int main() {
    srand(time(NULL));
    init_particles();

    while (1) {
        update_particles();
        draw_world();
        usleep(TIME_STEP); // create a delay for visualization
    }

    return 0;
}