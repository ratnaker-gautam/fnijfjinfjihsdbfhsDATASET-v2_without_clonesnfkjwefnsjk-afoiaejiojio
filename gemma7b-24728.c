//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 20
#define PACMAN_SIZE 5

typedef struct Pacman {
  int x, y;
  int direction;
} Pacman;

void initializePacman(Pacman *pacman) {
  pacman->x = BOARD_SIZE / 2;
  pacman->y = BOARD_SIZE - 1;
  pacman->direction = 1;
}

void movePacman(Pacman *pacman) {
  switch (pacman->direction) {
    case 1:
      pacman->x++;
      break;
    case 2:
      pacman->y--;
      break;
    case 3:
      pacman->x--;
      break;
    case 4:
      pacman->y++;
      break;
  }
}

void drawPacman(Pacman *pacman) {
  for (int x = 0; x < PACMAN_SIZE; x++) {
    for (int y = 0; y < PACMAN_SIZE; y++) {
      if (x == pacman->x && y == pacman->y) {
        printf("%c", '*');
      } else {
        printf("%c", '.');
      }
    }
  }
  printf("\n");
}

int main() {
  Pacman pacman;
  initializePacman(&pacman);

  for (int i = 0; i < 100; i++) {
    movePacman(&pacman);
    drawPacman(&pacman);
  }

  return 0;
}