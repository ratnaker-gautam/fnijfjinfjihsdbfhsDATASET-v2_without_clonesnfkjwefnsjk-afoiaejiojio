//Code Llama-13B DATASET v1.0 Category: Tic Tac Toe AI ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include <math.h>
#include <ctype.h>

#define NUM_SQUARES 9
#define PLAYER1 'X'
#define PLAYER2 'O'
#define EMPTY ' '

// Function declarations
void print_board(char board[NUM_SQUARES][NUM_SQUARES]);
void print_result(bool won);
int get_player_move(char board[NUM_SQUARES][NUM_SQUARES], char player);
void place_move(char board[NUM_SQUARES][NUM_SQUARES], int row, int col, char player);
bool check_win(char board[NUM_SQUARES][NUM_SQUARES]);
bool check_tie(char board[NUM_SQUARES][NUM_SQUARES]);

int main() {
  // Initialize the board
  char board[NUM_SQUARES][NUM_SQUARES] = {{EMPTY, EMPTY, EMPTY},
                                         {EMPTY, EMPTY, EMPTY},
                                         {EMPTY, EMPTY, EMPTY}};

  // Game loop
  while (true) {
    // Print the board
    print_board(board);

    // Get player 1's move
    int row, col;
    row = get_player_move(board, PLAYER1);
    col = get_player_move(board, PLAYER1);
    place_move(board, row, col, PLAYER1);

    // Check if player 1 has won
    if (check_win(board)) {
      print_result(true);
      return 0;
    }

    // Check if it's a tie
    if (check_tie(board)) {
      print_result(false);
      return 0;
    }

    // Get player 2's move
    row = get_player_move(board, PLAYER2);
    col = get_player_move(board, PLAYER2);
    place_move(board, row, col, PLAYER2);

    // Check if player 2 has won
    if (check_win(board)) {
      print_result(true);
      return 0;
    }
  }

  return 0;
}

void print_board(char board[NUM_SQUARES][NUM_SQUARES]) {
  for (int i = 0; i < NUM_SQUARES; i++) {
    for (int j = 0; j < NUM_SQUARES; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

void print_result(bool won) {
  if (won) {
    printf("Player 1 wins!\n");
  } else {
    printf("It's a tie!\n");
  }
}

int get_player_move(char board[NUM_SQUARES][NUM_SQUARES], char player) {
  int row, col;
  do {
    printf("Player %c, enter a row and column (1-3): ", player);
    scanf("%d %d", &row, &col);
  } while (row < 1 || row > 3 || col < 1 || col > 3);
  return row - 1;
}

void place_move(char board[NUM_SQUARES][NUM_SQUARES], int row, int col, char player) {
  board[row][col] = player;
}

bool check_win(char board[NUM_SQUARES][NUM_SQUARES]) {
  for (int i = 0; i < NUM_SQUARES; i++) {
    if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
      return true;
    }
  }

  for (int i = 0; i < NUM_SQUARES; i++) {
    if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
      return true;
    }
  }

  if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
    return true;
  }

  if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
    return true;
  }

  return false;
}

bool check_tie(char board[NUM_SQUARES][NUM_SQUARES]) {
  for (int i = 0; i < NUM_SQUARES; i++) {
    for (int j = 0; j < NUM_SQUARES; j++) {
      if (board[i][j] == EMPTY) {
        return false;
      }
    }
  }
  return true;
}