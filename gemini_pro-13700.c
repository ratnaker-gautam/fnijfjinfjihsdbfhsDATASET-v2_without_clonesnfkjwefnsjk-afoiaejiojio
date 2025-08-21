//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 25

char world[WIDTH][HEIGHT];
int playerX, playerY;

void initWorld() {
  for (int x = 0; x < WIDTH; x++) {
    for (int y = 0; y < HEIGHT; y++) {
      if (rand() % 100 < 70) {
        world[x][y] = '.';
      } else {
        world[x][y] = '#';
      }
    }
  }
}

void printWorld() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      printf("%c", world[x][y]);
    }
    printf("\n");
  }
}

void movePlayer(int dx, int dy) {
  if (world[playerX + dx][playerY + dy] == '.') {
    world[playerX][playerY] = '.';
    playerX += dx;
    playerY += dy;
    world[playerX][playerY] = '@';
  }
}

int main() {
  srand(time(NULL));
  initWorld();
  playerX = WIDTH / 2;
  playerY = HEIGHT / 2;
  world[playerX][playerY] = '@';

  while (1) {
    printWorld();
    char input = getchar();
    switch (input) {
      case 'h':
        movePlayer(-1, 0);
        break;
      case 'j':
        movePlayer(0, 1);
        break;
      case 'k':
        movePlayer(0, -1);
        break;
      case 'l':
        movePlayer(1, 0);
        break;
      case 'q':
        return 0;
    }
  }

  return 0;
}