//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define GRAVITY 9.8
#define WORLD_SIZE 10

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position pos;
    int mass;
} Body;

Body bodies[10];

void updateBodies() {
    for (int i = 0; i < 10; i++) {
        Body* body = &bodies[i];
        int x = body->pos.x;
        int y = body->pos.y;

        // Apply gravity
        body->pos.y += GRAVITY;

        // Collision detection
        if (x + 1 < WORLD_SIZE && bodies[x + 1].pos.x == x && bodies[x + 1].pos.y > body->pos.y) {
            body->pos.y = bodies[x + 1].pos.y - GRAVITY;
        }

        if (x - 1 >= 0 && bodies[x - 1].pos.x == x && bodies[x - 1].pos.y > body->pos.y) {
            body->pos.y = bodies[x - 1].pos.y - GRAVITY;
        }

        if (y + 1 < WORLD_SIZE && bodies[y + 1].pos.x == x && bodies[y + 1].pos.y < body->pos.y) {
            body->pos.y = bodies[y + 1].pos.y + GRAVITY;
        }

        if (y - 1 >= 0 && bodies[y - 1].pos.x == x && bodies[y - 1].pos.y < body->pos.y) {
            body->pos.y = bodies[y - 1].pos.y + GRAVITY;
        }
    }
}

void addBody(int x, int y, int mass) {
    Body* body = &bodies[0];
    body->pos.x = x;
    body->pos.y = y;
    body->mass = mass;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        addBody(rand() % WORLD_SIZE, rand() % WORLD_SIZE, rand() % 10 + 1);
    }

    while (1) {
        updateBodies();
        printf("Current state:\n");
        for (int i = 0; i < 10; i++) {
            Body* body = &bodies[i];
            printf("Body %d: x=%d, y=%d, mass=%d\n", i, body->pos.x, body->pos.y, body->mass);
        }
        sleep(1);
    }

    return 0;
}