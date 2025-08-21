//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
  int x, y;
} Point;

typedef struct {
  Point position;
  int direction;
} Snake;

typedef struct {
  Point position;
  int type;
} Food;

int main() {
  // Initialize the game board
  char board[MAX_SIZE][MAX_SIZE];
  for (int i = 0; i < MAX_SIZE; i++) {
    for (int j = 0; j < MAX_SIZE; j++) {
      board[i][j] = ' ';
    }
  }

  // Initialize the snake
  Snake snake;
  snake.position.x = MAX_SIZE / 2;
  snake.position.y = MAX_SIZE / 2;
  snake.direction = 0;

  // Initialize the food
  Food food;
  food.position.x = rand() % MAX_SIZE;
  food.position.y = rand() % MAX_SIZE;
  food.type = 0;

  // Main game loop
  while (1) {
    // Update the snake's position
    switch (snake.direction) {
      case 0:
        snake.position.y--;
        break;
      case 1:
        snake.position.x++;
        break;
      case 2:
        snake.position.y++;
        break;
      case 3:
        snake.position.x--;
        break;
    }

    // Check if the snake has eaten the food
    if (snake.position.x == food.position.x && snake.position.y == food.position.y) {
      // Increase the snake's length
      snake.position.x += (snake.direction % 2 == 0) ? 1 : 0;
      snake.position.y += (snake.direction % 2 == 1) ? 1 : 0;

      // Generate a new food
      food.position.x = rand() % MAX_SIZE;
      food.position.y = rand() % MAX_SIZE;
    }

    // Check if the snake has hit itself or the wall
    if (snake.position.x < 0 || snake.position.x >= MAX_SIZE || snake.position.y < 0 || snake.position.y >= MAX_SIZE) {
      break;
    }

    // Draw the game board
    for (int i = 0; i < MAX_SIZE; i++) {
      for (int j = 0; j < MAX_SIZE; j++) {
        if (i == snake.position.y && j == snake.position.x) {
          board[i][j] = '*';
        } else if (i == food.position.y && j == food.position.x) {
          board[i][j] = 'F';
        } else {
          board[i][j] = ' ';
        }
      }
    }

    // Print the game board
    for (int i = 0; i < MAX_SIZE; i++) {
      for (int j = 0; j < MAX_SIZE; j++) {
        printf("%c", board[i][j]);
      }
      printf("\n");
    }

    // Get the player's input
    char input = getchar();

    // Update the snake's direction
    switch (input) {
      case 'w':
        snake.direction = 0;
        break;
      case 'd':
        snake.direction = 1;
        break;
      case 's':
        snake.direction = 2;
        break;
      case 'a':
        snake.direction = 3;
        break;
    }
  }

  // Game over
  printf("Game over!\n");

  return 0;
}