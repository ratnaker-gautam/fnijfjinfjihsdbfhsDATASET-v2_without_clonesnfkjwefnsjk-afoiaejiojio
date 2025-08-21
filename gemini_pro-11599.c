//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

typedef enum {
  EMPTY,
  PLAYER,
  ENEMY,
  WALL,
  FUEL
} CellType;

typedef struct {
  int x;
  int y;
} Point;

typedef struct {
  CellType type;
  char symbol;
} Cell;

Cell grid[WIDTH][HEIGHT];

Point player;
Point enemy;
int playerFuel;

void initGrid() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      grid[i][j].type = EMPTY;
      grid[i][j].symbol = ' ';
    }
  }
}

void placePlayer() {
  player.x = WIDTH / 2;
  player.y = HEIGHT / 2;
  grid[player.x][player.y].type = PLAYER;
  grid[player.x][player.y].symbol = '@';
}

void placeEnemy() {
  enemy.x = rand() % WIDTH;
  enemy.y = rand() % HEIGHT;
  while (grid[enemy.x][enemy.y].type != EMPTY) {
    enemy.x = rand() % WIDTH;
    enemy.y = rand() % HEIGHT;
  }
  grid[enemy.x][enemy.y].type = ENEMY;
  grid[enemy.x][enemy.y].symbol = 'E';
}

void placeFuel() {
  int numFuel = 10;
  for (int i = 0; i < numFuel; i++) {
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    while (grid[x][y].type != EMPTY) {
      x = rand() % WIDTH;
      y = rand() % HEIGHT;
    }
    grid[x][y].type = FUEL;
    grid[x][y].symbol = '*';
  }
}

void placeWalls() {
  int numWalls = 15;
  for (int i = 0; i < numWalls; i++) {
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    while (grid[x][y].type != EMPTY) {
      x = rand() % WIDTH;
      y = rand() % HEIGHT;
    }
    grid[x][y].type = WALL;
    grid[x][y].symbol = '#';
  }
}

void drawGrid() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      printf("%c", grid[i][j].symbol);
    }
    printf("\n");
  }
}

void movePlayer(int dx, int dy) {
  int newX = player.x + dx;
  int newY = player.y + dy;

  if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT) {
    if (grid[newX][newY].type == EMPTY || grid[newX][newY].type == FUEL) {
      grid[player.x][player.y].type = EMPTY;
      grid[player.x][player.y].symbol = ' ';
      player.x = newX;
      player.y = newY;
      grid[player.x][player.y].type = PLAYER;
      grid[player.x][player.y].symbol = '@';

      if (grid[newX][newY].type == FUEL) {
        playerFuel += 10;
        grid[newX][newY].type = EMPTY;
        grid[newX][newY].symbol = ' ';
      }
    }
  }
}

void moveEnemy() {
  int dx = player.x - enemy.x;
  int dy = player.y - enemy.y;

  if (abs(dx) > abs(dy)) {
    if (dx > 0) {
      moveEnemy(-1, 0);
    } else {
      moveEnemy(1, 0);
    }
  } else {
    if (dy > 0) {
      moveEnemy(0, -1);
    } else {
      moveEnemy(0, 1);
    }
  }
}

int main() {
  srand(time(NULL));

  initGrid();
  placePlayer();
  placeEnemy();
  placeFuel();
  placeWalls();

  while (1) {
    drawGrid();

    printf("Fuel: %d\n", playerFuel);

    char input;
    scanf(" %c", &input);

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
        return 0;
    }

    moveEnemy();

    if (player.x == enemy.x && player.y == enemy.y) {
      printf("Game Over!\n");
      return 0;
    }
  }

  return 0;
}