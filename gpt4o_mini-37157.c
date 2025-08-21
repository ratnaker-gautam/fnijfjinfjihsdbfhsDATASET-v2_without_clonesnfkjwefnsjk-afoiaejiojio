//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 50
#define HEIGHT 20
#define PARTICLE_COUNT 5

typedef struct {
    int x;
    int y;
    int velocityX;
    int velocityY;
} Particle;

void initializeParticles(Particle particles[], int count);
void moveParticles(Particle particles[], int count);
void drawParticles(Particle particles[], int count);
void clearScreen();

int main() {
    srand(time(NULL));
    Particle particles[PARTICLE_COUNT];

    initializeParticles(particles, PARTICLE_COUNT);

    while (true) {
        clearScreen();
        moveParticles(particles, PARTICLE_COUNT);
        drawParticles(particles, PARTICLE_COUNT);
        usleep(100000); // To control the speed of the simulation
    }

    return 0;
}

void initializeParticles(Particle particles[], int count) {
    for (int i = 0; i < count; i++) {
        particles[i].x = rand() % WIDTH;
        particles[i].y = rand() % HEIGHT;
        particles[i].velocityX = (rand() % 3) - 1; // Random velocity: -1, 0, or 1
        particles[i].velocityY = (rand() % 3) - 1; // Random velocity: -1, 0, or 1
    }
}

void moveParticles(Particle particles[], int count) {
    for (int i = 0; i < count; i++) {
        particles[i].x += particles[i].velocityX;
        particles[i].y += particles[i].velocityY;

        // Boundary conditions
        if (particles[i].x < 0 || particles[i].x >= WIDTH) {
            particles[i].velocityX *= -1; // Reverse direction on x-axis
        }
        if (particles[i].y < 0 || particles[i].y >= HEIGHT) {
            particles[i].velocityY *= -1; // Reverse direction on y-axis
        }
    }
}

void drawParticles(Particle particles[], int count) {
    char canvas[HEIGHT][WIDTH];
    
    // Clear the canvas
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = ' ';
        }
    }

    // Draw each particle
    for (int i = 0; i < count; i++) {
        if (particles[i].y >= 0 && particles[i].y < HEIGHT && 
            particles[i].x >= 0 && particles[i].x < WIDTH) {
            canvas[particles[i].y][particles[i].x] = '*';
        }
    }

    // Output the canvas to the console
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(canvas[y][x]);
        }
        putchar('\n');
    }
}

void clearScreen() {
    // ANSI escape code to clear the screen
    printf("\033[H\033[J");
}