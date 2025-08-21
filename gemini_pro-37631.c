//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 28
#define HEIGHT 31

char board[WIDTH][HEIGHT];
int pacx, pacy;
int score;
int lives;

void setup() {
  for (int x = 0; x < WIDTH; x++) {
    for (int y = 0; y < HEIGHT; y++) {
      board[x][y] = ' ';
    }
  }
  pacx = WIDTH / 2;
  pacy = HEIGHT / 2;
  score = 0;
  lives = 3;
}

void draw() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      printf("%c", board[x][y]);
    }
    printf("\n");
  }
  printf("Score: %d Lives: %d\n", score, lives);
}

void move() {
  int dx = 0, dy = 0;
  switch (getchar()) {
  case 'a': dx = -1; break;
  case 'w': dy = -1; break;
  case 'd': dx = 1; break;
  case 's': dy = 1; break;
  }
  if (board[pacx + dx][pacy + dy] != '#') {
    pacx += dx;
    pacy += dy;
    if (board[pacx][pacy] == '.') {
      score++;
      board[pacx][pacy] = ' ';
    }
  }
}

int main() {
  srand(time(NULL));
  setup();
  while (lives > 0) {
    draw();
    move();
  }
  return 0;
}