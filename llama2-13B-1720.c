//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define GRAVITY 9.8
#define WORLD_SIZE 10
#define BODY_COUNT 5

typedef struct {
    int x;
    int y;
    int mass;
} Body;

typedef struct {
    Body bodies[BODY_COUNT];
    int num_bodies;
} World;

void init_world(World *world) {
    int i;
    for (i = 0; i < BODY_COUNT; i++) {
        world->bodies[i].x = rand() % WORLD_SIZE;
        world->bodies[i].y = rand() % WORLD_SIZE;
        world->bodies[i].mass = rand() % 10 + 1;
    }
    world->num_bodies = BODY_COUNT;
}

void update_world(World *world) {
    int i, j;
    for (i = 0; i < world->num_bodies; i++) {
        Body *body = &world->bodies[i];
        body->x += GRAVITY * world->bodies[i].mass;
        for (j = i + 1; j < world->num_bodies; j++) {
            Body *other_body = &world->bodies[j];
            if (distance(body, other_body) < 10) {
                body->x += (other_body->x - body->x) / 10;
                other_body->x += (body->x - other_body->x) / 10;
            }
        }
    }
}

void draw_world(World *world) {
    int i;
    for (i = 0; i < world->num_bodies; i++) {
        Body *body = &world->bodies[i];
        printf("Body %d: x=%d y=%d\n", i, body->x, body->y);
    }
}

int distance(Body *a, Body *b) {
    return abs(a->x - b->x) + abs(a->y - b->y);
}

int main() {
    World world;
    init_world(&world);
    update_world(&world);
    draw_world(&world);
    return 0;
}