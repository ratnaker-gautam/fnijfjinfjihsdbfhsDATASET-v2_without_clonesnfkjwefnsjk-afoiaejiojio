//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 24
#define GRAVITY 0.2
#define BOUNCE 0.9
#define MAX_PARTICLES 100
#define TERMINAL_VELOCITY 15

typedef struct {
    float x, y;
    float vx, vy;
    char symbol;
} Particle;

void initialize_particle(Particle *p, float x, float y, float vx, float vy, char symbol) {
    p->x = x;
    p->y = y;
    p->vx = vx;
    p->vy = vy;
    p->symbol = symbol;
}

void update_particle(Particle *p) {
    p->vx *= BOUNCE; // Apply bounce factor to velocity
    p->vy += GRAVITY; 
    if (p->vy > TERMINAL_VELOCITY) {
        p->vy = TERMINAL_VELOCITY; // Limit terminal velocity
    }
    p->x += p->vx;
    p->y += p->vy;

    // Bounce off floor and ceiling
    if (p->y >= HEIGHT - 1) {
        p->y = HEIGHT - 1;
        p->vy = -p->vy * BOUNCE; // Reverse velocity
    } else if (p->y < 0) {
        p->y = 0;
        p->vy = -p->vy * BOUNCE; // Reverse velocity
    }

    // Wrap around horizontally
    if (p->x >= WIDTH) {
        p->x = 0;
    } else if (p->x < 0) {
        p->x = WIDTH - 1;
    }
}

void draw(Particle particles[], int n) {
    char screen[HEIGHT][WIDTH];
    // Clear the screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = ' ';
        }
    }

    // Draw particles
    for (int i = 0; i < n; i++) {
        int x = (int)round(particles[i].x);
        int y = (int)round(particles[i].y);
        if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
            screen[y][x] = particles[i].symbol;
        }
    }

    // Display the screen
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(screen[i][j]);
        }
        putchar('\n');
    }
}

int main() {
    Particle particles[MAX_PARTICLES];
    srand(time(NULL));

    // Initialize particles with random positions and velocities
    for (int i = 0; i < MAX_PARTICLES; i++) {
        float x = rand() % WIDTH;
        float y = rand() % (HEIGHT / 2); // Start above the middle of the screen
        float vx = ((float)rand() / RAND_MAX * 2 - 1); // Random velocity in [-1, 1]
        float vy = ((float)rand() / RAND_MAX * -1.5); // Random upward velocity
        initialize_particle(&particles[i], x, y, vx, vy, '*');
    }

    // Main loop
    while (1) {
        for (int i = 0; i < MAX_PARTICLES; i++) {
            update_particle(&particles[i]);
        }
        draw(particles, MAX_PARTICLES);
        usleep(50000); // Sleep to control the frame rate
    }

    return 0;
}