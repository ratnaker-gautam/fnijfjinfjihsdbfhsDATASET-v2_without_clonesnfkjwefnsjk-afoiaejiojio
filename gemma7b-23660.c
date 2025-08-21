//Gemma-7B DATASET v1.0 Category: Procedural Space Adventure ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of asteroids
#define MAX_ASTEROIDS 10

// Define the asteroid structure
typedef struct Asteroid {
  int x;
  int y;
  int size;
} Asteroid;

// Function to generate an asteroid
Asteroid generate_asteroid() {
  Asteroid asteroid;

  asteroid.x = rand() % 1000;
  asteroid.y = rand() % 1000;
  asteroid.size = rand() % MAX_ASTEROIDS;

  return asteroid;
}

// Function to draw an asteroid
void draw_asteroid(Asteroid asteroid) {
  int i;

  for (i = 0; i < asteroid.size; i++) {
    printf("*\n");
  }

  printf("(");
  printf("%d, %d)", asteroid.x, asteroid.y);
  printf(")\n");
}

int main() {
  int num_asteroids = 5;
  Asteroid asteroids[num_asteroids];

  // Generate asteroids
  for (int i = 0; i < num_asteroids; i++) {
    asteroids[i] = generate_asteroid();
  }

  // Draw asteroids
  for (int i = 0; i < num_asteroids; i++) {
    draw_asteroid(asteroids[i]);
  }

  return 0;
}