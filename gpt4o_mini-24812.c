//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20
#define G 9.81 // Acceleration due to gravity
#define TIME_STEP 0.05 // Time increment for the simulation
#define MAX_PARTICLES 100

typedef struct {
    double x, y; // Position
    double vx, vy; // Velocity
    double radius; // Radius of the particle
} Particle;

Particle particles[MAX_PARTICLES];
int particleCount = 0;

void initParticle(Particle *p, double x, double y, double vx, double vy, double radius) {
    p->x = x;
    p->y = y;
    p->vx = vx;
    p->vy = vy;
    p->radius = radius;
}

void updateParticle(Particle *p) {
    // Update velocity due to gravity
    p->vy += G * TIME_STEP;

    // Update position
    p->x += p->vx * TIME_STEP;
    p->y += p->vy * TIME_STEP;

    // Simple boundary reflection
    if (p->x < 0 || p->x > WIDTH) {
        p->vx = -p->vx;
        p->x = p->x < 0 ? 0 : WIDTH; // reset position if going out of bounds
    }
    if (p->y > HEIGHT) {
        p->vy = -p->vy * 0.9; // lose energy on bounce
        p->y = HEIGHT; // reset position
    }

    if (p->y < 0) {
        p->vy = -p->vy;
        p->y = 0; // reset position
    }
}

void drawParticles() {
    char screen[HEIGHT][WIDTH + 1]; // +1 for the null-terminator
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            screen[i][j] = ' ';
        }
        screen[i][WIDTH] = '\0'; // Null-terminate each row
    }

    for (int i = 0; i < particleCount; ++i) {
        int x = (int)round(particles[i].x);
        int y = (int)round(HEIGHT - particles[i].y - 1); // Invert y-axis for display
        if (y >= 0 && y < HEIGHT && x >= 0 && x < WIDTH) {
            screen[y][x] = 'O'; // Draw particle
        }
    }

    for (int i = 0; i < HEIGHT; ++i) {
        printf("%s\n", screen[i]);
    }
}

void clearScreen() {
    printf("\033[H\033[J"); // ANSI escape code to clear the screen
}

int main() {
    srand((unsigned int)time(NULL)); // Seed random number generator

    // Initialize particles
    for (int i = 0; i < MAX_PARTICLES; i++) {
        initParticle(&particles[i],
                     rand() % WIDTH,
                     rand() % (HEIGHT / 2) + 1, // Above ground
                     (rand() % 5) - 2, // Random horizontal velocity
                     0, // Initial vertical velocity
                     0.5);
    }
    particleCount = MAX_PARTICLES;

    double totalTime = 0.0;
    while (totalTime < 20.0) {
        clearScreen();
        for (int i = 0; i < particleCount; i++) {
            updateParticle(&particles[i]);
        }
        drawParticles();
        totalTime += TIME_STEP;
        usleep(50000); // Sleep for 50ms
    }

    return 0;
}