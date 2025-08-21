//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 20
#define PAC_SIZE 5
#define DOT_SIZE 2

typedef struct Pacman {
  int x;
  int y;
  int direction;
} Pacman;

Pacman pacman;
int dots[BOARD_SIZE][BOARD_SIZE];

void initializeBoard() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      dots[i][j] = 0;
    }
  }
  pacman.x = 0;
  pacman.y = 0;
  pacman.direction = 1;
}

void drawBoard() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (dots[i][j] == 1) {
        printf("O ");
      } else if (pacman.x == i && pacman.y == j) {
        printf("P ");
      } else {
        printf("  ");
      }
    }
    printf("\n");
  }
}

void movePacman() {
  switch (pacman.direction) {
    case 1:
      pacman.x++;
      break;
    case 2:
      pacman.x--;
      break;
    case 3:
      pacman.y++;
      break;
    case 4:
      pacman.y--;
      break;
  }
}

void eatDot() {
  if (dots[pacman.x][pacman.y] == 1) {
    dots[pacman.x][pacman.y] = 0;
  }
}

void checkCollisions() {
  if (pacman.x < 0 || pacman.x >= BOARD_SIZE) {
    pacman.direction = 2;
  }
  if (pacman.y < 0 || pacman.y >= BOARD_SIZE) {
    pacman.direction = 4;
  }
}

int main() {
  initializeBoard();
  drawBoard();

  while (1) {
    movePacman();
    eatDot();
    checkCollisions();
    drawBoard();

    if (dots[pacman.x][pacman.y] == 0) {
      break;
    }

    sleep(0.1);
  }

  printf("Congratulations! You won!");

  return 0;
}