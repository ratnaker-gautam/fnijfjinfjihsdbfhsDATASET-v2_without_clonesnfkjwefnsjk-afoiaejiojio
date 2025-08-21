//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 80
#define BOARD_SIZE (HEIGHT * WIDTH)

void init_board(char board[BOARD_SIZE]) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    board[i] = rand() % 2 == 0? '.' : 'o';
  }
}

void print_board(const char board[BOARD_SIZE]) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", board[i * WIDTH + j]);
    }
    printf("\n");
  }
}

int count_neighbors(const char board[BOARD_SIZE], int x, int y) {
  int count = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      int nx = (x + i + HEIGHT) % HEIGHT;
      int ny = (y + j + WIDTH) % WIDTH;
      count += board[(nx * WIDTH + ny) / BOARD_SIZE] == 'o';
    }
  }
  return count;
}

void next_generation(char board[BOARD_SIZE]) {
  char new_board[BOARD_SIZE];
  for (int i = 0; i < BOARD_SIZE; i++) {
    int x = i / WIDTH;
    int y = i % WIDTH;
    int neighbors = count_neighbors(board, x, y);
    if (neighbors == 3) {
      new_board[i] = 'o';
    } else if (neighbors == 2 && board[i] == 'o') {
      new_board[i] = 'o';
    } else if (neighbors!= 2 && board[i] == 'o') {
      new_board[i] = '.';
    } else if (neighbors == 3 && board[i] == '.') {
      new_board[i] = 'o';
    } else {
      new_board[i] = board[i];
    }
  }
  memcpy(board, new_board, BOARD_SIZE);
}

int main() {
  srand(time(NULL));
  char board[BOARD_SIZE];
  init_board(board);

  while (1) {
    print_board(board);
    next_generation(board);
  }

  return 0;
}