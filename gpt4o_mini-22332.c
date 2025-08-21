//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_PARTICLES 10
#define GRAVITY 0.1

typedef struct {
    float x;
    float y;
    float vx;
    float vy;
} Particle;

void initialize_particles(Particle particles[], int count) {
    for (int i = 0; i < count; i++) {
        particles[i].x = rand() % WIDTH;
        particles[i].y = rand() % HEIGHT;
        particles[i].vx = ((rand() % 100) / 100.0f) * 2 - 1; // Random vx between -1 and 1
        particles[i].vy = ((rand() % 100) / 100.0f) * 2 - 1; // Random vy between -1 and 1
    }
}

void update_particles(Particle particles[], int count) {
    for (int i = 0; i < count; i++) {
        particles[i].vx += (rand() % 3 - 1) * 0.01; // Introduce random acceleration
        particles[i].vy += (rand() % 3 - 1) * 0.01; // Introduce random acceleration

        particles[i].vy += GRAVITY; // Apply gravity

        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;

        // Bounce off walls
        if (particles[i].x < 0 || particles[i].x >= WIDTH) {
            particles[i].vx *= -1; // Reverse x velocity
        }
        if (particles[i].y < 0 || particles[i].y >= HEIGHT) {
            particles[i].vy *= -1; // Reverse y velocity
        }

        // Keep particles within bounds
        if (particles[i].x < 0) particles[i].x = 0;
        if (particles[i].x >= WIDTH) particles[i].x = WIDTH - 1;
        if (particles[i].y < 0) particles[i].y = 0;
        if (particles[i].y >= HEIGHT) particles[i].y = HEIGHT - 1;
    }
}

void render(Particle particles[], int count) {
    char screen[HEIGHT][WIDTH + 1];

    // Clear screen buffer
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = ' ';
        }
        screen[i][WIDTH] = '\0'; // Null terminate each line
    }

    // Draw particles
    for (int i = 0; i < count; i++) {
        int x = (int)particles[i].x;
        int y = (int)particles[i].y;
        if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
            screen[y][x] = '*';
        }
    }

    // Display the screen
    for (int i = 0; i < HEIGHT; i++) {
        printf("%s\n", screen[i]);
    }
}

int main() {
    Particle particles[NUM_PARTICLES];
    srand(time(NULL));

    initialize_particles(particles, NUM_PARTICLES);

    while (1) {
        system("clear"); // Clear the screen (Linux command)
        render(particles, NUM_PARTICLES);
        update_particles(particles, NUM_PARTICLES);
        usleep(50000); // Sleep for a short duration to control frame rate
    }

    return 0;
}