//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define SPEED 5.0
#define GRAVITY 9.8
#define AIR_RESISTANCE 0.1

typedef struct {
    float x;
    float y;
    float vx;
    float vy;
} Particle;

typedef struct {
    Particle particles[100];
    int count;
} System;

void init(System *sys) {
    for (int i = 0; i < 100; i++) {
        sys->particles[i].x = (float)(rand() % WIDTH) / 10.0 - 5.0;
        sys->particles[i].y = (float)(rand() % HEIGHT) / 10.0 - 5.0;
        sys->particles[i].vx = (float)(rand() % 2) - 1.0;
        sys->particles[i].vy = (float)(rand() % 2) - 1.0;
    }
    sys->count = 100;
}

void update(System *sys) {
    for (int i = 0; i < sys->count; i++) {
        float ax = SPEED * sys->particles[i].vx;
        float ay = SPEED * sys->particles[i].vy;
        sys->particles[i].x += ax;
        sys->particles[i].y += ay;
        if (ax != 0 || ay != 0) {
            sys->particles[i].vx = (sys->particles[i].vx + ax) / 2;
            sys->particles[i].vy = (sys->particles[i].vy + ay) / 2;
        }
        if (sys->particles[i].x < 0 || sys->particles[i].x > WIDTH ||
                sys->particles[i].y < 0 || sys->particles[i].y > HEIGHT) {
            sys->particles[i].vx = 0;
            sys->particles[i].vy = 0;
        }
        if (sys->particles[i].x != 0 || sys->particles[i].y != 0) {
            sys->particles[i].vy += GRAVITY;
        }
        if (sys->particles[i].vy > AIR_RESISTANCE) {
            sys->particles[i].vy -= AIR_RESISTANCE;
        }
    }
}

void draw(System *sys) {
    for (int i = 0; i < sys->count; i++) {
        printf("Particle %d: (%f, %f) vx: %f vy: %f\n", i,
                sys->particles[i].x, sys->particles[i].y,
                sys->particles[i].vx, sys->particles[i].vy);
    }
}

int main() {
    System sys;
    init(&sys);
    for (int i = 0; i < 1000; i++) {
        update(&sys);
        draw(&sys);
        sleep(1);
    }
    return 0;
}