//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Universe parameters
#define UNIVERSE_SIZE 1000
#define NUM_STARS 100
#define NUM_PLANETS 1000
#define NUM_MOONS 10000

// Star parameters
#define STAR_RADIUS_MIN 1
#define STAR_RADIUS_MAX 10
#define STAR_MASS_MIN 1
#define STAR_MASS_MAX 100

// Planet parameters
#define PLANET_RADIUS_MIN 1
#define PLANET_RADIUS_MAX 10
#define PLANET_MASS_MIN 1
#define PLANET_MASS_MAX 100

// Moon parameters
#define MOON_RADIUS_MIN 1
#define MOON_RADIUS_MAX 10
#define MOON_MASS_MIN 1
#define MOON_MASS_MAX 100

// Procedural generation functions
double random_double(double min, double max) {
  return min + (double)rand() / (double)RAND_MAX * (max - min);
}

int random_int(int min, int max) {
  return min + rand() % (max - min + 1);
}

// Universe struct
typedef struct {
  int size;
  int num_stars;
  int num_planets;
  int num_moons;
  double stars[NUM_STARS];
  double planets[NUM_PLANETS];
  double moons[NUM_MOONS];
} Universe;

// Generate a universe
Universe generate_universe() {
  Universe universe;
  universe.size = UNIVERSE_SIZE;
  universe.num_stars = NUM_STARS;
  universe.num_planets = NUM_PLANETS;
  universe.num_moons = NUM_MOONS;

  // Generate stars
  for (int i = 0; i < NUM_STARS; i++) {
    universe.stars[i] = random_double(STAR_RADIUS_MIN, STAR_RADIUS_MAX);
  }

  // Generate planets
  for (int i = 0; i < NUM_PLANETS; i++) {
    universe.planets[i] = random_double(PLANET_RADIUS_MIN, PLANET_RADIUS_MAX);
  }

  // Generate moons
  for (int i = 0; i < NUM_MOONS; i++) {
    universe.moons[i] = random_double(MOON_RADIUS_MIN, MOON_RADIUS_MAX);
  }

  return universe;
}

// Print a universe
void print_universe(Universe universe) {
  printf("Universe size: %d\n", universe.size);
  printf("Number of stars: %d\n", universe.num_stars);
  printf("Number of planets: %d\n", universe.num_planets);
  printf("Number of moons: %d\n", universe.num_moons);
  printf("Stars:\n");
  for (int i = 0; i < NUM_STARS; i++) {
    printf("  %f\n", universe.stars[i]);
  }
  printf("Planets:\n");
  for (int i = 0; i < NUM_PLANETS; i++) {
    printf("  %f\n", universe.planets[i]);
  }
  printf("Moons:\n");
  for (int i = 0; i < NUM_MOONS; i++) {
    printf("  %f\n", universe.moons[i]);
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a universe
  Universe universe = generate_universe();

  // Print the universe
  print_universe(universe);

  return 0;
}