//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define GRAVITY 9.81
#define TIME_STEP 0.01
#define MAX_PARTICLES 100

typedef struct {
    float x, y;
    float vx, vy;
    float mass;
} Particle;

// Function to initialize a particle
void init_particle(Particle* p, float x, float y, float vx, float vy, float mass) {
    p->x = x;
    p->y = y;
    p->vx = vx;
    p->vy = vy;
    p->mass = mass;
}

// Function to update the position of the particle
void update_particle(Particle* p) {
    p->vy -= GRAVITY * TIME_STEP; // Update velocity with gravity
    p->x += p->vx * TIME_STEP;
    p->y += p->vy * TIME_STEP;

    // Handle collisions with the ground
    if (p->y < 0) {
        p->y = 0;
        p->vy *= -0.7; // 70% energy loss on bounce
    }
}

// Function to render particles as ASCII art
void render(const Particle* particles, int count) {
    system("clear"); // Clear the terminal screen
    char screen[HEIGHT][WIDTH];

    // Initialize screen with spaces
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = ' ';
        }
    }

    // Draw particles
    for (int i = 0; i < count; i++) {
        int x = (int)particles[i].x;
        int y = (int)particles[i].y;
        if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
            screen[HEIGHT - 1 - y][x] = '*'; // Flip y-axis for terminal rendering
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
    srand(time(NULL));
    Particle particles[MAX_PARTICLES];
    int particle_count = 0;

    // Create initial particles
    for (int i = 0; i < MAX_PARTICLES; i++) {
        float x = rand() % WIDTH;
        float y = rand() % HEIGHT;
        float vx = (rand() % 200 - 100) / 100.0f; // Random velocity between -1 and 1
        float vy = (rand() % 200 - 100) / 100.0f; // Random velocity between -1 and 1
        float mass = 1.0f; // Constant mass
        init_particle(&particles[i], x, y, vx, vy, mass);
        particle_count++;
    }

    // Main simulation loop
    while (1) {
        render(particles, particle_count);
        for (int i = 0; i < particle_count; i++) {
            update_particle(&particles[i]);
        }
        usleep(100000); // Sleep for 100 ms for smoother rendering
    }

    return 0;
}