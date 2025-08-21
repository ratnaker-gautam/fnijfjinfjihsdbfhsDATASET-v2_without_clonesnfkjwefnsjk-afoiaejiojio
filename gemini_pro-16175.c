//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
  // Initialize the game state
  int snake_x[WIDTH * HEIGHT], snake_y[WIDTH * HEIGHT];
  int snake_length = 3;
  int food_x, food_y;
  int direction = 'r';
  int score = 0;

  // Generate the initial food position
  srand(time(NULL));
  food_x = rand() % WIDTH;
  food_y = rand() % HEIGHT;

  // Main game loop
  while (1) {
    // Check for game over
    if (snake_x[0] < 0 || snake_x[0] >= WIDTH || snake_y[0] < 0 || snake_y[0] >= HEIGHT) {
      printf("Game over! Your score was %d\n", score);
      return 0;
    }

    // Check for food consumption
    if (snake_x[0] == food_x && snake_y[0] == food_y) {
      score++;

      // Generate a new food position
      food_x = rand() % WIDTH;
      food_y = rand() % HEIGHT;
    }

    // Move the snake
    for (int i = snake_length - 1; i > 0; i--) {
      snake_x[i] = snake_x[i - 1];
      snake_y[i] = snake_y[i - 1];
    }

    switch (direction) {
      case 'u':
        snake_y[0]--;
        break;
      case 'd':
        snake_y[0]++;
        break;
      case 'l':
        snake_x[0]--;
        break;
      case 'r':
        snake_x[0]++;
        break;
    }

    // Draw the game board
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
        if (snake_x[0] == j && snake_y[0] == i) {
          printf("@");
        } else if (food_x == j && food_y == i) {
          printf("$");
        } else {
          printf(".");
        }
      }
      printf("\n");
    }

    // Get the next direction from the user
    direction = getchar();
  }

  return 0;
}