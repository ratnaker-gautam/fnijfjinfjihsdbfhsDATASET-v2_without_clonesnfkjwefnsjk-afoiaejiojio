//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define GRAVITY 9.8
#define WORLD_SIZE 100
#define OBJECT_COUNT 10

typedef struct {
    float x;
    float y;
    float vx;
    float vy;
    float mass;
} Object;

Object objects[OBJECT_COUNT];

void initObjects(void) {
    int i;
    for (i = 0; i < OBJECT_COUNT; i++) {
        objects[i].x = (float)rand() / RAND_MAX * WORLD_SIZE;
        objects[i].y = (float)rand() / RAND_MAX * WORLD_SIZE;
        objects[i].vx = (float)rand() / RAND_MAX * 2 - 1;
        objects[i].vy = (float)rand() / RAND_MAX * 2 - 1;
        objects[i].mass = (float)rand() / RAND_MAX + 0.1;
    }
}

void updateObjects(void) {
    int i;
    for (i = 0; i < OBJECT_COUNT; i++) {
        float grav_force = GRAVITY * objects[i].mass * (objects[i].y - (WORLD_SIZE / 2));
        objects[i].vy += grav_force;
        objects[i].vy += objects[i].vx * 0.1;
        objects[i].vx += objects[i].vy * 0.1;
        objects[i].vy += objects[i].vx * 0.1;
    }
}

void renderObjects(void) {
    int i;
    for (i = 0; i < OBJECT_COUNT; i++) {
        printf("Object %d: (%.2f, %.2f) vx: %.2f vy: %.2f\n", i, objects[i].x, objects[i].y, objects[i].vx, objects[i].vy);
    }
}

int main(void) {
    srand(time(NULL));
    initObjects();
    while (1) {
        updateObjects();
        renderObjects();
        sleep(0.01);
    }
    return 0;
}