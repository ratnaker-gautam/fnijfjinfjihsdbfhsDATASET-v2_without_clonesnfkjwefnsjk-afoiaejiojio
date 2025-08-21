//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Linus Torvalds style:
// - Use lots of short, descriptive variable names
// - Indent with tabs
// - Use braces for all blocks
// - Use semicolons even when not necessary
// - Comment sparingly, but make comments clear and concise

// Define the size of the universe
#define UNIVERSE_SIZE 100

// Define the number of starships
#define NUM_STARSHIPS 10

// Define the maximum speed of a starship
#define MAX_SPEED 10

// Define the maximum range of a starship
#define MAX_RANGE 10

// Define the maximum number of weapons on a starship
#define MAX_WEAPONS 5

// Define the maximum damage of a weapon
#define MAX_DAMAGE 10

// Define the types of weapons
enum weapon_type {
  WEAPON_TYPE_LASER,
  WEAPON_TYPE_MISSILE,
  WEAPON_TYPE_TORPEDO
};

// Define the structure of a starship
struct starship {
  char name[20];
  int speed;
  int range;
  int weapons[MAX_WEAPONS];
  int num_weapons;
};

// Define the structure of a universe
struct universe {
  struct starship starships[NUM_STARSHIPS];
};

// Create a new universe
struct universe *create_universe() {
  struct universe *universe = malloc(sizeof(struct universe));
  if (universe == NULL) {
    return NULL;
  }

  // Initialize the universe
  for (int i = 0; i < NUM_STARSHIPS; i++) {
    // Generate a random name for the starship
    sprintf(universe->starships[i].name, "Starship %d", i);

    // Generate a random speed for the starship
    universe->starships[i].speed = rand() % MAX_SPEED + 1;

    // Generate a random range for the starship
    universe->starships[i].range = rand() % MAX_RANGE + 1;

    // Generate a random number of weapons for the starship
    universe->starships[i].num_weapons = rand() % MAX_WEAPONS + 1;

    // Generate random weapons for the starship
    for (int j = 0; j < universe->starships[i].num_weapons; j++) {
      universe->starships[i].weapons[j] = rand() % MAX_DAMAGE + 1;
    }
  }

  return universe;
}

// Destroy a universe
void destroy_universe(struct universe *universe) {
  if (universe != NULL) {
    free(universe);
  }
}

// Print a universe
void print_universe(struct universe *universe) {
  for (int i = 0; i < NUM_STARSHIPS; i++) {
    printf("Starship %d:\n", i);
    printf("  Name: %s\n", universe->starships[i].name);
    printf("  Speed: %d\n", universe->starships[i].speed);
    printf("  Range: %d\n", universe->starships[i].range);
    printf("  Weapons: ");
    for (int j = 0; j < universe->starships[i].num_weapons; j++) {
      printf("%d ", universe->starships[i].weapons[j]);
    }
    printf("\n");
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create a universe
  struct universe *universe = create_universe();
  if (universe == NULL) {
    printf("Error: could not create universe\n");
    return 1;
  }

  // Print the universe
  print_universe(universe);

  // Destroy the universe
  destroy_universe(universe);

  return 0;
}