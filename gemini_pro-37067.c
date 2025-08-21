//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Our galaxy's procedural playground
typedef struct {
  int x, y, z; // Spatial coordinates
  int type; // Planet type: 0=star, 1=gas giant, 2=terrestrial
  char name[32]; // Planet name
} Planet;

// Galaxy dimensions
#define GALAXY_WIDTH 100
#define GALAXY_HEIGHT 100
#define GALAXY_DEPTH 100

// Planet types
#define PLANET_TYPE_STAR 0
#define PLANET_TYPE_GAS_GIANT 1
#define PLANET_TYPE_TERRESTRIAL 2

// Initialize the galaxy with random planets
void init_galaxy(Planet galaxy[GALAXY_WIDTH][GALAXY_HEIGHT][GALAXY_DEPTH]) {
  srand(time(NULL));
  for (int x = 0; x < GALAXY_WIDTH; x++) {
    for (int y = 0; y < GALAXY_HEIGHT; y++) {
      for (int z = 0; z < GALAXY_DEPTH; z++) {
        galaxy[x][y][z].x = x;
        galaxy[x][y][z].y = y;
        galaxy[x][y][z].z = z;
        galaxy[x][y][z].type = rand() % 3;
        sprintf(galaxy[x][y][z].name, "Planet %03d-%03d-%03d", x, y, z);
      }
    }
  }
}

// Print the galaxy in all its glory
void print_galaxy(Planet galaxy[GALAXY_WIDTH][GALAXY_HEIGHT][GALAXY_DEPTH]) {
  for (int x = 0; x < GALAXY_WIDTH; x++) {
    for (int y = 0; y < GALAXY_HEIGHT; y++) {
      for (int z = 0; z < GALAXY_DEPTH; z++) {
        printf("%s (%d, %d, %d) -> %s\n", galaxy[x][y][z].name, galaxy[x][y][z].x, galaxy[x][y][z].y, galaxy[x][y][z].z, galaxy[x][y][z].type == PLANET_TYPE_STAR ? "star" : galaxy[x][y][z].type == PLANET_TYPE_GAS_GIANT ? "gas giant" : "terrestrial");
      }
    }
  }
}

// Navigate the galaxy like a cosmic nomad
void navigate_galaxy(Planet galaxy[GALAXY_WIDTH][GALAXY_HEIGHT][GALAXY_DEPTH]) {
  int x = 0, y = 0, z = 0;
  while (1) {
    printf("\nCurrent location: %s (%d, %d, %d)\n", galaxy[x][y][z].name, x, y, z);
    printf("Possible destinations:\n");
    if (x > 0) printf("  - West (%d, %d, %d)\n", x - 1, y, z);
    if (x < GALAXY_WIDTH - 1) printf("  - East (%d, %d, %d)\n", x + 1, y, z);
    if (y > 0) printf("  - North (%d, %d, %d)\n", x, y - 1, z);
    if (y < GALAXY_HEIGHT - 1) printf("  - South (%d, %d, %d)\n", x, y + 1, z);
    if (z > 0) printf("  - Up (%d, %d, %d)\n", x, y, z - 1);
    if (z < GALAXY_DEPTH - 1) printf("  - Down (%d, %d, %d)\n", x, y, z + 1);
    char input[8];
    printf("Enter destination (e.g., \"East\"): ");
    scanf("%s", input);
    if (!strcmp(input, "West"))  x--;
    else if (!strcmp(input, "East")) x++;
    else if (!strcmp(input, "North")) y--;
    else if (!strcmp(input, "South")) y++;
    else if (!strcmp(input, "Up"))    z--;
    else if (!strcmp(input, "Down"))  z++;
    else printf("Invalid input\n");
  }
}

int main() {
  // Initialize our cosmic sandbox
  Planet galaxy[GALAXY_WIDTH][GALAXY_HEIGHT][GALAXY_DEPTH];
  init_galaxy(galaxy);

  // Set sail among the celestial wonders
  navigate_galaxy(galaxy);

  return 0;
}