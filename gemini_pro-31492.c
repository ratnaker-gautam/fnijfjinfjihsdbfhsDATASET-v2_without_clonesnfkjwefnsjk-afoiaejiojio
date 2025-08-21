//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 20
#define NEIGHBORS 8

typedef struct {
  int x;
  int y;
} point;

int board[BOARD_SIZE][BOARD_SIZE];
int next_board[BOARD_SIZE][BOARD_SIZE];

int get_neighbors(point p) {
  int count = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (i == 0 && j == 0) {
        continue;
      }
      int x = p.x + i;
      int y = p.y + j;
      if (x < 0 || x >= BOARD_SIZE || y < 0 || y >= BOARD_SIZE) {
        continue;
      }
      if (board[x][y]) {
        count++;
      }
    }
  }
  return count;
}

void update_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      point p = {i, j};
      int neighbors = get_neighbors(p);
      if (board[i][j]) {
        if (neighbors < 2 || neighbors > 3) {
          next_board[i][j] = 0;
        } else {
          next_board[i][j] = 1;
        }
      } else {
        if (neighbors == 3) {
          next_board[i][j] = 1;
        } else {
          next_board[i][j] = 0;
        }
      }
    }
  }
  memcpy(board, next_board, sizeof(board));
}

void print_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j]) {
        printf("#");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

int main() {
  srand(time(NULL));
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = rand() % 2;
    }
  }
  while (1) {
    print_board();
    update_board();
    sleep(1);
  }
  return 0;
}