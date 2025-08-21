//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 20
#define PACMAN_SIZE 5

typedef struct Pacman {
  int x;
  int y;
  int direction;
} Pacman;

Pacman pacman;
int food_x;
int food_y;

void initialize_game() {
  pacman.x = 0;
  pacman.y = 0;
  pacman.direction = 1;
  food_x = rand() % BOARD_SIZE;
  food_y = rand() % BOARD_SIZE;
}

void draw_board() {
  for (int y = 0; y < BOARD_SIZE; y++) {
    for (int x = 0; x < BOARD_SIZE; x++) {
      if (x == pacman.x && y == pacman.y) {
        printf("O");
      } else if (x == food_x && y == food_y) {
        printf("$");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

void move_pacman() {
  switch (pacman.direction) {
    case 1:
      pacman.x++;
      break;
    case 2:
      pacman.y++;
      break;
    case 3:
      pacman.x--;
      break;
    case 4:
      pacman.y--;
      break;
  }

  if (pacman.x >= BOARD_SIZE - PACMAN_SIZE || pacman.x < 0) {
    pacman.direction = 3 - pacman.direction;
  }

  if (pacman.y >= BOARD_SIZE - PACMAN_SIZE || pacman.y < 0) {
    pacman.direction = 4 - pacman.direction;
  }
}

void main() {
  initialize_game();

  for (int i = 0; i < 100; i++) {
    draw_board();
    move_pacman();
  }

  draw_board();
  printf("Game Over!");
}