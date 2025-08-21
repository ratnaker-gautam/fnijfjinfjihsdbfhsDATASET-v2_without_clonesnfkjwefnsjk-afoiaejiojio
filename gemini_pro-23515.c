//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 3
#define PLAYER_X 'X'
#define PLAYER_O 'O'
#define EMPTY ' '

// The game board
char board[BOARD_SIZE][BOARD_SIZE];

// The current player
char current_player;

// The winner of the game
char winner;

// Initialize the game board
void init_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = EMPTY;
    }
  }
}

// Print the game board
void print_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

// Check if the game is over
int is_game_over() {
  // Check for a win
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][0] != EMPTY && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
      winner = board[i][0];
      return 1;
    }
    if (board[0][i] != EMPTY && board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
      winner = board[0][i];
      return 1;
    }
  }

  // Check for a diagonal win
  if (board[0][0] != EMPTY && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
    winner = board[0][0];
    return 1;
  }
  if (board[0][2] != EMPTY && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
    winner = board[0][2];
    return 1;
  }

  // Check for a tie
  int num_empty_cells = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == EMPTY) {
        num_empty_cells++;
      }
    }
  }

  if (num_empty_cells == 0) {
    winner = 'T';
    return 1;
  }

  // The game is not over
  return 0;
}

// Get the next move from the player
void get_player_move() {
  int row, col;

  printf("Enter your move (row, col): ");
  scanf("%d %d", &row, &col);

  // Validate the move
  while (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE || board[row][col] != EMPTY) {
    printf("Invalid move. Try again: ");
    scanf("%d %d", &row, &col);
  }

  // Make the move
  board[row][col] = current_player;
}

// Get the next move from the AI
void get_ai_move() {
  // Define the AI's strategy
  int best_score = -1000;
  int best_row = -1;
  int best_col = -1;

  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      // If the cell is empty, try placing the AI's piece there
      if (board[i][j] == EMPTY) {
        board[i][j] = current_player;

        // Get the score for this move
        int score = minimax(0, -1000, 1000);

        // If this move is better than the best move so far, update the best move
        if (score > best_score) {
          best_score = score;
          best_row = i;
          best_col = j;
        }

        // Undo the move
        board[i][j] = EMPTY;
      }
    }
  }

  // Make the best move
  board[best_row][best_col] = current_player;
}

// Evaluate the board using the minimax algorithm
int minimax(int depth, int alpha, int beta) {
  // Check if the game is over
  int game_over = is_game_over();

  // If the game is over, return the score
  if (game_over) {
    if (winner == current_player) {
      return 10 - depth;
    } else if (winner == 'T') {
      return 0;
    } else {
      return -10 + depth;
    }
  }

  // Get the best score for the current player
  int best_score;
  if (current_player == PLAYER_X) {
    best_score = -1000;
  } else {
    best_score = 1000;
  }

  // Iterate over all the empty cells
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      // If the cell is empty, try placing the current player's piece there
      if (board[i][j] == EMPTY) {
        board[i][j] = current_player;

        // Get the score for this move
        int score = minimax(depth + 1, alpha, beta);

        // Undo the move
        board[i][j] = EMPTY;

        // Update the best score
        if (current_player == PLAYER_X) {
          best_score = fmax(best_score, score);
          alpha = fmax(alpha, score);
        } else {
          best_score = fmin(best_score, score);
          beta = fmin(beta, score);
        }

        // Alpha-beta pruning
        if (alpha >= beta) {
          break;
        }
      }
    }
  }

  // Return the best score
  return best_score;
}

// Play the game
void play_game() {
  // Initialize the game
  init_board();

  // Set the current player
  current_player = PLAYER_X;

  // Play the game until it is over
  while (!is_game_over()) {
    // Get the next move from the current player
    if (current_player == PLAYER_X) {
      get_player_move();
    } else {
      get_ai_move();
    }

    // Print the game board
    print_board();

    // Switch to the other player
    current_player = (current_player == PLAYER_X) ? PLAYER_O : PLAYER_X;
  }

  // Print the winner
  if (winner == PLAYER_X) {
    printf("Player X wins!\n");
  } else if (winner == PLAYER_O) {
    printf("Player O wins!\n");
  } else {
    printf("Tie!\n");
  }
}

int main() {
  // Play the game
  play_game();

  return 0;
}