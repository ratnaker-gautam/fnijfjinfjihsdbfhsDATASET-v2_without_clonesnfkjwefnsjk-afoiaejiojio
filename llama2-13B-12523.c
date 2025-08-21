//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRAVITY 9.8
#define WORLD_SIZE 100

typedef struct {
    int x;
    int y;
} particle_t;

typedef struct {
    particle_t particles[WORLD_SIZE];
} world_t;

void init_world(world_t *world) {
    int i;
    for (i = 0; i < WORLD_SIZE; i++) {
        world->particles[i].x = i % WORLD_SIZE;
        world->particles[i].y = i / WORLD_SIZE;
    }
}

void update_world(world_t *world, int step) {
    int i, j;
    for (i = 0; i < WORLD_SIZE; i++) {
        for (j = 0; j < WORLD_SIZE; j++) {
            world->particles[i * WORLD_SIZE + j].y += GRAVITY * (world->particles[i * WORLD_SIZE + j].x - world->particles[i * WORLD_SIZE + j - 1].x);
            world->particles[i * WORLD_SIZE + j].x += world->particles[i * WORLD_SIZE + j].y;
        }
    }
}

void draw_world(world_t *world) {
    int i, j;
    for (i = 0; i < WORLD_SIZE; i++) {
        for (j = 0; j < WORLD_SIZE; j++) {
            printf("%3d", world->particles[i * WORLD_SIZE + j].x);
            printf(" %3d", world->particles[i * WORLD_SIZE + j].y);
        }
        printf("\n");
    }
}

int main() {
    world_t world;
    init_world(&world);

    int step = 0;
    while (1) {
        update_world(&world, step);
        draw_world(&world);
        step++;
    }

    return 0;
}