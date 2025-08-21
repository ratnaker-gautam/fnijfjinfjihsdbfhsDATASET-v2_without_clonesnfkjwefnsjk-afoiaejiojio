//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: authentic
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_PLANETS 100
#define MAX_STATIONS 10
#define MAX_SHIPS 5

typedef struct planet {
  char *name;
  int x, y, z;
  int population;
  int resources;
} planet_t;

typedef struct station {
  char *name;
  int x, y, z;
  int population;
  int resources;
} station_t;

typedef struct ship {
  char *name;
  int x, y, z;
  int speed;
  int capacity;
} ship_t;

planet_t planets[MAX_PLANETS];
station_t stations[MAX_STATIONS];
ship_t ships[MAX_SHIPS];

int num_planets = 0;
int num_stations = 0;
int num_ships = 0;

void generate_universe() {
  srand(time(NULL));

  for (int i = 0; i < MAX_PLANETS; i++) {
    planets[i].name = malloc(10);
    sprintf(planets[i].name, "Planet %d", i);
    planets[i].x = rand() % 1000;
    planets[i].y = rand() % 1000;
    planets[i].z = rand() % 1000;
    planets[i].population = rand() % 1000000;
    planets[i].resources = rand() % 1000000;
    num_planets++;
  }

  for (int i = 0; i < MAX_STATIONS; i++) {
    stations[i].name = malloc(10);
    sprintf(stations[i].name, "Station %d", i);
    stations[i].x = rand() % 1000;
    stations[i].y = rand() % 1000;
    stations[i].z = rand() % 1000;
    stations[i].population = rand() % 1000000;
    stations[i].resources = rand() % 1000000;
    num_stations++;
  }

  for (int i = 0; i < MAX_SHIPS; i++) {
    ships[i].name = malloc(10);
    sprintf(ships[i].name, "Ship %d", i);
    ships[i].x = rand() % 1000;
    ships[i].y = rand() % 1000;
    ships[i].z = rand() % 1000;
    ships[i].speed = rand() % 100;
    ships[i].capacity = rand() % 1000;
    num_ships++;
  }
}

void print_universe() {
  printf("Planets:\n");
  for (int i = 0; i < num_planets; i++) {
    printf("  %s: (%d, %d, %d), population: %d, resources: %d\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z, planets[i].population, planets[i].resources);
  }

  printf("Stations:\n");
  for (int i = 0; i < num_stations; i++) {
    printf("  %s: (%d, %d, %d), population: %d, resources: %d\n", stations[i].name, stations[i].x, stations[i].y, stations[i].z, stations[i].population, stations[i].resources);
  }

  printf("Ships:\n");
  for (int i = 0; i < num_ships; i++) {
    printf("  %s: (%d, %d, %d), speed: %d, capacity: %d\n", ships[i].name, ships[i].x, ships[i].y, ships[i].z, ships[i].speed, ships[i].capacity);
  }
}

int main() {
  generate_universe();
  print_universe();

  return 0;
}