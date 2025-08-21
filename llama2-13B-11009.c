//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRAVITY 9.8
#define WORLD_SIZE 100

typedef struct {
    int x;
    int y;
} PARTICLE;

PARTICLE particles[WORLD_SIZE][WORLD_SIZE];

void update_particles() {
    for (int i = 0; i < WORLD_SIZE; i++) {
        for (int j = 0; j < WORLD_SIZE; j++) {
            PARTICLE* particle = &particles[i][j];
            particle->x += (rand() % 2) - 1;
            particle->y += (rand() % 2) - 1;
            if (particle->x < 0 || particle->x >= WORLD_SIZE ||
                    particle->y < 0 || particle->y >= WORLD_SIZE) {
                particle->x = (rand() % WORLD_SIZE) * 2 - 1;
                particle->y = (rand() % WORLD_SIZE) * 2 - 1;
            }
            particle->x += GRAVITY * particle->y;
            particle->y += GRAVITY * particle->x;
        }
    }
}

void draw_particles() {
    for (int i = 0; i < WORLD_SIZE; i++) {
        for (int j = 0; j < WORLD_SIZE; j++) {
            PARTICLE* particle = &particles[i][j];
            printf("[%d,%d]", particle->x, particle->y);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < WORLD_SIZE; i++) {
        for (int j = 0; j < WORLD_SIZE; j++) {
            particles[i][j].x = (rand() % WORLD_SIZE) * 2 - 1;
            particles[i][j].y = (rand() % WORLD_SIZE) * 2 - 1;
        }
    }

    while (1) {
        update_particles();
        draw_particles();
        printf("Press Enter to continue...");
        getchar();
    }

    return 0;
}