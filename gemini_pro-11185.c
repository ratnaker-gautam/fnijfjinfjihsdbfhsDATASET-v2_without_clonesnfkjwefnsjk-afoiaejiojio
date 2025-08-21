//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_PLANETS 100
#define MAX_STARS 100
#define MAX_SHIPS 100

typedef struct {
  double x, y, z;
} vector3;

typedef struct {
  char name[100];
  vector3 position;
  double radius;
  double mass;
} planet;

typedef struct {
  char name[100];
  vector3 position;
  double radius;
  double mass;
  double luminosity;
  double temperature;
} star;

typedef struct {
  char name[100];
  vector3 position;
  vector3 velocity;
  double mass;
  double fuel;
} ship;

planet planets[MAX_PLANETS];
star stars[MAX_STARS];
ship ships[MAX_SHIPS];

int num_planets = 0;
int num_stars = 0;
int num_ships = 0;

void generate_planets() {
  for (int i = 0; i < MAX_PLANETS; i++) {
    sprintf(planets[i].name, "Planet %d", i);
    planets[i].position.x = (double)rand() / RAND_MAX * 1000000.0;
    planets[i].position.y = (double)rand() / RAND_MAX * 1000000.0;
    planets[i].position.z = (double)rand() / RAND_MAX * 1000000.0;
    planets[i].radius = (double)rand() / RAND_MAX * 10000.0;
    planets[i].mass = (double)rand() / RAND_MAX * 1000000000.0;
    num_planets++;
  }
}

void generate_stars() {
  for (int i = 0; i < MAX_STARS; i++) {
    sprintf(stars[i].name, "Star %d", i);
    stars[i].position.x = (double)rand() / RAND_MAX * 1000000.0;
    stars[i].position.y = (double)rand() / RAND_MAX * 1000000.0;
    stars[i].position.z = (double)rand() / RAND_MAX * 1000000.0;
    stars[i].radius = (double)rand() / RAND_MAX * 10000.0;
    stars[i].mass = (double)rand() / RAND_MAX * 1000000000.0;
    stars[i].luminosity = (double)rand() / RAND_MAX * 10000000000.0;
    stars[i].temperature = (double)rand() / RAND_MAX * 1000000.0;
    num_stars++;
  }
}

void generate_ships() {
  for (int i = 0; i < MAX_SHIPS; i++) {
    sprintf(ships[i].name, "Ship %d", i);
    ships[i].position.x = (double)rand() / RAND_MAX * 1000000.0;
    ships[i].position.y = (double)rand() / RAND_MAX * 1000000.0;
    ships[i].position.z = (double)rand() / RAND_MAX * 1000000.0;
    ships[i].velocity.x = (double)rand() / RAND_MAX * 1000000.0;
    ships[i].velocity.y = (double)rand() / RAND_MAX * 1000000.0;
    ships[i].velocity.z = (double)rand() / RAND_MAX * 1000000.0;
    ships[i].mass = (double)rand() / RAND_MAX * 1000000000.0;
    ships[i].fuel = (double)rand() / RAND_MAX * 1000000000.0;
    num_ships++;
  }
}

void print_planets() {
  printf("Planets:\n");
  for (int i = 0; i < num_planets; i++) {
    printf("%s: (%.2f, %.2f, %.2f), %.2f km, %.2f kg\n", planets[i].name, planets[i].position.x, planets[i].position.y, planets[i].position.z, planets[i].radius, planets[i].mass);
  }
}

void print_stars() {
  printf("Stars:\n");
  for (int i = 0; i < num_stars; i++) {
    printf("%s: (%.2f, %.2f, %.2f), %.2f km, %.2f kg, %.2f L, %.2f K\n", stars[i].name, stars[i].position.x, stars[i].position.y, stars[i].position.z, stars[i].radius, stars[i].mass, stars[i].luminosity, stars[i].temperature);
  }
}

void print_ships() {
  printf("Ships:\n");
  for (int i = 0; i < num_ships; i++) {
    printf("%s: (%.2f, %.2f, %.2f), (%.2f, %.2f, %.2f), %.2f kg, %.2f kg fuel\n", ships[i].name, ships[i].position.x, ships[i].position.y, ships[i].position.z, ships[i].velocity.x, ships[i].velocity.y, ships[i].velocity.z, ships[i].mass, ships[i].fuel);
  }
}

int main() {
  generate_planets();
  generate_stars();
  generate_ships();
  print_planets();
  print_stars();
  print_ships();
  return 0;
}