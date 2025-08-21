//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define GRAVITY 9.8
#define WALL_SPEED 5

typedef struct {
    int x;
    int y;
} Particle;

typedef struct {
    Particle p1;
    Particle p2;
} System;

void update_particles(System *sys) {
    int i;
    for (i = 0; i < 2; i++) {
        Particle *p = &sys->p1;
        p->x += GRAVITY * p->y / 10;
        p->y -= GRAVITY * p->x / 10;
        if (p->x < 0) {
            p->x = 0;
            p->y = rand() % 10 - 5;
        } else if (p->x > 100) {
            p->x = 100;
            p->y = rand() % 10 - 5;
        }
    }
}

void update_system(System *sys) {
    update_particles(sys);
    sys->p2.y += WALL_SPEED;
    if (sys->p2.y > 100) {
        sys->p2.y = 100;
    }
}

int main() {
    System sys;
    sys.p1.x = 50;
    sys.p1.y = 50;
    sys.p2.x = 50;
    sys.p2.y = 50;

    for (int i = 0; i < 1000; i++) {
        update_system(&sys);
        printf("p1: (%d, %d), p2: (%d, %d)\n", sys.p1.x, sys.p1.y, sys.p2.x, sys.p2.y);
    }

    return 0;
}