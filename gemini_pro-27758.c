//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int map[HEIGHT][WIDTH];
int playerX = WIDTH / 2;
int playerY = HEIGHT / 2;

void generateMap() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      map[i][j] = rand() % 2;
    }
  }
}

void drawMap() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (map[i][j] == 0) {
        printf(".");
      } else {
        printf("#");
      }
    }
    printf("\n");
  }
}

void movePlayer(int dx, int dy) {
  if (playerX + dx >= 0 && playerX + dx < WIDTH && playerY + dy >= 0 && playerY + dy < HEIGHT) {
    playerX += dx;
    playerY += dy;
  }
}

int main() {
  srand(time(NULL));
  generateMap();

  while (1) {
    drawMap();

    int ch = getchar();
    switch (ch) {
      case 'w':
        movePlayer(0, -1);
        break;
      case 'a':
        movePlayer(-1, 0);
        break;
      case 's':
        movePlayer(0, 1);
        break;
      case 'd':
        movePlayer(1, 0);
        break;
      case 'q':
        return 0;
    }
  }

  return 0;
}