//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define GRAVITY 9.8

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position pos;
    int mass;
} Body;

Body bodies[5];

void update_bodies(void) {
    for (int i = 0; i < 5; i++) {
        Body *body = &bodies[i];
        body->pos.x += body->mass * cos(body->pos.y / 10);
        body->pos.y += body->mass * sin(body->pos.x / 10);
        if (body->pos.x < 0) {
            body->pos.x = 0;
        } else if (body->pos.x > 100) {
            body->pos.x = 100;
        }
        if (body->pos.y < 0) {
            body->pos.y = 0;
        } else if (body->pos.y > 100) {
            body->pos.y = 100;
        }
    }
}

void add_body(int x, int y, int mass) {
    Body *body = &bodies[5];
    body->pos.x = x;
    body->pos.y = y;
    body->mass = mass;
    bodies[4].pos.x = bodies[4].pos.y = 0;
    update_bodies();
}

int main() {
    for (int i = 0; i < 5; i++) {
        bodies[i].pos.x = 50 * i / 5;
        bodies[i].pos.y = 50;
        bodies[i].mass = i + 1;
    }
    for (int i = 0; i < 100; i++) {
        update_bodies();
        printf("Frame %d:", i);
        for (int j = 0; j < 5; j++) {
            printf(" %d, %d", bodies[j].pos.x, bodies[j].pos.y);
        }
        printf("\n");
    }
    return 0;
}