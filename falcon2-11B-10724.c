//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 9

typedef struct {
  int board[MAX_SIZE][MAX_SIZE];
  int size;
} Sudoku;

void print_board(Sudoku* board) {
  for(int i=0; i<board->size; i++) {
    for(int j=0; j<board->size; j++) {
      printf("%d ", board->board[i][j]);
    }
    printf("\n");
  }
}

int is_valid_cell(Sudoku* board, int row, int col, int num) {
  // Check row
  for(int i=0; i<board->size; i++) {
    if(board->board[row][i] == num)
      return 0;
  }
  
  // Check column
  for(int i=0; i<board->size; i++) {
    if(board->board[i][col] == num)
      return 0;
  }
  
  // Check box
  int row_start = row - (row % 3);
  int col_start = col - (col % 3);
  
  for(int i=row_start; i<row_start+3; i++) {
    for(int j=col_start; j<col_start+3; j++) {
      if(board->board[i][j] == num)
        return 0;
    }
  }
  
  return 1;
}

int solve_sudoku(Sudoku* board) {
  if(board->size == MAX_SIZE) {
    printf("Sudoku solved!\n");
    return 1;
  }
  
  int row, col;
  for(row=0; row<board->size; row++) {
    for(col=0; col<board->size; col++) {
      if(board->board[row][col] == 0) {
        for(int num=1; num<10; num++) {
          if(is_valid_cell(board, row, col, num)) {
            board->board[row][col] = num;
            if(solve_sudoku(board)) {
              return 1;
            }
            board->board[row][col] = 0;
          }
        }
        return 0;
      }
    }
  }
  
  return 1;
}

int main() {
  Sudoku board;
  board.size = MAX_SIZE;
  
  for(int i=0; i<board.size; i++) {
    for(int j=0; j<board.size; j++) {
      board.board[i][j] = 0;
    }
  }
  
  print_board(&board);
  solve_sudoku(&board);
  print_board(&board);
  
  return 0;
}