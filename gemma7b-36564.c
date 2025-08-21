//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 20
#define HEIGHT 20

typedef struct Pacman {
  int x, y, dir, speed;
} Pacman;

Pacman pacman;

void draw_map(int **map, Pacman pac) {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (map[y][x] == 1) {
        printf("%c ", 'O');
      } else if (pac.x == x && pac.y == y) {
        printf("%c ", 'P');
      } else {
        printf("%c ", '.');
      }
    }
    printf("\n");
  }
}

void move_pacman(Pacman pac) {
  switch (pac.dir) {
    case 0:
      pac.x++;
      break;
    case 1:
      pac.y++;
      break;
    case 2:
      pac.x--;
      break;
    case 3:
      pac.y--;
      break;
  }
}

int main() {
  int map[HEIGHT][WIDTH] = {{1, 1, 1, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
                              {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1},
                              {1, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 1, 1, 1, 0, 0, 1},
                              {1, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 1, 1, 1, 0, 0, 1},
                              {1, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 1, 1, 1, 0, 0, 1},
                              {1, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 1, 1, 1, 0, 0, 1},
                              {1, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 1, 1, 1, 0, 0, 1},
                              {1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 1}
  };

  pacman.x = 0;
  pacman.y = 0;
  pacman.dir = 0;
  pacman.speed = 1;

  while (1) {
    draw_map(map, pacman);
    move_pacman(pacman);
    if (map[pacman.y][pacman.x] == 0) {
      break;
    }
    sleep(pacman.speed);
  }

  return 0;
}