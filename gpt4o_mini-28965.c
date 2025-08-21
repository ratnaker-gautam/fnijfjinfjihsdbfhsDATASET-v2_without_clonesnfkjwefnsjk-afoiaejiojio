//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_BODIES 10
#define GRAVITY_CONSTANT 0.1

typedef struct {
    char name[20];
    float mass; // The mass of the celestial body
    float x;    // Current x position
    float y;    // Current y position
    float vx;   // Current velocity in x
    float vy;   // Current velocity in y
} Body;

void init_bodies(Body bodies[], int count) {
    srand(time(NULL));
    for (int i = 0; i < count; i++) {
        sprintf(bodies[i].name, "Body%d", i + 1);
        bodies[i].mass = (rand() % 50 + 1); // Mass between 1 and 50
        bodies[i].x = (rand() % 100) - 50;  // Random position in a 100x100 space
        bodies[i].y = (rand() % 100) - 50;  // Random position in a 100x100 space
        bodies[i].vx = (rand() % 20 / 10.0) - 1; // Random velocity
        bodies[i].vy = (rand() % 20 / 10.0) - 1; // Random velocity
    }
}

void apply_gravity(Body *a, Body *b) {
    float dx = b->x - a->x;
    float dy = b->y - a->y;
    float distance = sqrt(dx * dx + dy * dy);

    if (distance < 1) distance = 1; // Avoid singularity

    float force = (GRAVITY_CONSTANT * a->mass * b->mass) / (distance * distance);
    float ax = force * (dx / distance) / a->mass;
    float ay = force * (dy / distance) / a->mass;

    a->vx += ax; // Update velocity
    a->vy += ay; // Update velocity
}

void update_positions(Body bodies[], int count) {
    for (int i = 0; i < count; i++) {
        bodies[i].x += bodies[i].vx;
        bodies[i].y += bodies[i].vy;
    }
}

void print_bodies(const Body bodies[], int count) {
    for (int i = 0; i < count; i++) {
        printf("%s - Position: (%.2f, %.2f) | Velocity: (%.2f, %.2f) | Mass: %.2f\n", 
            bodies[i].name, bodies[i].x, bodies[i].y, bodies[i].vx, bodies[i].vy, bodies[i].mass);
    }
    printf("\n");
}

int main() {
    Body bodies[MAX_BODIES];
    int num_bodies = MAX_BODIES;

    // Initiating surreal celestial bodies in an unpredictable universe
    init_bodies(bodies, num_bodies);
    printf("In this whimsical orbit of existence, celestial bodies are awakened:\n");
    print_bodies(bodies, num_bodies);

    int simulation_steps = 10; // Number of simulation steps
    for (int step = 0; step < simulation_steps; step++) {
        printf("Time flows backward in a surreal twist, step %d:\n", step + 1);

        // Apply gravity to each pair of bodies
        for (int i = 0; i < num_bodies; i++) {
            for (int j = i + 1; j < num_bodies; j++) {
                apply_gravity(&bodies[i], &bodies[j]);
            }
        }
        
        update_positions(bodies, num_bodies);
        print_bodies(bodies, num_bodies);
        
        // Time is a circle, but planets dance in spirals
        printf("Whirlwinds of dreams beckon the stars...\n\n");
    }

    printf("As the clock unwinds, surreal bodies intertwine, fading into the abyss...\n");
    return 0;
}