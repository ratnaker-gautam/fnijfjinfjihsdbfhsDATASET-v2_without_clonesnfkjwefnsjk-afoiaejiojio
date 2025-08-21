//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define GRAVITY 9.8
#define WALL_THICKNESS 0.1

typedef struct {
    float x, y;
} Particle;

typedef struct {
    Particle p1, p2;
} System;

void init(System *sys) {
    sys->p1.x = 0.5;
    sys->p1.y = 0.5;
    sys->p2.x = 0.7;
    sys->p2.y = 0.5;
}

void update(System *sys) {
    float dx, dy;

    dx = sys->p1.x - sys->p2.x;
    dy = sys->p1.y - sys->p2.y;

    if (dx * dx + dy * dy < WALL_THICKNESS * WALL_THICKNESS) {
        sys->p1.x += dx * GRAVITY;
        sys->p1.y += dy * GRAVITY;
    } else {
        sys->p1.x = sys->p2.x;
        sys->p1.y = sys->p2.y;
    }
}

void render(System *sys) {
    printf("Particle 1: (%f, %f)\n", sys->p1.x, sys->p1.y);
    printf("Particle 2: (%f, %f)\n", sys->p2.x, sys->p2.y);
}

int main() {
    System sys;

    init(&sys);

    for (int i = 0; i < 1000; i++) {
        update(&sys);
        render(&sys);
    }

    return 0;
}