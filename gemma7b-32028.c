//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: peaceful
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3

char board[BOARD_SIZE][BOARD_SIZE] = {{' ', ' ', ' '},
{' ', ' ', ' '},
{' ', ' ', ' '}};

char player_symbol = 'X';

void initialize_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = ' ';
    }
  }
}

void place_symbol(int x, int y) {
  if (board[x][y] == ' ') {
    board[x][y] = player_symbol;
  }
}

int check_win() {
  // Check rows
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[0][i] == board[1][i] && board[0][i] == board[2][i] && board[0][i] != ' ') {
      return 1;
    }
  }

  // Check columns
  for (int j = 0; j < BOARD_SIZE; j++) {
    if (board[j][0] == board[j][1] && board[j][0] == board[j][2] && board[j][0] != ' ') {
      return 1;
    }
  }

  // Check diagonals
  if (board[0][0] == board[1][1] && board[0][0] == board[2][2] && board[0][0] != ' ') {
    return 1;
  }

  // If all cells are filled and there is no winner, it's a draw
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        return 0;
      }
    }
  }

  // No winner or draw, so it's a new game
  return -1;
}

int main() {
  initialize_board();

  // Play until there is a winner, a draw, or a new game
  while (check_win() == -1) {
    int x, y;
    printf("Enter your move (x, y): ");
    scanf("%d %d", &x, &y);

    place_symbol(x, y);
  }

  // Print the winner or draw
  switch (check_win()) {
    case 1:
      printf("You win!");
      break;
    case 0:
      printf("It's a draw!");
      break;
  }

  return 0;
}