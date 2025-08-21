//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define WIDTH 50
#define HEIGHT 20
#define GRAVITY 0.1
#define TIME_STEP 0.1
#define PARTICLE_COUNT 5

typedef struct {
    float x, y;
    float vx, vy;
    char symbol;
} Particle;

void initialize_particles(Particle *particles) {
    for (int i = 0; i < PARTICLE_COUNT; i++) {
        particles[i].x = rand() % WIDTH;
        particles[i].y = rand() % HEIGHT / 2; // Starting above ground
        particles[i].vx = (rand() % 3 - 1) * 0.5; // Random horizontal velocity
        particles[i].vy = (rand() % 3) * 0.5; // Random upward velocity
        particles[i].symbol = '*';
    }
}

void update_particles(Particle *particles) {
    for (int i = 0; i < PARTICLE_COUNT; i++) {
        particles[i].vy -= GRAVITY; // Apply gravity
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;
        
        if (particles[i].y >= HEIGHT) {
            particles[i].y = HEIGHT - 1; // Reset to ground level
            particles[i].vy = 0; // Stop velocity upon landing
        } else if (particles[i].y < 0) {
            particles[i].y = 0; // Prevent going off the screen
            particles[i].vy = 0; // Stop upward motion
        }

        if (particles[i].x >= WIDTH) {
            particles[i].x = WIDTH - 1; // Reflect off right edge
            particles[i].vx *= -1; // Reverse direction
        } else if (particles[i].x < 0) {
            particles[i].x = 0; // Prevent going off the left edge
            particles[i].vx *= -1; // Reverse direction
        }
    }
}

void draw_scene(Particle *particles) {
    char screen[HEIGHT][WIDTH + 1];

    // Clear the screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = ' ';
        }
        screen[i][WIDTH] = '\0'; // Null-terminate the string
    }

    // Draw particles
    for (int i = 0; i < PARTICLE_COUNT; i++) {
        int x = (int) particles[i].x;
        int y = HEIGHT - (int) particles[i].y - 1; // Flip Y axis

        if (y >= 0 && y < HEIGHT && x >= 0 && x < WIDTH) {
            screen[y][x] = particles[i].symbol; // Render particle
        }
    }

    // Display the screen
    for (int i = 0; i < HEIGHT; i++) {
        printf("%s\n", screen[i]);
    }
    printf("Press Ctrl+C to exit.\n");
}

int main() {
    Particle particles[PARTICLE_COUNT];
    initialize_particles(particles);

    while (1) {
        draw_scene(particles);
        update_particles(particles);
        usleep(100000); // Sleep for 0.1 seconds
        printf("\033[H\033[J"); // Clear screen before next frame
    }

    return 0;
}