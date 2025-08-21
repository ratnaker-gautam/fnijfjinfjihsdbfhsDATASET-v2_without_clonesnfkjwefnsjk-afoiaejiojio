//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define GRAVITY 9.8
#define WORLD_SIZE 1000
#define BODY_COUNT 10

typedef struct {
    float mass;
    float position[3];
    float velocity[3];
    float acceleration[3];
} Body;

typedef struct {
    Body bodies[BODY_COUNT];
    int numBodies;
} World;

void initWorld(World* world) {
    for (int i = 0; i < BODY_COUNT; i++) {
        world->bodies[i].mass = (float)rand() / RAND_MAX * 1.0f;
        world->bodies[i].position[0] = (float)rand() / RAND_MAX * WORLD_SIZE;
        world->bodies[i].position[1] = (float)rand() / RAND_MAX * WORLD_SIZE;
        world->bodies[i].position[2] = 0.0f;
        world->bodies[i].velocity[0] = 0.0f;
        world->bodies[i].velocity[1] = 0.0f;
        world->bodies[i].velocity[2] = 0.0f;
        world->bodies[i].acceleration[0] = 0.0f;
        world->bodies[i].acceleration[1] = 0.0f;
        world->bodies[i].acceleration[2] = 0.0f;
    }
    world->numBodies = BODY_COUNT;
}

void updateWorld(World* world) {
    for (int i = 0; i < BODY_COUNT; i++) {
        float gravity = GRAVITY * world->bodies[i].mass;
        world->bodies[i].acceleration[2] += gravity;
        world->bodies[i].velocity[2] += world->bodies[i].acceleration[2];
        world->bodies[i].position[2] += world->bodies[i].velocity[2];
        world->bodies[i].velocity[2] += gravity;
        world->bodies[i].acceleration[0] = 0.0f;
        world->bodies[i].acceleration[1] = 0.0f;
        world->bodies[i].acceleration[2] = 0.0f;
        world->bodies[i].velocity[0] += world->bodies[i].acceleration[0];
        world->bodies[i].velocity[1] += world->bodies[i].acceleration[1];
    }
}

void renderWorld(World* world) {
    for (int i = 0; i < BODY_COUNT; i++) {
        printf("Body %d: (%.2f, %.2f, %.2f) v(%.2f, %.2f, %.2f) a(%.2f, %.2f, %.2f)\n",
               i, world->bodies[i].position[0], world->bodies[i].position[1], world->bodies[i].position[2],
               world->bodies[i].velocity[0], world->bodies[i].velocity[1], world->bodies[i].velocity[2],
               world->bodies[i].acceleration[0], world->bodies[i].acceleration[1], world->bodies[i].acceleration[2]);
    }
}

int main() {
    World world;
    initWorld(&world);
    updateWorld(&world);
    renderWorld(&world);
    return 0;
}