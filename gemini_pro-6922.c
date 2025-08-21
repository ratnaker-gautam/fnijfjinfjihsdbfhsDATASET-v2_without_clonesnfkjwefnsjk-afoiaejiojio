//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    float x, y, z;
} vec3;

typedef struct {
    vec3 pos;
    vec3 vel;
    float rad;
} entity;

#define MAX_ENTITIES 1000
entity entities[MAX_ENTITIES];
int num_entities = 0;

void create_entity(float x, float y, float z, float rad) {
    entities[num_entities].pos = (vec3){x, y, z};
    entities[num_entities].vel = (vec3){0, 0, 0};
    entities[num_entities].rad = rad;
    num_entities++;
}

void update_entities(float dt) {
    for (int i = 0; i < num_entities; i++) {
        entities[i].pos.x += entities[i].vel.x * dt;
        entities[i].pos.y += entities[i].vel.y * dt;
        entities[i].pos.z += entities[i].vel.z * dt;
    }
}

void render_entities() {
    for (int i = 0; i < num_entities; i++) {
        printf("Entity %d: pos=(%f, %f, %f), rad=%f\n",
            i, entities[i].pos.x, entities[i].pos.y, entities[i].pos.z, entities[i].rad);
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_ENTITIES; i++) {
        create_entity(
            rand() % 1000,
            rand() % 1000,
            rand() % 1000,
            rand() % 100);
    }

    float dt = 1.0 / 60.0;

    while (1) {
        update_entities(dt);
        render_entities();
    }

    return 0;
}