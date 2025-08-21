//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PARTICLES 1000
#define WINDOW_WIDTH 80
#define WINDOW_HEIGHT 24
#define TIME_STEP 0.01

typedef struct {
    float x, y; // Position
    float vx, vy; // Velocity
    float ax, ay; // Acceleration
} Particle;

typedef struct {
    Particle particles[MAX_PARTICLES];
    int count;
} ParticleSystem;

void initialize_particle(Particle *p) {
    p->x = (float)(rand() % WINDOW_WIDTH);
    p->y = (float)(rand() % WINDOW_HEIGHT);
    p->vx = (float)(rand() % 5 - 2);
    p->vy = (float)(rand() % 5 - 2);
    p->ax = 0.0f;
    p->ay = 0.0f;
}

void initialize_system(ParticleSystem *system, int count) {
    system->count = count > MAX_PARTICLES ? MAX_PARTICLES : count;
    for (int i = 0; i < system->count; i++) {
        initialize_particle(&system->particles[i]);
    }
}

void update_particle(Particle *p) {
    p->vx += p->ax * TIME_STEP;
    p->vy += p->ay * TIME_STEP;
    p->x += p->vx * TIME_STEP;
    p->y += p->vy * TIME_STEP;

    // Boundary conditions
    if (p->x < 0 || p->x >= WINDOW_WIDTH) p->vx *= -1; 
    if (p->y < 0 || p->y >= WINDOW_HEIGHT) p->vy *= -1; 
}

void update_system(ParticleSystem *system) {
    for (int i = 0; i < system->count; i++) {
        update_particle(&system->particles[i]);
    }
}

void render_system(const ParticleSystem *system) {
    char screen[WINDOW_HEIGHT][WINDOW_WIDTH];
    
    // Clear the screen
    for (int y = 0; y < WINDOW_HEIGHT; y++) {
        for (int x = 0; x < WINDOW_WIDTH; x++) {
            screen[y][x] = ' ';
        }
    }

    // Draw the particles
    for (int i = 0; i < system->count; i++) {
        int x = (int)system->particles[i].x;
        int y = (int)system->particles[i].y;
        if (y >= 0 && y < WINDOW_HEIGHT && x >= 0 && x < WINDOW_WIDTH) {
            screen[y][x] = '*';
        }
    }

    // Display the screen
    printf("\033[H\033[J"); // Clear the terminal
    for (int y = 0; y < WINDOW_HEIGHT; y++) {
        for (int x = 0; x < WINDOW_WIDTH; x++) {
            putchar(screen[y][x]);
        }
        putchar('\n');
    }
}

int main() {
    srand(time(NULL));
    
    ParticleSystem system;
    initialize_system(&system, 100);

    while (1) {
        update_system(&system);
        render_system(&system);
        usleep(10000);  // Sleep for 10 milliseconds
    }

    return 0;
}