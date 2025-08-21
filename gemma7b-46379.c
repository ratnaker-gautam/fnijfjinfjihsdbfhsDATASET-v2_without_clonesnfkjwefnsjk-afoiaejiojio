//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

#define MAP_SIZE 20
#define PAC_MAN_SIZE 5

typedef struct Pacman {
  int x;
  int y;
  int direction;
} Pacman;

Pacman pac_man;

void draw_map() {
  for (int y = 0; y < MAP_SIZE; y++) {
    for (int x = 0; x < MAP_SIZE; x++) {
      if (x == pac_man.x && y == pac_man.y) {
        printf("O");
      } else if (x == 0 || x == MAP_SIZE - 1) {
        printf("|");
      } else if (y == 0 || y == MAP_SIZE - 1) {
        printf("-");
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
      pac_man.x++;
      break;
    case 1:
      pac_man.x--;
      break;
    case 2:
      pac_man.y++;
      break;
    case 3:
      pac_man.y--;
      break;
  }
}

void check_boundaries() {
  if (pac_man.x < 0) {
    pac_man.direction = 1;
  } else if (pac_man.x >= MAP_SIZE - PAC_MAN_SIZE) {
    pac_man.direction = 0;
  } else if (pac_man.y < 0) {
    pac_man.direction = 3;
  } else if (pac_man.y >= MAP_SIZE - PAC_MAN_SIZE) {
    pac_man.direction = 2;
  }
}

void play_game() {
  draw_map();
  move_pac_man();
  check_boundaries();
  play_game();
}

int main() {
  pac_man.x = MAP_SIZE / 2;
  pac_man.y = MAP_SIZE / 2;
  pac_man.direction = 0;

  play_game();

  return 0;
}