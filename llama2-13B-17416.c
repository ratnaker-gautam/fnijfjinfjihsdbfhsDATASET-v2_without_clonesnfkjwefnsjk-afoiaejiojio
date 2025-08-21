//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define GRAVITY 9.8
#define WALL_THICKNESS 0.1

typedef struct {
    float x, y, vx, vy;
} Particle;

typedef struct {
    Particle p1, p2;
} System;

void init(System *sys) {
    sys->p1.x = 0.5;
    sys->p1.y = 0.5;
    sys->p1.vx = 0;
    sys->p1.vy = 0;

    sys->p2.x = 1.5;
    sys->p2.y = 1.5;
    sys->p2.vx = 0;
    sys->p2.vy = 0;
}

void update(System *sys, float dt) {
    // Update position and velocity
    sys->p1.x += sys->p1.vx * dt;
    sys->p1.y += sys->p1.vy * dt;
    sys->p2.x += sys->p2.vx * dt;
    sys->p2.y += sys->p2.vy * dt;

    // Collision detection
    if (sys->p1.x < WALL_THICKNESS && sys->p1.x + sys->p1.vx * dt > WALL_THICKNESS) {
        sys->p1.vx = -sys->p1.vx;
    }

    if (sys->p2.x < WALL_THICKNESS && sys->p2.x + sys->p2.vx * dt > WALL_THICKNESS) {
        sys->p2.vx = -sys->p2.vx;
    }

    // Apply gravity
    sys->p1.vy += GRAVITY * dt;
    sys->p2.vy += GRAVITY * dt;
}

void draw(System *sys) {
    printf("Particle 1: (%.2f, %.2f)\n", sys->p1.x, sys->p1.y);
    printf("Particle 2: (%.2f, %.2f)\n", sys->p2.x, sys->p2.y);
}

int main() {
    System sys;
    init(&sys);

    for (int i = 0; i < 1000; i++) {
        update(&sys, 0.01);
        draw(&sys);
    }

    return 0;
}