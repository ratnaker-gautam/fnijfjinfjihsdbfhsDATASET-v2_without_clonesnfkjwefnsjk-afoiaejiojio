//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h> // For usleep

#define WIDTH 50
#define HEIGHT 20
#define NUM_PARTICLES 5
#define GRAVITY 0.1

typedef struct {
    double x;
    double y;
    double vx;
    double vy;
} Particle;

void initialize_particles(Particle particles[], int count) {
    for (int i = 0; i < count; i++) {
        particles[i].x = rand() % WIDTH;
        particles[i].y = rand() % HEIGHT;
        particles[i].vx = (rand() % 100 / 100.0) - 0.5; // Random velocity in x
        particles[i].vy = (rand() % 100 / 100.0) - 0.5; // Random velocity in y
    }
}

void apply_gravity(Particle *particle) {
    double center_x = WIDTH / 2.0;
    double center_y = HEIGHT / 2.0;

    double dx = center_x - particle->x;
    double dy = center_y - particle->y;
    double distance = sqrt(dx * dx + dy * dy);

    if (distance > 0) {
        // Normalize direction and apply gravity
        particle->vx += (dx / distance) * GRAVITY;
        particle->vy += (dy / distance) * GRAVITY;
    }
}

void update_particles(Particle particles[], int count) {
    for (int i = 0; i < count; i++) {
        apply_gravity(&particles[i]); // Apply gravity
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;
        
        // Keep particles within bounds
        if (particles[i].x < 0) particles[i].x = 0;
        if (particles[i].x >= WIDTH) particles[i].x = WIDTH - 1;
        if (particles[i].y < 0) particles[i].y = 0;
        if (particles[i].y >= HEIGHT) particles[i].y = HEIGHT - 1;
    }
}

void render(const Particle particles[], int count) {
    char canvas[HEIGHT][WIDTH];

    // Clear the canvas
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = ' ';
        }
    }

    // Draw particles
    for (int i = 0; i < count; i++) {
        int x = (int)particles[i].x;
        int y = (int)particles[i].y;
        if (y < HEIGHT && x < WIDTH) {
            canvas[y][x] = '*';
        }
    }

    // Display the canvas
    printf("\033[H\033[J"); // Clear console
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(canvas[y][x]);
        }
        putchar('\n');
    }
}

int main() {
    Particle particles[NUM_PARTICLES];
    srand(time(NULL));

    initialize_particles(particles, NUM_PARTICLES);

    while (1) {
        render(particles, NUM_PARTICLES);
        update_particles(particles, NUM_PARTICLES);
        usleep(100000); // Sleep for 100ms
    }

    return 0;
}