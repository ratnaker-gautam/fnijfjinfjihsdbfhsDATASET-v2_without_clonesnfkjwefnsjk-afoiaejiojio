//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
  int x, y, z;
} Vector3D;

typedef struct {
  Vector3D position;
  Vector3D velocity;
  int health;
} Entity;

#define NUM_ENTITIES 100

Entity entities[NUM_ENTITIES];

void init_entities() {
  for (int i = 0; i < NUM_ENTITIES; i++) {
    entities[i].position.x = rand() % 100;
    entities[i].position.y = rand() % 100;
    entities[i].position.z = rand() % 100;
    entities[i].velocity.x = rand() % 10;
    entities[i].velocity.y = rand() % 10;
    entities[i].velocity.z = rand() % 10;
    entities[i].health = 100;
  }
}

void update_entities() {
  for (int i = 0; i < NUM_ENTITIES; i++) {
    entities[i].position.x += entities[i].velocity.x;
    entities[i].position.y += entities[i].velocity.y;
    entities[i].position.z += entities[i].velocity.z;
    if (entities[i].position.x < 0 || entities[i].position.x > 100) {
      entities[i].velocity.x = -entities[i].velocity.x;
    }
    if (entities[i].position.y < 0 || entities[i].position.y > 100) {
      entities[i].velocity.y = -entities[i].velocity.y;
    }
    if (entities[i].position.z < 0 || entities[i].position.z > 100) {
      entities[i].velocity.z = -entities[i].velocity.z;
    }
  }
}

void render_entities() {
  for (int i = 0; i < NUM_ENTITIES; i++) {
    printf("Entity %d: x,y,z: %d,%d,%d\n", i, entities[i].position.x, entities[i].position.y, entities[i].position.z);
  }
}

int main() {
  srand(time(NULL));
  init_entities();
  while (1) {
    update_entities();
    render_entities();
  }
  return 0;
}