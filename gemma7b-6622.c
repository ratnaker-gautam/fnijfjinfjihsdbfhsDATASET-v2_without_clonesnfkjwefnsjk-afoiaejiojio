//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

#define MAP_SIZE 20
#define PACMAN_SIZE 5

typedef struct Pacman {
  int x;
  int y;
  int direction;
} Pacman;

void drawMap(Pacman pac) {
  for (int y = 0; y < MAP_SIZE; y++) {
    for (int x = 0; x < MAP_SIZE; x++) {
      if (x == pac.x && y == pac.y) {
        printf("O ");
      } else if (x == pac.x && y == pac.y - 1) {
        printf("o ");
      } else {
        printf(". ");
      }
    }
    printf("\n");
  }
}

int main() {
  Pacman pac;
  pac.x = 5;
  pac.y = 5;
  pac.direction = 1;

  while (1) {
    drawMap(pac);

    switch (pac.direction) {
      case 1:
        pac.x++;
        break;
      case 2:
        pac.y++;
        break;
      case 3:
        pac.x--;
        break;
      case 4:
        pac.y--;
        break;
    }

    if (pac.x == MAP_SIZE - 1 || pac.x == 0) {
      pac.direction *= -1;
    }

    if (pac.y == MAP_SIZE - 1 || pac.y == 0) {
      pac.direction *= -1;
    }

    sleep(1);
  }

  return 0;
}