//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: careful
#include <stdlib.h>
#include <time.h>

#define MAX_WIDTH 50
#define MAX_HEIGHT 20

// Define the grid of invaders
int invaders[MAX_WIDTH][MAX_HEIGHT] = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

// Define the direction of movement
int dx = 1, dy = 0;

// Define the speed of the invaders
int speed = 1;

// Function to draw the invaders
void draw_invaders() {
  for (int x = 0; x < MAX_WIDTH; x++) {
    for (int y = 0; y < MAX_HEIGHT; y++) {
      if (invaders[x][y] == 1) {
        printf("%c ", 'I');
      } else {
        printf("%c ", ' ');
      }
    }
    printf("\n");
  }
}

// Function to move the invaders
void move_invaders() {
  invaders[dx][dy] = 1;
  dx += speed;

  if (dx >= MAX_WIDTH - 1) {
    dx = MAX_WIDTH - 2;
    dy++;
  }

  if (dy >= MAX_HEIGHT - 1) {
    // Game over
    printf("Game Over!\n");
    exit(0);
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the invaders
  for (int x = 0; x < MAX_WIDTH; x++) {
    for (int y = 0; y < MAX_HEIGHT; y++) {
      invaders[x][y] = 0;
    }
  }

  // Start the game loop
  while (1) {
    draw_invaders();
    move_invaders();
  }

  return 0;
}