//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 28
#define HEIGHT 31

enum {
  EMPTY, WALL, PACMAN, GHOST
};

int board[HEIGHT][WIDTH];
int pacX, pacY;
int ghosts[4][2];

void init() {
  srand(time(NULL));
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (y == 0 || y == HEIGHT - 1 || x == 0 || x == WIDTH - 1) {
        board[y][x] = WALL;
      } else {
        board[y][x] = rand() % 10 < 5 ? EMPTY : WALL;
      }
    }
  }
  pacX = WIDTH / 2;
  pacY = HEIGHT / 2;
  for (int i = 0; i < 4; i++) {
    ghosts[i][0] = rand() % (WIDTH - 2) + 1;
    ghosts[i][1] = rand() % (HEIGHT - 2) + 1;
  }
}

void draw() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      switch (board[y][x]) {
        case EMPTY: printf(" "); break;
        case WALL: printf("#"); break;
        case PACMAN: printf("O"); break;
        case GHOST: printf("%c", "BGPR"[rand() % 4]); break;
      }
    }
    printf("\n");
  }
}

int main() {
  init();
  while (1) {
    draw();
    int ch = getchar();
    switch (ch) {
      case 'w': if (board[pacY - 1][pacX] != WALL) pacY--; break;
      case 'a': if (board[pacY][pacX - 1] != WALL) pacX--; break;
      case 's': if (board[pacY + 1][pacX] != WALL) pacY++; break;
      case 'd': if (board[pacY][pacX + 1] != WALL) pacX++; break;
    }
  }
}