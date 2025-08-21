//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define GRAVITY 9.8
#define WORLD_SIZE 10

struct particle {
    float x, y;
    float velocityX, velocityY;
};

struct world {
    struct particle particles[WORLD_SIZE][WORLD_SIZE];
};

void update_particles(struct world *world) {
    for (int i = 0; i < WORLD_SIZE; i++) {
        for (int j = 0; j < WORLD_SIZE; j++) {
            struct particle *particle = &world->particles[i][j];
            particle->velocityX += GRAVITY * particle->x / 10;
            particle->velocityY += GRAVITY * particle->y / 10;
            particle->x += particle->velocityX;
            particle->y += particle->velocityY;
            if (particle->x < 0 || particle->x > WORLD_SIZE ||
                    particle->y < 0 || particle->y > WORLD_SIZE) {
                particle->velocityX = (particle->x - WORLD_SIZE / 2) / 10;
                particle->velocityY = (particle->y - WORLD_SIZE / 2) / 10;
            }
        }
    }
}

void draw_particles(struct world *world) {
    for (int i = 0; i < WORLD_SIZE; i++) {
        for (int j = 0; j < WORLD_SIZE; j++) {
            struct particle *particle = &world->particles[i][j];
            printf("{%f, %f}", particle->x, particle->y);
        }
        printf("\n");
    }
}

int main() {
    struct world world;
    for (int i = 0; i < WORLD_SIZE; i++) {
        for (int j = 0; j < WORLD_SIZE; j++) {
            struct particle *particle = &world.particles[i][j];
            particle->x = (float)rand() / RAND_MAX * WORLD_SIZE;
            particle->y = (float)rand() / RAND_MAX * WORLD_SIZE;
            particle->velocityX = 0;
            particle->velocityY = 0;
        }
    }
    update_particles(&world);
    draw_particles(&world);
    return 0;
}