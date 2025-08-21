//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define GRAVITY 9.8
#define WORLD_SIZE 100

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position p;
    int mass;
} Body;

Body bodies[10];

void init() {
    int i;

    for (i = 0; i < 10; i++) {
        bodies[i].p.x = rand() % WORLD_SIZE;
        bodies[i].p.y = rand() % WORLD_SIZE;
        bodies[i].mass = rand() % 10 + 1;
    }
}

void update() {
    int i, j;

    for (i = 0; i < 10; i++) {
        for (j = i + 1; j < 10; j++) {
            if (distance(bodies[i].p, bodies[j].p) < 5) {
                bodies[i].p.x += (bodies[j].p.x - bodies[i].p.x) / (bodies[j].mass + bodies[i].mass);
                bodies[i].p.y += (bodies[j].p.y - bodies[i].p.y) / (bodies[j].mass + bodies[i].mass);
            }
        }
    }
}

void render() {
    int i;

    for (i = 0; i < 10; i++) {
        printf("%d: (%d, %d) mass: %d\n", i, bodies[i].p.x, bodies[i].p.y, bodies[i].mass);
    }
}

int distance(Position a, Position b) {
    return sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
}

int main() {
    srand(time(NULL));
    init();

    while (1) {
        update();
        render();
    }

    return 0;
}