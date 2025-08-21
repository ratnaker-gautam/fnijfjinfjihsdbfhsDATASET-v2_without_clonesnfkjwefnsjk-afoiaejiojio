//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50

int board[SIZE][SIZE];

void init_board() {
  int i, j;
  srand(time(NULL));
  for (i = 0; i < SIZE; i++) {
    for (j = 0; j < SIZE; j++) {
      board[i][j] = rand() % 2;
    }
  }
}

void print_board() {
  int i, j;
  for (i = 0; i < SIZE; i++) {
    for (j = 0; j < SIZE; j++) {
      if (board[i][j] == 1) {
        printf("#");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

void next_generation() {
  int i, j;
  for (i = 0; i < SIZE; i++) {
    for (j = 0; j < SIZE; j++) {
      int count = 0;
      if (i > 0 && board[i-1][j] == 1) {
        count++;
      }
      if (i < SIZE - 1 && board[i+1][j] == 1) {
        count++;
      }
      if (j > 0 && board[i][j-1] == 1) {
        count++;
      }
      if (j < SIZE - 1 && board[i][j+1] == 1) {
        count++;
      }
      if (board[i][j] == 1 && count < 2) {
        board[i][j] = 0;
      } else if (board[i][j] == 0 && count == 3) {
        board[i][j] = 1;
      }
    }
  }
}

int main() {
  init_board();
  printf("Initial board:\n");
  print_board();
  next_generation();
  printf("Next generation:\n");
  print_board();
  return 0;
}