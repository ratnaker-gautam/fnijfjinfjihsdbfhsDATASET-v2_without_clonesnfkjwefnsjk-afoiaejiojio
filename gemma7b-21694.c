//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 25
#define SHIP_SIZE 5

typedef struct Ship {
  int x, y, direction, alive;
  char direction_str[4];
} Ship;

Ship ships[SHIP_SIZE];

void initialize_ships() {
  for (int i = 0; i < SHIP_SIZE; i++) {
    ships[i].x = rand() % COLS;
    ships[i].y = rand() % ROWS;
    ships[i].direction = rand() % 2;
    ships[i].alive = 1;
    switch (ships[i].direction) {
      case 0:
        ships[i].direction_str[0] = 'H';
        ships[i].direction_str[1] = 'V';
        break;
      case 1:
        ships[i].direction_str[0] = 'V';
        ships[i].direction_str[1] = 'H';
        break;
    }
  }
}

void draw_board() {
  for (int r = 0; r < ROWS; r++) {
    for (int c = 0; c < COLS; c++) {
      int is_ship = 0;
      for (int i = 0; i < SHIP_SIZE; i++) {
        if (ships[i].x == c && ships[i].y == r) {
          is_ship = 1;
        }
      }
      printf("%c ", is_ship ? 'S' : '.');
    }
    printf("\n");
  }
}

void move_ships() {
  for (int i = 0; i < SHIP_SIZE; i++) {
    switch (ships[i].direction) {
      case 0:
        ships[i].x += ships[i].direction * 2;
        break;
      case 1:
        ships[i].y += ships[i].direction * 2;
        break;
    }
  }
}

int main() {
  initialize_ships();
  draw_board();
  move_ships();
  draw_board();

  return 0;
}