//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define GRAVITY 9.8
#define WORLD_SIZE 10

typedef struct {
    float x, y;
} particle_t;

typedef struct {
    particle_t particles[WORLD_SIZE];
} world_t;

void init_world(world_t *world) {
    for (int i = 0; i < WORLD_SIZE; i++) {
        world->particles[i].x = (float)rand() / RAND_MAX * WORLD_SIZE;
        world->particles[i].y = (float)rand() / RAND_MAX * WORLD_SIZE;
    }
}

void update_world(world_t *world, float dt) {
    for (int i = 0; i < WORLD_SIZE; i++) {
        float grav_x = world->particles[i].x;
        float grav_y = world->particles[i].y;
        float new_x = grav_x + (GRAVITY * dt) * cos(world->particles[i].y);
        float new_y = grav_y + (GRAVITY * dt) * sin(world->particles[i].x);
        world->particles[i].x = new_x;
        world->particles[i].y = new_y;
    }
}

void draw_world(world_t *world) {
    for (int i = 0; i < WORLD_SIZE; i++) {
        printf("Particle %d: (%.2f, %.2f)\n", i, world->particles[i].x, world->particles[i].y);
    }
}

int main() {
    world_t world;
    init_world(&world);

    for (int i = 0; i < 1000; i++) {
        update_world(&world, 0.01);
        draw_world(&world);
    }

    return 0;
}