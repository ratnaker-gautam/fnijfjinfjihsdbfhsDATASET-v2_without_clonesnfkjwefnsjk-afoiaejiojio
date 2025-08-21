//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <string.h>

#define BOARD_SIZE 3
#define EMPTY_CELL ' '

char board[BOARD_SIZE][BOARD_SIZE];
char player1_symbol, player2_symbol;
int player1_score, player2_score;

void initialize_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = EMPTY_CELL;
    }
  }
}

void print_board() {
  printf("\n");
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("| %c ", board[i][j]);
    }
    printf("|\n");
  }
}

bool is_cell_empty(int row, int col) {
  return board[row][col] == EMPTY_CELL;
}

bool is_board_full() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == EMPTY_CELL) {
        return false;
      }
    }
  }
  return true;
}

bool check_winner(char symbol) {
  // Check rows
  for (int i = 0; i < BOARD_SIZE; i++) {
    bool all_equal = true;
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] != symbol) {
        all_equal = false;
        break;
      }
    }
    if (all_equal) {
      return true;
    }
  }

  // Check columns
  for (int i = 0; i < BOARD_SIZE; i++) {
    bool all_equal = true;
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[j][i] != symbol) {
        all_equal = false;
        break;
      }
    }
    if (all_equal) {
      return true;
    }
  }

  // Check diagonals
  bool all_equal = true;
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][i] != symbol) {
      all_equal = false;
      break;
    }
  }
  if (all_equal) {
    return true;
  }

  all_equal = true;
  for (int i = 0, j = BOARD_SIZE - 1; i < BOARD_SIZE; i++, j--) {
    if (board[i][j] != symbol) {
      all_equal = false;
      break;
    }
  }
  if (all_equal) {
    return true;
  }

  return false;
}

int minimax(char symbol, int depth, bool maximizing_player) {
  // Check if game is over (i.e. there is a winner or the board is full)
  char winner = check_winner(player1_symbol);
  if (winner != EMPTY_CELL) {
    if (winner == player1_symbol) {
      return 10 - depth;
    } else if (winner == player2_symbol) {
      return -10 + depth;
    } else {
      return 0;
    }
  }

  if (is_board_full()) {
    return 0;
  }

  // Get all possible moves for the current player
  int best_score;
  if (maximizing_player) {
    best_score = -1000;
    for (int i = 0; i < BOARD_SIZE; i++) {
      for (int j = 0; j < BOARD_SIZE; j++) {
        if (is_cell_empty(i, j)) {
          board[i][j] = symbol;
          int score = minimax(symbol, depth + 1, !maximizing_player);
          best_score = fmax(best_score, score);
          board[i][j] = EMPTY_CELL;
        }
      }
    }
  } else {
    best_score = 1000;
    for (int i = 0; i < BOARD_SIZE; i++) {
      for (int j = 0; j < BOARD_SIZE; j++) {
        if (is_cell_empty(i, j)) {
          board[i][j] = symbol;
          int score = minimax(symbol, depth + 1, !maximizing_player);
          best_score = fmin(best_score, score);
          board[i][j] = EMPTY_CELL;
        }
      }
    }
  }

  return best_score;
}

int get_ai_move(char symbol) {
  // Initialize the best score and move
  int best_score = -1000;
  int best_move_row = -1;
  int best_move_col = -1;

  // Iterate over all possible moves and choose the one with the best score
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (is_cell_empty(i, j)) {
        board[i][j] = symbol;
        int score = minimax(symbol, 0, false);
        if (score > best_score) {
          best_score = score;
          best_move_row = i;
          best_move_col = j;
        }
        board[i][j] = EMPTY_CELL;
      }
    }
  }

  // Return the best move
  int move = best_move_row * BOARD_SIZE + best_move_col;
  return move;
}

int play_game() {
  // Initialize the game
  initialize_board();
  player1_symbol = 'X';
  player2_symbol = 'O';
  player1_score = 0;
  player2_score = 0;

  // Game loop
  while (true) {
    // Print the board
    print_board();

    // Get the player's move
    int move;
    if (player1_symbol == 'X') {
      printf("Player 1 (X): ");
      scanf("%d", &move);
    } else {
      move = get_ai_move(player2_symbol);
    }

    // Place the player's symbol on the board
    int row = move / BOARD_SIZE;
    int col = move % BOARD_SIZE;

    
    // Check if the move is valid
    if (!is_cell_empty(row, col)) {
      printf("Invalid move. Please try again.\n");
      continue;
    }

    board[row][col] = player1_symbol;

    // Check if the player has won
    if (check_winner(player1_symbol)) {
      printf("Player 1 (X) wins!\n");
      player1_score++;
      break;
    }

    // Check if the board is full
    if (is_board_full()) {
      printf("Draw!\n");
      break;
    }

    // Switch to the other player
    player1_symbol = player2_symbol;
    player2_symbol = 'X';
  }

  // Print the final scores
  printf("Player 1 (X): %d\n", player1_score);
  printf("Player 2 (O): %d\n", player2_score);

  return 0;
}

int main() {
  srand(time(NULL));
  play_game();
  return 0;
}