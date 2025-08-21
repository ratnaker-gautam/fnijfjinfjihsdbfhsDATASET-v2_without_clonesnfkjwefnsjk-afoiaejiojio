//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define WIDTH 50
#define HEIGHT 20
#define NUM_PARTICLES 5
#define SPRING_CONSTANT 0.1
#define DAMPING 0.01
#define TIME_STEP 0.1

typedef struct {
    float x, y;
    float vx, vy;
} Particle;

void initialize_particles(Particle particles[]) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % WIDTH;
        particles[i].y = rand() % HEIGHT;
        particles[i].vx = 0;
        particles[i].vy = 0;
    }
}

void update_particle(Particle *p) {
    p->vx *= (1 - DAMPING);
    p->vy *= (1 - DAMPING);
    p->x += p->vx;
    p->y += p->vy;

    // Boundary conditions
    if (p->x < 0 || p->x >= WIDTH) p->vx *= -1;
    if (p->y < 0 || p->y >= HEIGHT) p->vy *= -1;
}

void apply_spring_force(Particle *p1, Particle *p2) {
    float dx = p2->x - p1->x;
    float dy = p2->y - p1->y;
    
    float distance = sqrt(dx * dx + dy * dy);
    if (distance < 1.0) return;

    float force = SPRING_CONSTANT * (distance - 3); // Rest length is 3
    float fx = (dx / distance) * force;
    float fy = (dy / distance) * force;

    p1->vx += fx;
    p1->vy += fy;
    p2->vx -= fx;
    p2->vy -= fy;
}

void clear_screen() {
    // ANSI escape code to clear the screen
    printf("\033[H\033[J");
}

void draw_particles(Particle particles[]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int found = 0;
            for (int j = 0; j < NUM_PARTICLES; j++) {
                if ((int)particles[j].x == x && (int)particles[j].y == y) {
                    // Color output
                    printf("\033[1;32mO\033[0m");
                    found = 1;
                    break;
                }
            }
            if (!found) {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    Particle particles[NUM_PARTICLES];
    srand(time(NULL));
    initialize_particles(particles);

    while (1) {
        clear_screen();
        for (int i = 0; i < NUM_PARTICLES; i++) {
            for (int j = i + 1; j < NUM_PARTICLES; j++) {
                apply_spring_force(&particles[i], &particles[j]);
            }
        }

        for (int i = 0; i < NUM_PARTICLES; i++) {
            update_particle(&particles[i]);
        }

        draw_particles(particles);
        usleep(100000); // Sleep for a short duration to slow down the loop
    }

    return 0;
}