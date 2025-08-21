//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRAVITY 9.8
#define WORLD_SIZE 10

typedef struct {
    int x;
    int y;
    int mass;
} Object;

Object objects[10];
int numObjects = 0;

void initWorld() {
    int i;
    for (i = 0; i < 10; i++) {
        objects[i].x = i * 2;
        objects[i].y = i * 2;
        objects[i].mass = i % 2 ? 1 : 2;
        numObjects++;
    }
}

void updateWorld() {
    int i;
    for (i = 0; i < numObjects; i++) {
        Object* obj = &objects[i];
        obj->x += obj->mass * GRAVITY * (obj->y - (i * 2));
        obj->y += obj->mass * GRAVITY * (obj->x - (i * 2));
    }
}

void drawWorld() {
    int i;
    for (i = 0; i < numObjects; i++) {
        Object* obj = &objects[i];
        printf("%d, %d (%d)\n", obj->x, obj->y, obj->mass);
    }
}

int main() {
    srand(time(NULL));
    initWorld();

    for (int i = 0; i < 100; i++) {
        updateWorld();
        drawWorld();
    }

    return 0;
}