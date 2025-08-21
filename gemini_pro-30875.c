//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 3

// The board is represented as a 2D array of characters.
char board[BOARD_SIZE][BOARD_SIZE];

// The player's symbol is 'X'.
char player_symbol = 'X';

// The AI's symbol is 'O'.
char ai_symbol = 'O';

// The game is won when three of the same symbols are in a row, column, or diagonal.
int check_win() {
  // Check for a win in each row.
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != ' ') {
      return 1;
    }
  }

  // Check for a win in each column.
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != ' ') {
      return 1;
    }
  }

  // Check for a win in each diagonal.
  if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != ' ') {
    return 1;
  }
  if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != ' ') {
    return 1;
  }

  // If there is no win, return 0.
  return 0;
}

// The AI chooses a move by finding the best possible move.
int ai_move() {
  // The best possible move is the move that results in a win for the AI.
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        board[i][j] = ai_symbol;
        if (check_win()) {
          return 1;
        }
        board[i][j] = ' ';
      }
    }
  }

  // If the AI cannot win, the best possible move is the move that prevents the player from winning.
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        board[i][j] = player_symbol;
        if (check_win()) {
          board[i][j] = ai_symbol;
          return 1;
        }
        board[i][j] = ' ';
      }
    }
  }

  // If the AI cannot win or prevent the player from winning, the best possible move is the move that results in a tie.
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        board[i][j] = ai_symbol;
        return 1;
      }
    }
  }

  // If there are no possible moves, return 0.
  return 0;
}

// The game is played until there is a win or a tie.
int play_game() {
  // The player starts the game.
  while (1) {
    // The player chooses a move.
    int player_move;
    printf("Enter your move (1-9): ");
    scanf("%d", &player_move);

    // The player's move is converted to a row and column index.
    int row = (player_move - 1) / BOARD_SIZE;
    int col = (player_move - 1) % BOARD_SIZE;

    // The player's move is placed on the board.
    board[row][col] = player_symbol;

    // The AI checks for a win.
    if (check_win()) {
      printf("You win!\n");
      return 1;
    }

    // The AI chooses a move.
    if (ai_move()) {
      // The AI's move is placed on the board.
      board[row][col] = ai_symbol;

      // The AI checks for a win.
      if (check_win()) {
        printf("The AI wins!\n");
        return 1;
      }
    } else {
      // If there are no possible moves, the game is a tie.
      printf("Tie!\n");
      return 0;
    }
  }
}

// The main function.
int main() {
  // The board is initialized to be empty.
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = ' ';
    }
  }

  // The game is played.
  play_game();

  return 0;
}