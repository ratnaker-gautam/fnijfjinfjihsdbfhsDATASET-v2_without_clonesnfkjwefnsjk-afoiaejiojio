//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

char board[80][80];
int  width, height, turn;

void init(int w, int h) {
  width  = w;
  height = h;
  for (int i = 0; i < height; i++)
    for (int j = 0; j < width; j++)
      board[i][j] = ' ';
}

void print() {
  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      printf("%c", board[i][j]);
    }
    puts("");
  }
  puts("--------------------------------------------------");
}

void add(int x, int y) {
  if (x >= 0 && x < width && y >= 0 && y < height) {
    board[y][x] = '*';
  }
}

void update() {
  char tmp[height][width];
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      int count = 0;
      for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
          if (x + i >= 0 && x + i < width && y + j >= 0 && y + j < height) {
            count += (board[y + j][x + i] == '*') ? 1 : 0;
          }
        }
      }
      if (board[y][x] == '*')
        count--;
      if (count == 3)
        tmp[y][x] = '*';
      else if (count == 2)
        tmp[y][x] = board[y][x];
      else
        tmp[y][x] = ' ';
    }
  }
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      board[y][x] = tmp[y][x];
    }
  }
  turn++;
}

int main() {
  init(80, 80);
  add(20, 20);
  add(20, 21);
  add(21, 20);
  add(21, 22);
  add(22, 21);
  print();
  while (1) {
    getchar();
    update();
    print();
  }
  return 0;
}