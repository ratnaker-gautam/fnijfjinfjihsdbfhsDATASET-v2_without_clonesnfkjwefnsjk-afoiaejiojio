//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: recursive
#include <stdio.h>
  #include <stdlib.h>
  #include <time.h>
  #include <string.h>

  #define NUM_CELLS 25

  typedef struct {
    int row;
    int col;
  } Cell;

  void init_board(Cell board[NUM_CELLS]) {
    for (int i = 0; i < NUM_CELLS; i++) {
      board[i].row = i / 5;
      board[i].col = i % 5;
    }
  }

  void shuffle_board(Cell board[NUM_CELLS]) {
    int i, j, temp;
    for (i = 0; i < NUM_CELLS; i++) {
      j = rand() % NUM_CELLS;
      temp = board[i].row;
      board[i].row = board[j].row;
      board[j].row = temp;
      temp = board[i].col;
      board[i].col = board[j].col;
      board[j].col = temp;
    }
  }

  void print_board(Cell board[NUM_CELLS]) {
    for (int i = 0; i < 5; i++) {
      for (int j = 0; j < 5; j++) {
        printf("%d ", board[i * 5 + j].row * 5 + board[i * 5 + j].col + 1);
      }
      printf("\n");
    }
  }

  int bingo_check(Cell board[NUM_CELLS], int num) {
    for (int i = 0; i < NUM_CELLS; i++) {
      if (board[i].row == num || board[i].col == num) {
        return 1;
      }
    }
    return 0;
  }

  void bingo_recursive(Cell board[NUM_CELLS], int num) {
    if (num > NUM_CELLS) {
      return;
    }
    if (bingo_check(board, num)) {
      printf("Bingo! Number %d is on the board.\n", num);
      return;
    }
    bingo_recursive(board, num + 1);
  }

  int main() {
    srand(time(NULL));
    Cell board[NUM_CELLS];
    init_board(board);
    shuffle_board(board);
    print_board(board);
    bingo_recursive(board, 1);
    return 0;
  }