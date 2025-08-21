//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

char map[HEIGHT][WIDTH];

int playerX, playerY;

void initMap() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      map[y][x] = '.';
    }
  }
}

void placePlayer() {
  playerX = rand() % WIDTH;
  playerY = rand() % HEIGHT;
}

void displayMap() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      printf("%c", map[y][x]);
    }
    printf("\n");
  }
}

void movePlayer(int dx, int dy) {
  int newX = playerX + dx;
  int newY = playerY + dy;

  if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT) {
    map[playerY][playerX] = '.';
    playerX = newX;
    playerY = newY;
    map[playerY][playerX] = '@';
  }
}

int main() {
  srand(time(NULL));

  initMap();
  placePlayer();

  displayMap();

  while (1) {
    char input = getchar();

    switch (input) {
      case 'w':
        movePlayer(0, -1);
        break;
      case 's':
        movePlayer(0, 1);
        break;
      case 'a':
        movePlayer(-1, 0);
        break;
      case 'd':
        movePlayer(1, 0);
        break;
    }

    displayMap();
  }

  return 0;
}