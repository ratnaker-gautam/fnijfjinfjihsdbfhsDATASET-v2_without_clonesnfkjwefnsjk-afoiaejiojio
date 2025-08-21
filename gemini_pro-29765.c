//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3

// Define the possible states of a cell
#define EMPTY 0
#define PLAYER_1 1
#define PLAYER_2 2

// Define the possible outcomes of the game
#define DRAW 0
#define PLAYER_1_WIN 1
#define PLAYER_2_WIN 2

// Create a function to print the game board
void print_board(int board[BOARD_SIZE][BOARD_SIZE]) {
  printf("\n");
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      switch (board[i][j]) {
        case EMPTY:
          printf(" ");
          break;
        case PLAYER_1:
          printf("X");
          break;
        case PLAYER_2:
          printf("O");
          break;
      }
      if (j < BOARD_SIZE - 1) {
        printf("|");
      }
    }
    printf("\n");
    if (i < BOARD_SIZE - 1) {
      printf("---+---+---\n");
    }
  }
  printf("\n");
}

// Create a function to check if the game is over
int check_winner(int board[BOARD_SIZE][BOARD_SIZE]) {
  // Check for rows
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != EMPTY) {
      return board[i][0];
    }
  }

  // Check for columns
  for (int j = 0; j < BOARD_SIZE; j++) {
    if (board[0][j] == board[1][j] && board[1][j] == board[2][j] && board[0][j] != EMPTY) {
      return board[0][j];
    }
  }

  // Check for diagonals
  if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != EMPTY) {
    return board[0][0];
  }
  if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != EMPTY) {
    return board[0][2];
  }

  // Check for draw
  int empty_count = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == EMPTY) {
        empty_count++;
      }
    }
  }
  if (empty_count == 0) {
    return DRAW;
  }

  // Game is not over
  return -1;
}

// Create a function to get the best move for the AI player
int get_best_move(int board[BOARD_SIZE][BOARD_SIZE]) {
  // Initialize the best move to -1 (invalid move)
  int best_move = -1;

  // Initialize the best score to -infinity
  int best_score = -1000000;

  // Iterate over all possible moves
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      // Check if the cell is empty
      if (board[i][j] == EMPTY) {
        // Make the move
        board[i][j] = PLAYER_2;

        // Get the score for the move
        int score = minimax(board, PLAYER_1, 0);

        // Undo the move
        board[i][j] = EMPTY;

        // Update the best move and score if necessary
        if (score > best_score) {
          best_move = i * BOARD_SIZE + j;
          best_score = score;
        }
      }
    }
  }

  // Return the best move
  return best_move;
}

// Create a function to evaluate the board using the minimax algorithm
int minimax(int board[BOARD_SIZE][BOARD_SIZE], int player, int depth) {
  // Check if the game is over
  int winner = check_winner(board);
  if (winner != -1) {
    if (winner == PLAYER_1) {
      return -10 + depth;
    } else if (winner == PLAYER_2) {
      return 10 - depth;
    } else {
      return 0;
    }
  }

  // Initialize the best score
  int best_score;
  if (player == PLAYER_1) {
    best_score = -1000000;
  } else {
    best_score = 1000000;
  }

  // Iterate over all possible moves
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      // Check if the cell is empty
      if (board[i][j] == EMPTY) {
        // Make the move
        board[i][j] = player;

        // Get the score for the move
        int score = minimax(board, 3 - player, depth + 1);

        // Undo the move
        board[i][j] = EMPTY;

        // Update the best score if necessary
        if (player == PLAYER_1) {
          best_score = fmax(best_score, score);
        } else {
          best_score = fmin(best_score, score);
        }
      }
    }
  }

  // Return the best score
  return best_score;
}

// Create a function to play the game
void play_game() {
  // Create the game board
  int board[BOARD_SIZE][BOARD_SIZE];
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = EMPTY;
    }
  }

  // Initialize the current player
  int current_player = PLAYER_1;

  // Play the game until it is over
  while (check_winner(board) == -1) {
    // Get the move for the current player
    int move;
    if (current_player == PLAYER_1) {
      printf("Enter your move (row, column): ");
      scanf("%d %d", &move, &move);
      move--; // Convert to zero-based indexing
    } else {
      move = get_best_move(board);
    }

    // Make the move
    board[move / BOARD_SIZE][move % BOARD_SIZE] = current_player;

    // Switch to the other player
    current_player = 3 - current_player;

    // Print the game board
    print_board(board);
  }

  // Get the winner of the game
  int winner = check_winner(board);

  // Print the winner
  if (winner == DRAW) {
    printf("Draw!\n");
  } else {
    printf("Player %d wins!\n", winner);
  }
}

int main() {
  srand(time(NULL));

  // Play the game
  play_game();

  return 0;
}