//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
  int x, y;
  char symbol;
  int health;
} Entity;

typedef struct {
  char tile;
  int passable;
} Tile;

Tile map[WIDTH][HEIGHT];
Entity player;
Entity enemies[10];

void initMap() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      map[i][j].tile = '.';
      map[i][j].passable = 1;
    }
  }

  // Generate some walls
  for (int i = 0; i < WIDTH; i++) {
    map[i][0].tile = '#';
    map[i][HEIGHT - 1].tile = '#';
  }
  for (int j = 0; j < HEIGHT; j++) {
    map[0][j].tile = '#';
    map[WIDTH - 1][j].tile = '#';
  }

  // Generate some obstacles
  for (int i = 0; i < 10; i++) {
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    if (map[x][y].passable) {
      map[x][y].tile = 'X';
      map[x][y].passable = 0;
    }
  }
}

void initPlayer() {
  player.x = WIDTH / 2;
  player.y = HEIGHT / 2;
  player.symbol = '@';
  player.health = 10;
}

void initEnemies() {
  for (int i = 0; i < 10; i++) {
    enemies[i].x = rand() % WIDTH;
    enemies[i].y = rand() % HEIGHT;
    enemies[i].symbol = 'E';
    enemies[i].health = 5;
  }
}

void printMap() {
  for (int j = 0; j < HEIGHT; j++) {
    for (int i = 0; i < WIDTH; i++) {
      if (player.x == i && player.y == j) {
        printf("%c", player.symbol);
      } else {
        printf("%c", map[i][j].tile);
      }
    }
    printf("\n");
  }
}

void movePlayer(int dx, int dy) {
  int newX = player.x + dx;
  int newY = player.y + dy;

  if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT && map[newX][newY].passable) {
    player.x = newX;
    player.y = newY;
  }
}

int main() {
  srand(time(NULL));

  initMap();
  initPlayer();
  initEnemies();

  while (1) {
    printMap();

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
      case 'q':
        exit(0);
        break;
    }
  }

  return 0;
}