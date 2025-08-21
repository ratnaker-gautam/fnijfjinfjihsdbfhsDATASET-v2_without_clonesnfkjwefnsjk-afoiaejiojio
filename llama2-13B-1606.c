//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define GRAVITY 9.8
#define WORLD_SIZE 100

typedef struct {
    float x;
    float y;
    float vx;
    float vy;
} Particle;

typedef struct {
    Particle particles[100];
    int num_particles;
} World;

void init_world(World *world) {
    for (int i = 0; i < 100; i++) {
        world->particles[i].x = (float)(i % WORLD_SIZE) * 2 - WORLD_SIZE;
        world->particles[i].y = (float)(i / WORLD_SIZE) * 2 - WORLD_SIZE;
        world->particles[i].vx = (float)(rand() % 2) - 1;
        world->particles[i].vy = (float)(rand() % 2) - 1;
    }
    world->num_particles = 100;
}

void update_world(World *world, float dt) {
    for (int i = 0; i < world->num_particles; i++) {
        float grav_force = GRAVITY * world->particles[i].vx * world->particles[i].vy;
        world->particles[i].vx += grav_force;
        world->particles[i].vy += grav_force;
        world->particles[i].x += world->particles[i].vx * dt;
        world->particles[i].y += world->particles[i].vy * dt;
        if (world->particles[i].x < 0 || world->particles[i].x >= WORLD_SIZE ||
            world->particles[i].y < 0 || world->particles[i].y >= WORLD_SIZE) {
            world->particles[i].vx = (float)(rand() % 2) - 1;
            world->particles[i].vy = (float)(rand() % 2) - 1;
        }
    }
}

void render_world(World *world) {
    for (int i = 0; i < world->num_particles; i++) {
        printf("Particle %d: (%.2f, %.2f) vx: %.2f vy: %.2f\n", i,
               world->particles[i].x, world->particles[i].y, world->particles[i].vx,
               world->particles[i].vy);
    }
}

int main() {
    World world;
    init_world(&world);
    for (int i = 0; i < 1000; i++) {
        update_world(&world, 0.01);
        render_world(&world);
    }
    return 0;
}