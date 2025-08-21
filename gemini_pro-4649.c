//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 28
#define HEIGHT 31

char board[HEIGHT][WIDTH];
int pacx, pacy;
int ghostx[4], ghosty[4];
int score = 0;

void init() {
  int i, j;
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      board[i][j] = ' ';
    }
  }
  pacx = 14;
  pacy = 23;
  ghostx[0] = 11;
  ghosty[0] = 6;
  ghostx[1] = 16;
  ghosty[1] = 6;
  ghostx[2] = 11;
  ghosty[2] = 23;
  ghostx[3] = 16;
  ghosty[3] = 23;
}

void draw() {
  int i, j;
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      putchar(board[i][j]);
    }
    putchar('\n');
  }
  printf("Score: %d", score);
}

void update() {
  int i;
  for (i = 0; i < 4; i++) {
    ghostx[i] += (rand() % 3 - 1);
    ghosty[i] += (rand() % 3 - 1);
  }
}

int main() {
  char input;
  init();
  while (1) {
    update();
    draw();
    input = getchar();
    switch (input) {
      case 'w':
        if (board[pacy - 1][pacx] != '#')
          pacy--;
        break;
      case 'a':
        if (board[pacy][pacx - 1] != '#')
          pacx--;
        break;
      case 's':
        if (board[pacy + 1][pacx] != '#')
          pacy++;
        break;
      case 'd':
        if (board[pacy][pacx + 1] != '#')
          pacx++;
        break;
      case 'q':
        return 0;
    }
  }
  return 0;
}