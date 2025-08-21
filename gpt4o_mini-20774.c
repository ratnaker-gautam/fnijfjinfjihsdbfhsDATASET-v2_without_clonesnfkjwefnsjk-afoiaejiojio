//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 800
#define HEIGHT 600
#define NUM_PARTICLES 100

typedef struct {
    float x, y;
    float vx, vy;
    bool is_moving;
} Particle;

void init_particle(Particle* p, float x, float y) {
    p->x = x;
    p->y = y;
    p->vx = ((float)rand() / RAND_MAX) * 2.0f - 1.0f; // Random speed in x
    p->vy = ((float)rand() / RAND_MAX) * 2.0f - 1.0f; // Random speed in y
    p->is_moving = true;
}

void update_particle(Particle* p) {
    if (p->is_moving) {
        p->x += p->vx;
        p->y += p->vy;

        // Boundary conditions
        if (p->x <= 0 || p->x >= WIDTH) {
            p->vx *= -1;
            p->is_moving = false; // Stop the particle in surrealism
        }
        if (p->y <= 0 || p->y >= HEIGHT) {
            p->vy *= -1;
            p->is_moving = false; // Stop the particle in surrealism
        }
    }
}

void render_particles(Particle* particles) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        if (particles[i].is_moving) {
            printf("Particle %d: Position (%.2f, %.2f) with velocity (%.2f, %.2f)\n", 
                    i, particles[i].x, particles[i].y, particles[i].vx, particles[i].vy);
        } else {
            printf("Particle %d: A still spirit at (%.2f, %.2f)\n", 
                    i, particles[i].x, particles[i].y);
        }
    }
}

void reset_particle(Particle* p) {
    p->is_moving = true;
    p->x = WIDTH / 2 + (rand() % 100 - 50);
    p->y = HEIGHT / 2 + (rand() % 100 - 50);
    p->vx = ((float)rand() / RAND_MAX) * 2.0f - 1.0f;
    p->vy = ((float)rand() / RAND_MAX) * 2.0f - 1.0f;
}

int main() {
    srand(time(NULL));

    Particle particles[NUM_PARTICLES];
    for (int i = 0; i < NUM_PARTICLES; i++) {
        init_particle(&particles[i], rand() % WIDTH, rand() % HEIGHT);
    }

    for (int step = 0; step < 100; step++) {
        printf("Step %d: Surrealist Symphony of Motion\n", step);
        render_particles(particles);
        
        for (int i = 0; i < NUM_PARTICLES; i++) {
            update_particle(&particles[i]);
            if (!particles[i].is_moving && step % 10 == 0) {
                reset_particle(&particles[i]); // Reintroduce the still spirit
            }
        }

        printf("\n");
        usleep(200000); // Slow down the simulation for effect
    }

    printf("The dance of particles has reached a quiet end...\n");
    return 0;
}