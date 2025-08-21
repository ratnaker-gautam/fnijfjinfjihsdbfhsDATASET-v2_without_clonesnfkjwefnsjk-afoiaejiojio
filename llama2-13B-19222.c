//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRAVITY 9.8
#define WORLD_SIZE 100

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position pos;
    int mass;
} Body;

Body bodies[10];

void init() {
    int i;
    for (i = 0; i < 10; i++) {
        bodies[i].pos.x = rand() % WORLD_SIZE;
        bodies[i].pos.y = rand() % WORLD_SIZE;
        bodies[i].mass = rand() % 10 + 1;
    }
}

void update() {
    int i, j;
    for (i = 0; i < 10; i++) {
        for (j = i + 1; j < 10; j++) {
            if (dist(bodies[i].pos, bodies[j].pos) < 5) {
                bodies[i].pos.x += bodies[j].pos.x - bodies[i].pos.x;
                bodies[i].pos.y += bodies[j].pos.y - bodies[i].pos.y;
                bodies[j].pos.x += bodies[i].pos.x - bodies[j].pos.x;
                bodies[j].pos.y += bodies[i].pos.y - bodies[j].pos.y;
            }
        }
    }
}

void render() {
    int i;
    for (i = 0; i < 10; i++) {
        printf("Body %d: (%d, %d) mass %d\n", i, bodies[i].pos.x, bodies[i].pos.y, bodies[i].mass);
    }
}

int dist(Position a, Position b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

int main() {
    srand(time(NULL));
    init();
    for (int i = 0; i < 1000; i++) {
        update();
        render();
    }
    return 0;
}