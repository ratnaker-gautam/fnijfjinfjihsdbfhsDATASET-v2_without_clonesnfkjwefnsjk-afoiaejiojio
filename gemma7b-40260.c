//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 20

typedef struct Pacman {
  int x;
  int y;
  char direction;
} Pacman;

Pacman pac;

void drawBoard() {
  for (int y = 0; y < BOARD_SIZE; y++) {
    for (int x = 0; x < BOARD_SIZE; x++) {
      if (x == pac.x && y == pac.y) {
        printf("O ");
      } else if (x == 0 && y == 0) {
        printf("A ");
      } else {
        printf(". ");
      }
    }
    printf("\n");
  }
}

void movePacman() {
  switch (pac.direction) {
    case 'w':
      pac.y--;
      break;
    case 'a':
      pac.x--;
      break;
    case 's':
      pac.y++;
      break;
    case 'd':
      pac.x++;
      break;
  }
}

void handleInput() {
  char input;
  printf("Enter direction: ");
  scanf(" %c", &input);
  pac.direction = input;
}

int main() {
  pac.x = 10;
  pac.y = 10;
  pac.direction = 'w';

  while (1) {
    drawBoard();
    movePacman();
    handleInput();
  }

  return 0;
}