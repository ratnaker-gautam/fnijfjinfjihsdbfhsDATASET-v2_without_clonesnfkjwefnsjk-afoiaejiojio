//Code Llama-13B DATASET v1.0 Category: Procedural Space Adventure ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 10
#define MAX_STARS 50

struct planet {
  int id;
  char name[32];
  int temperature;
  int gravity;
  int atmosphere;
  int distance;
};

struct star {
  int id;
  char name[32];
  int size;
  int color;
  int distance;
};

void print_planet(struct planet planet) {
  printf("Planet: %s\n", planet.name);
  printf("  Temperature: %d\n", planet.temperature);
  printf("  Gravity: %d\n", planet.gravity);
  printf("  Atmosphere: %d\n", planet.atmosphere);
  printf("  Distance: %d\n", planet.distance);
}

void print_star(struct star star) {
  printf("Star: %s\n", star.name);
  printf("  Size: %d\n", star.size);
  printf("  Color: %d\n", star.color);
  printf("  Distance: %d\n", star.distance);
}

void print_galaxy(struct planet planets[], int num_planets, struct star stars[], int num_stars) {
  for (int i = 0; i < num_planets; i++) {
    print_planet(planets[i]);
  }
  for (int i = 0; i < num_stars; i++) {
    print_star(stars[i]);
  }
}

int main() {
  srand(time(NULL));

  struct planet planets[MAX_PLANETS];
  for (int i = 0; i < MAX_PLANETS; i++) {
    planets[i].id = i + 1;
    planets[i].temperature = rand() % 10000 - 5000;
    planets[i].gravity = rand() % 1000 - 500;
    planets[i].atmosphere = rand() % 1000 - 500;
    planets[i].distance = rand() % 1000000;
    sprintf(planets[i].name, "Planet %d", planets[i].id);
  }

  struct star stars[MAX_STARS];
  for (int i = 0; i < MAX_STARS; i++) {
    stars[i].id = i + 1;
    stars[i].size = rand() % 10000;
    stars[i].color = rand() % 1000;
    stars[i].distance = rand() % 1000000;
    sprintf(stars[i].name, "Star %d", stars[i].id);
  }

  print_galaxy(planets, MAX_PLANETS, stars, MAX_STARS);

  return 0;
}