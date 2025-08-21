//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 3
#define PLAYER_X 'X'
#define PLAYER_O 'O'
#define EMPTY ' '

char board[BOARD_SIZE][BOARD_SIZE];

int check_winner(char player) {
  int i, j;
  // Check rows
  for (i = 0; i < BOARD_SIZE; i++) {
    if (board[i][0] == player && board[i][1] == player && board[i][2] == player) {
      return 1;
    }
  }
  // Check columns
  for (j = 0; j < BOARD_SIZE; j++) {
    if (board[0][j] == player && board[1][j] == player && board[2][j] == player) {
      return 1;
    }
  }
  // Check diagonals
  if (board[0][0] == player && board[1][1] == player && board[2][2] == player) {
    return 1;
  }
  if (board[0][2] == player && board[1][1] == player && board[2][0] == player) {
    return 1;
  }
  return 0;
}

int minimax(char player, int depth) {
  int best_score = -1000;
  int i, j;
  // Base case: game is over
  if (check_winner(PLAYER_X)) {
    return -10;
  } else if (check_winner(PLAYER_O)) {
    return 10;
  } else if (depth == 0) {
    return 0;
  }
  // Recursively check all possible moves
  for (i = 0; i < BOARD_SIZE; i++) {
    for (j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == EMPTY) {
        board[i][j] = player;
        int score = -minimax(player == PLAYER_X ? PLAYER_O : PLAYER_X, depth - 1);
        board[i][j] = EMPTY;
        if (score > best_score) {
          best_score = score;
        }
      }
    }
  }
  return best_score;
}

int get_best_move(char player) {
  int best_score = -1000;
  int i, j, best_move_i = -1, best_move_j = -1;
  // Iterate over all possible moves and find the one with the highest score
  for (i = 0; i < BOARD_SIZE; i++) {
    for (j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == EMPTY) {
        board[i][j] = player;
        int score = -minimax(player == PLAYER_X ? PLAYER_O : PLAYER_X, 5);
        board[i][j] = EMPTY;
        if (score > best_score) {
          best_score = score;
          best_move_i = i;
          best_move_j = j;
        }
      }
    }
  }
  return best_move_i * BOARD_SIZE + best_move_j;
}

void print_board() {
  int i, j;
  for (i = 0; i < BOARD_SIZE; i++) {
    for (j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

int main() {
  int i, j;
  // Initialize the board
  for (i = 0; i < BOARD_SIZE; i++) {
    for (j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = EMPTY;
    }
  }
  // Game loop
  while (1) {
    // Print the board
    print_board();
    // Get the player's move
    printf("Enter your move (row, column): ");
    int row, column;
    scanf("%d %d", &row, &column);
    // Check if the move is valid
    if (row < 0 || row >= BOARD_SIZE || column < 0 || column >= BOARD_SIZE || board[row][column] != EMPTY) {
      printf("Invalid move!\n");
      continue;
    }
    // Place the player's move on the board
    board[row][column] = PLAYER_X;
    // Check if the player has won
    if (check_winner(PLAYER_X)) {
      printf("You win!\n");
      break;
    }
    // Get the AI's move
    int best_move = get_best_move(PLAYER_O);
    int best_move_row = best_move / BOARD_SIZE;
    int best_move_column = best_move % BOARD_SIZE;
    // Place the AI's move on the board
    board[best_move_row][best_move_column] = PLAYER_O;
    // Check if the AI has won
    if (check_winner(PLAYER_O)) {
      printf("AI wins!\n");
      break;
    }
  }
  return 0;
}