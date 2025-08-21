//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define GRAVITY 0.1
#define NUM_PARTICLES 5

typedef struct {
    float x, y;
    float vx, vy;
} Particle;

void initialize_particles(Particle particles[]) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % WIDTH;
        particles[i].y = rand() % HEIGHT;
        particles[i].vx = ((rand() % 100) / 100.0f) - 0.5f;  // Random velocity in x
        particles[i].vy = ((rand() % 100) / 100.0f) - 0.5f;  // Random velocity in y
    }
}

void update_position(Particle *p) {
    p->vy += GRAVITY; // Apply gravity
    p->x += p->vx;
    p->y += p->vy;

    // Bounce off the walls
    if (p->x < 0 || p->x >= WIDTH) {
        p->vx = -p->vx;
    }
    if (p->y >= HEIGHT) {
        p->vy = -p->vy * 0.9; // Dampen the bounce
        p->y = HEIGHT - 1; // Keep it within bounds
    } else if (p->y < 0) {
        p->vy = -p->vy;
    }
}

void clear_screen() {
    printf("\033[H\033[J");  // ANSI escape code to clear screen
}

void draw_particles(Particle particles[]) {
    char screen[HEIGHT][WIDTH];

    // Clear the screen buffer
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = ' ';
        }
    }

    // Draw particles
    for (int i = 0; i < NUM_PARTICLES; i++) {
        int x = (int)(particles[i].x);
        int y = (int)(particles[i].y);
        if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
            screen[y][x] = '*';
        }
    }

    // Render the screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(screen[i][j]);
        }
        putchar('\n');
    }
}

int main() {
    Particle particles[NUM_PARTICLES];
    initialize_particles(particles);

    while (1) {
        clear_screen();
        draw_particles(particles);
        for (int i = 0; i < NUM_PARTICLES; i++) {
            update_position(&particles[i]);
        }
        usleep(100000); // Sleep for 0.1 seconds
    }

    return 0;
}