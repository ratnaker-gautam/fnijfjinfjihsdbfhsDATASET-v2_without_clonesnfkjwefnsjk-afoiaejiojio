//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BOARD_SIZE 3

typedef struct Cell {
  char value;
  int is_taken;
} Cell;

Cell board[BOARD_SIZE][BOARD_SIZE];

int generate_move() {
  int move = rand() % (BOARD_SIZE * BOARD_SIZE - 1);
  while (board[move / BOARD_SIZE][move % BOARD_SIZE].is_taken) {
    move = rand() % (BOARD_SIZE * BOARD_SIZE - 1);
  }
  return move;
}

void make_move(int move) {
  board[move / BOARD_SIZE][move % BOARD_SIZE].value = 'O';
  board[move / BOARD_SIZE][move % BOARD_SIZE].is_taken = 1;
}

void print_board() {
  for (int r = 0; r < BOARD_SIZE; r++) {
    for (int c = 0; c < BOARD_SIZE; c++) {
      printf("%c ", board[r][c].value);
    }
    printf("\n");
  }
}

int main() {
  srand(time(NULL));

  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j].value = ' ';
      board[i][j].is_taken = 0;
    }
  }

  make_move(generate_move());

  print_board();

  return 0;
}