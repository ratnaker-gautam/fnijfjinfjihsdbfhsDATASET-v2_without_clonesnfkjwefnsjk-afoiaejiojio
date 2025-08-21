//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 20
#define PACMAN_SIZE 5

typedef struct Pacman {
  int x, y;
  int direction;
} Pacman;

void draw_board(Pacman pac) {
  for (int y = 0; y < BOARD_SIZE; y++) {
    for (int x = 0; x < BOARD_SIZE; x++) {
      if (x == pac.x && y == pac.y) {
        printf("O ");
      } else {
        printf(". ");
      }
    }
    printf("\n");
  }
}

void move_pacman(Pacman *pac) {
  switch (pac->direction) {
    case 0:
      pac->y--;
      break;
    case 1:
      pac->x++;
      break;
    case 2:
      pac->y++;
      break;
    case 3:
      pac->x--;
      break;
  }

  if (pac->x < 0) pac->x = 0;
  if (pac->x >= BOARD_SIZE - 1) pac->x = BOARD_SIZE - 1;
  if (pac->y < 0) pac->y = 0;
  if (pac->y >= BOARD_SIZE - 1) pac->y = BOARD_SIZE - 1;
}

int main() {
  Pacman pac;
  pac.x = 10;
  pac.y = 10;
  pac.direction = 1;

  draw_board(pac);
  move_pacman(&pac);
  draw_board(pac);

  return 0;
}