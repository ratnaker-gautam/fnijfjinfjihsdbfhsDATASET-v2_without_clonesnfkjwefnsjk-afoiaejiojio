//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>
#include <time.h>

#define MAX_PARTICLES 1000
#define WIDTH 80
#define HEIGHT 24
#define GRAVITY 0.1f

typedef struct {
    float x, y;
    float vx, vy;
} Particle;

Particle particles[MAX_PARTICLES];
int particle_count = 0;

void init_particles() {
    srand(time(NULL));
    for (int i = 0; i < MAX_PARTICLES; i++) {
        particles[i].x = rand() % WIDTH;
        particles[i].y = rand() % HEIGHT;
        particles[i].vx = (rand() % 200 - 100) / 100.0f; // Random velocity
        particles[i].vy = (rand() % 200 - 100) / 100.0f; // Random velocity
        particle_count++;
    }
}

void update_particles() {
    for (int i = 0; i < particle_count; i++) {
        particles[i].vx += 0.0f; // Can add forces here
        particles[i].vy += GRAVITY; // Gravity effect
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;

        // Bounce off edges
        if (particles[i].x < 0 || particles[i].x >= WIDTH) {
            particles[i].vx *= -1;
        }
        if (particles[i].y < 0 || particles[i].y >= HEIGHT) {
            particles[i].vy *= -1;
            particles[i].y = particles[i].y < 0 ? 0 : HEIGHT - 1; // Keep inside bounds
        }
    }
}

void render() {
    system("clear"); // Clear the console (works in Linux)
    
    char screen[HEIGHT][WIDTH];
    
    // Clear the screen with blank spaces
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            screen[y][x] = ' ';
        }
    }
    
    // Draw particles
    for (int i = 0; i < particle_count; i++) {
        int x = (int)particles[i].x;
        int y = (int)particles[i].y;
        
        if (y >= 0 && y < HEIGHT && x >= 0 && x < WIDTH) {
            screen[y][x] = '*'; // Particle representation
        }
    }

    // Print the screen buffer
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(screen[y][x]);
        }
        putchar('\n');
    }

    usleep(16666); // ~60 frames per second
}

int main() {
    init_particles();

    while (1) {
        update_particles();
        render();
    }

    return 0;
}