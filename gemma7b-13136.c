//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: decentralized
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAP_SIZE 20
#define PAC_MAN_SIZE 5

typedef struct PacMan {
  int x;
  int y;
  int direction;
} PacMan;

PacMan pac_man;

void draw_map() {
  for (int y = 0; y < MAP_SIZE; y++) {
    for (int x = 0; x < MAP_SIZE; x++) {
      if (x == pac_man.x && y == pac_man.y) {
        printf("O ");
      } else if (x == 0 || x == MAP_SIZE - 1) {
        printf("||");
      } else if (y == 0) {
        printf("==");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

void move_pac_man() {
  switch (pac_man.direction) {
    case 0:
      pac_man.x--;
      break;
    case 1:
      pac_man.x++;
      break;
    case 2:
      pac_man.y--;
      break;
    case 3:
      pac_man.y++;
      break;
  }
}

int main() {
  pac_man.x = 5;
  pac_man.y = 5;
  pac_man.direction = 0;

  while (1) {
    draw_map();
    move_pac_man();
    sleep(1);
  }

  return 0;
}