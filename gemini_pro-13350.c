//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25

int map[WIDTH][HEIGHT];
int playerX, playerY;
int level = 1;

void generateMap() {
  for (int x = 0; x < WIDTH; x++) {
    for (int y = 0; y < HEIGHT; y++) {
      map[x][y] = '.';
    }
  }

  // Place the player in the center of the map
  playerX = WIDTH / 2;
  playerY = HEIGHT / 2;

  // Generate rooms
  for (int i = 0; i < level; i++) {
    int roomWidth = rand() % 10 + 5;
    int roomHeight = rand() % 10 + 5;
    int roomX = rand() % (WIDTH - roomWidth);
    int roomY = rand() % (HEIGHT - roomHeight);

    for (int x = roomX; x < roomX + roomWidth; x++) {
      for (int y = roomY; y < roomY + roomHeight; y++) {
        map[x][y] = ' ';
      }
    }
  }

  // Generate corridors
  for (int i = 0; i < level; i++) {
    int corridorLength = rand() % 10 + 5;
    int corridorX = rand() % WIDTH;
    int corridorY = rand() % HEIGHT;
    int corridorDirection = rand() % 2;

    if (corridorDirection == 0) {
      // Horizontal corridor
      for (int x = corridorX; x < corridorX + corridorLength; x++) {
        map[x][corridorY] = ' ';
      }
    } else {
      // Vertical corridor
      for (int y = corridorY; y < corridorY + corridorLength; y++) {
        map[corridorX][y] = ' ';
      }
    }
  }
}

void printMap() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (x == playerX && y == playerY) {
        printf("@");
      } else {
        printf("%c", map[x][y]);
      }
    }
    printf("\n");
  }
}

int main() {
  srand(time(NULL));

  generateMap();

  while (1) {
    printMap();

    char input = getchar();

    switch (input) {
      case 'w':
        if (map[playerX][playerY - 1] == ' ') {
          playerY--;
        }
        break;
      case 's':
        if (map[playerX][playerY + 1] == ' ') {
          playerY++;
        }
        break;
      case 'a':
        if (map[playerX - 1][playerY] == ' ') {
          playerX--;
        }
        break;
      case 'd':
        if (map[playerX + 1][playerY] == ' ') {
          playerX++;
        }
        break;
      case 'q':
        return 0;
    }
  }

  return 0;
}