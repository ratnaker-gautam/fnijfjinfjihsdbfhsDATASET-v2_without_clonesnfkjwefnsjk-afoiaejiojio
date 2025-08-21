//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRAVITY 9.8
#define WORLD_SIZE 10

typedef struct {
    float x;
    float y;
} Particle;

typedef struct {
    Particle p1;
    Particle p2;
} System;

void update(System *sys) {
    Particle *p1 = &sys->p1;
    Particle *p2 = &sys->p2;

    p1->x += GRAVITY * sin(p1->y);
    p1->y += GRAVITY * cos(p1->x);

    p2->x += GRAVITY * sin(p2->y);
    p2->y += GRAVITY * cos(p2->x);

    if (p1->x < p2->x) {
        float temp = p1->x;
        p1->x = p2->x;
        p2->x = temp;
    }

    if (p1->y < p2->y) {
        float temp = p1->y;
        p1->y = p2->y;
        p2->y = temp;
    }
}

int main() {
    System sys;
    Particle p1 = {0, 0};
    Particle p2 = {0, 0};

    for (int i = 0; i < WORLD_SIZE; i++) {
        update(&sys);
        printf("P1: %f, %f\n", p1.x, p1.y);
        printf("P2: %f, %f\n", p2.x, p2.y);
    }

    return 0;
}