//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
  int x, y;
} Point;

typedef struct {
  Point location;
  char *name;
} Planet;

typedef struct {
  Point location;
  int speed;
  char *name;
} Ship;

Planet planets[] = {
  { { 0, 0 }, "Earth" },
  { { 100, 100 }, "Mars" },
  { { 200, 200 }, "Jupiter" },
  { { 300, 300 }, "Saturn" },
  { { 400, 400 }, "Uranus" },
  { { 500, 500 }, "Neptune" },
  { { 600, 600 }, "Pluto" }
};

Ship ship = { { 0, 0 }, 10, "Enterprise" };

void print_planet(Planet planet) {
  printf("Planet %s is located at (%d, %d)\n", planet.name, planet.location.x, planet.location.y);
}

void print_ship(Ship ship) {
  printf("Ship %s is located at (%d, %d) and has a speed of %d\n", ship.name, ship.location.x, ship.location.y, ship.speed);
}

int main() {
  srand(time(NULL));

  // Generate a random planet
  Planet planet = planets[rand() % (sizeof(planets) / sizeof(Planet))];

  // Print the planet's information
  print_planet(planet);

  // Generate a random ship
  Ship ship = { { rand() % 600, rand() % 600 }, rand() % 20, "Enterprise" };

  // Print the ship's information
  print_ship(ship);

  // Move the ship towards the planet
  while (ship.location.x != planet.location.x || ship.location.y != planet.location.y) {
    // Calculate the distance between the ship and the planet
    int dx = planet.location.x - ship.location.x;
    int dy = planet.location.y - ship.location.y;
    int distance = sqrt(dx * dx + dy * dy);

    // Move the ship towards the planet by a distance equal to its speed
    ship.location.x += ship.speed * dx / distance;
    ship.location.y += ship.speed * dy / distance;

    // Print the ship's information
    print_ship(ship);
  }

  // The ship has reached the planet
  printf("The ship has reached the planet %s\n", planet.name);

  return 0;
}