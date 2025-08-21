//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: creative
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 3

// The game board is represented as a 2D array of characters.
char board[BOARD_SIZE][BOARD_SIZE];

// The current player is 'X' by default.
char current_player = 'X';

// Function to print the game board.
void print_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

// Function to check if the game is over.
bool is_game_over() {
  // Check if there is a winner.
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != ' ') {
      return true;
    }
    if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != ' ') {
      return true;
    }
  }

  // Check if there is a diagonal winner.
  if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != ' ') {
    return true;
  }
  if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != ' ') {
    return true;
  }

  // Check if there is a tie.
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        return false;
      }
    }
  }

  return true;
}

// Function to get the best move for the AI.
int get_best_move() {
  // Create an array to store the scores for each possible move.
  int scores[BOARD_SIZE * BOARD_SIZE];

  // Evaluate each possible move.
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        // Make the move.
        board[i][j] = current_player;

        // Check if the move is a winning move.
        if (is_game_over()) {
          // The move is a winning move, so return the score.
          scores[i * BOARD_SIZE + j] = 10;
        } else {
          // The move is not a winning move, so get the score for the opponent's best move.
          int opponent_best_move = get_best_move();
          scores[i * BOARD_SIZE + j] = -opponent_best_move;
        }

        // Undo the move.
        board[i][j] = ' ';
      }
    }
  }

  // Find the move with the highest score.
  int best_move = -1;
  int best_score = -1000;
  for (int i = 0; i < BOARD_SIZE * BOARD_SIZE; i++) {
    if (scores[i] > best_score) {
      best_score = scores[i];
      best_move = i;
    }
  }

  return best_move;
}

// Function to make a move.
void make_move(int move) {
  int row = move / BOARD_SIZE;
  int col = move % BOARD_SIZE;

  board[row][col] = current_player;

  // Switch the current player.
  if (current_player == 'X') {
    current_player = 'O';
  } else {
    current_player = 'X';
  }
}

// Main function.
int main() {
  // Initialize the game board.
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = ' ';
    }
  }

  // Print the welcome message.
  printf("Welcome to Tic Tac Toe!\n");

  // Play the game.
  while (!is_game_over()) {
    // Print the game board.
    print_board();

    // Get the player's move.
    int move;
    if (current_player == 'X') {
      printf("Enter your move (1-9): ");
      scanf("%d", &move);
    } else {
      // Get the AI's move.
      move = get_best_move();
    }

    // Make the move.
    make_move(move);
  }

  // Print the game board.
  print_board();

  // Check if there is a winner.
  if (is_game_over()) {
    if (current_player == 'X') {
      printf("O wins!\n");
    } else {
      printf("X wins!\n");
    }
  } else {
    printf("Tie!\n");
  }

  return 0;
}