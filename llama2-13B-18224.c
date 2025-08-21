//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRAVITY 9.8
#define WORLD_SIZE 10

struct particle {
    float x;
    float y;
    float velocityX;
    float velocityY;
    float mass;
};

struct world {
    struct particle particles[WORLD_SIZE];
    int numParticles;
};

void updateParticles(struct world *world) {
    for (int i = 0; i < world->numParticles; i++) {
        struct particle *particle = &world->particles[i];
        particle->velocityX += GRAVITY;
        particle->velocityY += GRAVITY;
        particle->x += particle->velocityX;
        particle->y += particle->velocityY;
        if (particle->x < 0 || particle->x > WORLD_SIZE ||
                particle->y < 0 || particle->y > WORLD_SIZE) {
            particle->velocityX = -particle->velocityX;
            particle->velocityY = -particle->velocityY;
        }
    }
}

int main() {
    srand(time(NULL));
    struct world world;
    world.numParticles = 10;
    for (int i = 0; i < world.numParticles; i++) {
        struct particle *particle = &world.particles[i];
        particle->x = rand() % WORLD_SIZE;
        particle->y = rand() % WORLD_SIZE;
        particle->mass = rand() % 10 + 1;
        particle->velocityX = rand() % 10 + 1;
        particle->velocityY = rand() % 10 + 1;
    }

    while (1) {
        updateParticles(&world);
        for (int i = 0; i < world.numParticles; i++) {
            struct particle *particle = &world.particles[i];
            printf("Particle %d: (%f, %f) velocity: (%f, %f)\n", i, particle->x, particle->y, particle->velocityX, particle->velocityY);
        }
        printf("\n");
    }
    return 0;
}