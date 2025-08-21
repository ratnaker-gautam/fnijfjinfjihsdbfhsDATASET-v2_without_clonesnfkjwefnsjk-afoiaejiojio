//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 10
#define PAC_MAN_SIZE 5

typedef struct Pacman {
  int x, y;
  int dx, dy;
  int speed;
  char direction;
} Pacman;

Pacman pacman;

void initializePacman() {
  pacman.x = GRID_SIZE / 2;
  pacman.y = GRID_SIZE - 1;
  pacman.dx = 0;
  pacman.dy = -1;
  pacman.speed = 5;
  pacman.direction = 'w';
}

void drawPacman() {
  for (int x = pacman.x - PAC_MAN_SIZE / 2; x < pacman.x + PAC_MAN_SIZE / 2; x++) {
    for (int y = pacman.y - PAC_MAN_SIZE / 2; y < pacman.y + PAC_MAN_SIZE / 2; y++) {
      printf("#");
    }
  }
  printf("O");
}

void movePacman() {
  switch (pacman.direction) {
    case 'w':
      pacman.y--;
      break;
    case 'a':
      pacman.x--;
      break;
    case 's':
      pacman.y++;
      break;
    case 'd':
      pacman.x++;
      break;
  }
  pacman.dx = 0;
  pacman.dy = -1;
}

int main() {
  initializePacman();

  for (int i = 0; i < 100; i++) {
    drawPacman();
    movePacman();
    printf("\n");
  }

  return 0;
}