//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_STARS 1000
#define NUM_PLANETS 100
#define NUM_SHIPS 10

typedef struct {
  char name[32];
  int x, y, z;
  int size;
  int type; // 0=star, 1=planet, 2=ship
} object;

object objects[NUM_STARS + NUM_PLANETS + NUM_SHIPS];

void generate_stars() {
  for (int i = 0; i < NUM_STARS; i++) {
    object *star = &objects[i];
    strcpy(star->name, "Star");
    star->x = rand() % 10000;
    star->y = rand() % 10000;
    star->z = rand() % 10000;
    star->size = 1000;
    star->type = 0;
  }
}

void generate_planets() {
  for (int i = 0; i < NUM_PLANETS; i++) {
    object *planet = &objects[NUM_STARS + i];
    strcpy(planet->name, "Planet");
    planet->x = rand() % 10000;
    planet->y = rand() % 10000;
    planet->z = rand() % 10000;
    planet->size = 100;
    planet->type = 1;
  }
}

void generate_ships() {
  for (int i = 0; i < NUM_SHIPS; i++) {
    object *ship = &objects[NUM_STARS + NUM_PLANETS + i];
    strcpy(ship->name, "Ship");
    ship->x = rand() % 10000;
    ship->y = rand() % 10000;
    ship->z = rand() % 10000;
    ship->size = 10;
    ship->type = 2;
  }
}

void print_objects() {
  for (int i = 0; i < NUM_STARS + NUM_PLANETS + NUM_SHIPS; i++) {
    object *object = &objects[i];
    printf("%s: (%d, %d, %d)\n", object->name, object->x, object->y,
           object->z);
  }
}

int main() {
  srand(time(NULL));
  generate_stars();
  generate_planets();
  generate_ships();
  print_objects();
  return 0;
}