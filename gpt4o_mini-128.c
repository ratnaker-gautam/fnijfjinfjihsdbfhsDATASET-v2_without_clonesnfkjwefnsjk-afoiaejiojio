//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_PARTICLES 10

typedef struct {
    double x, y;
    double vx, vy;
} Particle;

void initialize_particles(Particle *particles);
void update_particles(Particle *particles);
void draw_particles(Particle *particles);
void clear_screen();

int main() {
    Particle particles[NUM_PARTICLES];
    initialize_particles(particles);

    while (1) {
        clear_screen();
        update_particles(particles);
        draw_particles(particles);
        usleep(200000); // 200ms delay
    }

    return 0;
}

void initialize_particles(Particle *particles) {
    srand(time(NULL));

    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % WIDTH;
        particles[i].y = rand() % HEIGHT;
        particles[i].vx = (rand() % 5 - 2) / 10.0; // Velocity range [-0.2, 0.2]
        particles[i].vy = (rand() % 5 - 2) / 10.0; // Velocity range [-0.2, 0.2]
    }
}

void update_particles(Particle *particles) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;

        if (particles[i].x < 0 || particles[i].x >= WIDTH) {
            particles[i].vx = -particles[i].vx;
        }
        if (particles[i].y < 0 || particles[i].y >= HEIGHT) {
            particles[i].vy = -particles[i].vy;
        }
    }
}

void draw_particles(Particle *particles) {
    char grid[HEIGHT][WIDTH + 1];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = ' ';
        }
        grid[i][WIDTH] = '\0'; // Null-terminate the string
    }

    for (int i = 0; i < NUM_PARTICLES; i++) {
        int x = (int)(particles[i].x);
        int y = (int)(particles[i].y);
        
        if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
            grid[y][x] = '*'; // Draw particle
        }
    }

    for (int i = 0; i < HEIGHT; i++) {
        printf("%s\n", grid[i]);
    }
}

void clear_screen() {
    // ANSI escape code to clear the screen
    printf("\033[H\033[J");
}