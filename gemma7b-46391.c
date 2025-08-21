//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: mind-bending
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define BOARD_SIZE 3

typedef struct Cell {
  int row;
  int col;
  char state;
} Cell;

Cell cells[BOARD_SIZE][BOARD_SIZE] = {{
  {0, 0, ' '},
  {0, 1, ' '},
  {0, 2, ' '},
  {1, 0, ' '},
  {1, 1, ' '},
  {1, 2, ' '},
  {2, 0, ' '},
  {2, 1, ' '},
  {2, 2, ' '}
}};

char get_available_cell(void) {
  for (int r = 0; r < BOARD_SIZE; r++) {
    for (int c = 0; c < BOARD_SIZE; c++) {
      if (cells[r][c].state == ' ') {
        return 'O';
      }
    }
  }
  return 'N';
}

void place_mark(char mark, int row, int col) {
  cells[row][col].state = mark;
}

int check_win(char mark) {
  // Check rows
  for (int r = 0; r < BOARD_SIZE; r++) {
    if (cells[r][0].state == mark && cells[r][1].state == mark && cells[r][2].state == mark) {
      return 1;
    }
  }

  // Check columns
  for (int c = 0; c < BOARD_SIZE; c++) {
    if (cells[0][c].state == mark && cells[1][c].state == mark && cells[2][c].state == mark) {
      return 1;
    }
  }

  // Check diagonals
  if (cells[0][0].state == mark && cells[1][1].state == mark && cells[2][2].state == mark) {
    return 1;
  }

  if (cells[0][2].state == mark && cells[1][1].state == mark && cells[2][0].state == mark) {
    return 1;
  }

  return 0;
}

int main() {
  srand(time(NULL));

  char player_mark = 'X';
  char computer_mark = 'O';

  int game_board_size = BOARD_SIZE;

  // Game loop
  while (!check_win(player_mark) && !check_win(computer_mark) && get_available_cell() != 'N') {
    int row = rand() % game_board_size;
    int col = rand() % game_board_size;

    place_mark(player_mark, row, col);

    if (!check_win(player_mark) && get_available_cell() != 'N') {
      place_mark(computer_mark, row, col);
    }
  }

  // Game over
  if (check_win(player_mark)) {
    printf("You won!");
  } else if (check_win(computer_mark)) {
    printf("Computer won!");
  } else {
    printf("It's a draw!");
  }

  return 0;
}