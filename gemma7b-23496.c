//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

#define PACMAN_SIZE 5

typedef struct Pacman {
  int x;
  int y;
  int direction;
} Pacman;

Pacman pacman;

void initializePacman() {
  pacman.x = WIDTH / 2;
  pacman.y = HEIGHT - 1;
  pacman.direction = 0;
}

void movePacman() {
  switch (pacman.direction) {
    case 0:
      pacman.x--;
      break;
    case 1:
      pacman.y--;
      break;
    case 2:
      pacman.x++;
      break;
    case 3:
      pacman.y++;
      break;
  }
}

void drawPacman() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (x == pacman.x && y == pacman.y) {
        printf("O");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

int main() {
  initializePacman();

  while (1) {
    movePacman();
    drawPacman();

    if (pacman.x == WIDTH - PACMAN_SIZE || pacman.x == 0) {
      pacman.direction = (pacman.direction + 1) % 4;
    }
    if (pacman.y == HEIGHT - PACMAN_SIZE) {
      pacman.direction = (pacman.direction + 1) % 4;
    }

    sleep(0.1);
  }

  return 0;
}