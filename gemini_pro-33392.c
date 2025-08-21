//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

typedef struct {
  int x, y;
} point;

typedef struct {
  point pos;
  int dir;
} snake;

int main() {
  srand(time(NULL));

  int width = 20, height = 20;
  int score = 0;
  point food;
  snake snake;

  char grid[width][height];
  for (int i = 0; i < width; i++) {
    for (int j = 0; j < height; j++) {
      grid[i][j] = ' ';
    }
  }

  snake.pos.x = width / 2;
  snake.pos.y = height / 2;
  snake.dir = rand() % 4;

  food.x = rand() % width;
  food.y = rand() % height;

  while (1) {
    // Check if snake has eaten itself
    for (int i = 1; i < snake.pos.x; i++) {
      if (snake.pos.x == grid[i][snake.pos.y]) {
        goto game_over;
      }
    }

    // Check if snake has eaten food
    if (snake.pos.x == food.x && snake.pos.y == food.y) {
      score++;
      food.x = rand() % width;
      food.y = rand() % height;
    }

    // Move snake
    switch (snake.dir) {
      case 0: // Up
        snake.pos.y--;
        break;
      case 1: // Right
        snake.pos.x++;
        break;
      case 2: // Down
        snake.pos.y++;
        break;
      case 3: // Left
        snake.pos.x--;
        break;
    }

    // Check if snake has hit a wall
    if (snake.pos.x < 0 || snake.pos.x >= width || snake.pos.y < 0 || snake.pos.y >= height) {
      goto game_over;
    }

    // Clear the screen
    system("clear");

    // Draw the grid
    for (int i = 0; i < width; i++) {
      for (int j = 0; j < height; j++) {
        if (i == snake.pos.x && j == snake.pos.y) {
          grid[i][j] = 'O';
        } else if (i == food.x && j == food.y) {
          grid[i][j] = '*';
        } else {
          grid[i][j] = ' ';
        }
      }
    }

    // Print the grid
    for (int i = 0; i < width; i++) {
      for (int j = 0; j < height; j++) {
        printf("%c", grid[i][j]);
      }
      printf("\n");
    }

    // Print the score
    printf("Score: %d\n", score);

    // Get user input
    char c = getchar();
    if (c == 'w' && snake.dir != 2) {
      snake.dir = 0;
    } else if (c == 'd' && snake.dir != 3) {
      snake.dir = 1;
    } else if (c == 's' && snake.dir != 0) {
      snake.dir = 2;
    } else if (c == 'a' && snake.dir != 1) {
      snake.dir = 3;
    } else if (c == 'q') {
      goto game_over;
    }

    // Sleep for a bit
    usleep(100000);
  }

game_over:
  // Clear the screen
  system("clear");

  // Print the game over message
  printf("Game over!\n");
  printf("Score: %d\n", score);

  return 0;
}