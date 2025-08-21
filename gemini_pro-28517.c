//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 100
#define MAX_PLANET_NAME_LEN 32
#define MAX_PLANET_DESC_LEN 1024

typedef struct {
  char name[MAX_PLANET_NAME_LEN];
  char description[MAX_PLANET_DESC_LEN];
  int resources;
  int danger;
} Planet;

typedef struct {
  Planet planets[MAX_PLANETS];
  int num_planets;
} Universe;

Universe universe;

void generate_universe() {
  srand(time(NULL));

  for (int i = 0; i < MAX_PLANETS; i++) {
    // Generate planet name
    int name_len = rand() % MAX_PLANET_NAME_LEN + 1;
    for (int j = 0; j < name_len; j++) {
      universe.planets[i].name[j] = (rand() % 26) + 'a';
    }
    universe.planets[i].name[name_len] = '\0';

    // Generate planet description
    int desc_len = rand() % MAX_PLANET_DESC_LEN + 1;
    for (int j = 0; j < desc_len; j++) {
      universe.planets[i].description[j] = (rand() % 26) + 'a';
    }
    universe.planets[i].description[desc_len] = '\0';

    // Generate planet resources
    universe.planets[i].resources = rand() % 100;

    // Generate planet danger
    universe.planets[i].danger = rand() % 10;
  }

  universe.num_planets = MAX_PLANETS;
}

void print_universe() {
  for (int i = 0; i < universe.num_planets; i++) {
    printf("Planet %s:\n", universe.planets[i].name);
    printf("  Description: %s\n", universe.planets[i].description);
    printf("  Resources: %d\n", universe.planets[i].resources);
    printf("  Danger: %d\n", universe.planets[i].danger);
    printf("\n");
  }
}

int main() {
  generate_universe();
  print_universe();
  return 0;
}