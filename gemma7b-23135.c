//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the grid size
#define GRID_SIZE 20

// Define the pac-man direction
#define LEFT 0
#define RIGHT 1
#define UP 2
#define DOWN 3

// Define the food location
#define FOOD_X 10
#define FOOD_Y 10

// Define the border location
#define BORDER_X 0
#define BORDER_Y 0

// Define the game speed
#define SPEED 5

// Declare the pac-man position
int pac_x = BORDER_X + 1;
int pac_y = BORDER_Y + 1;

// Declare the food position
int food_x = FOOD_X;
int food_y = FOOD_Y;

// Declare the direction of pac-man
int direction = RIGHT;

// Game loop flag
int game_on = 1;

// Timer variable
int timer = 0;

void draw_grid() {
  for (int x = BORDER_X; x < GRID_SIZE + BORDER_X; x++) {
    for (int y = BORDER_Y; y < GRID_SIZE + BORDER_Y; y++) {
      if (x == pac_x && y == pac_y) {
        printf("P");
      } else if (x == food_x && y == food_y) {
        printf("F");
      } else if (x == BORDER_X || x == GRID_SIZE + BORDER_X - 1 || y == BORDER_Y || y == GRID_SIZE + BORDER_Y - 1) {
        printf("#");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

void move_pac() {
  switch (direction) {
    case LEFT:
      pac_x--;
      break;
    case RIGHT:
      pac_x++;
      break;
    case UP:
      pac_y--;
      break;
    case DOWN:
      pac_y++;
      break;
  }
}

void eat_food() {
  if (pac_x == food_x && pac_y == food_y) {
    food_x = rand() % GRID_SIZE;
    food_y = rand() % GRID_SIZE;
  }
}

void check_border() {
  if (pac_x < BORDER_X || pac_x >= GRID_SIZE + BORDER_X - 1) {
    direction = (direction == LEFT) ? RIGHT : LEFT;
  }
  if (pac_y < BORDER_Y || pac_y >= GRID_SIZE + BORDER_Y - 1) {
    direction = (direction == UP) ? DOWN : UP;
  }
}

void game_loop() {
  timer++;
  if (timer % SPEED == 0) {
    move_pac();
    eat_food();
    check_border();
  }
  draw_grid();
  if (pac_x == food_x && pac_y == food_y) {
    printf("You win!");
    game_on = 0;
  } else if (timer == 100) {
    printf("Game over!");
    game_on = 0;
  }
}

int main() {
  srand(time(NULL));
  while (game_on) {
    game_loop();
  }

  return 0;
}