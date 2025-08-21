//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the board and the players
char board[3][3];
char player1 = 'X';
char player2 = 'O';

// Declare the AI functions
int ai_move(char board[3][3]);
int evaluate_board(char board[3][3]);
int minimax(char board[3][3], int depth, int is_maximizing);

// Main function
int main() {
  // Initialize the board
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      board[i][j] = ' ';
    }
  }

  // Print the welcome message
  printf("Welcome to the Tic Tac Toe AI game!\n");
  printf("You will be playing against the mighty AI.\n");
  printf("Get ready to lose!\n\n");

  // Get the first move from the player
  int player1_move;
  printf("Enter your move (1-9): ");
  scanf("%d", &player1_move);

  // Convert the move to a row and column index
  int player1_row = (player1_move - 1) / 3;
  int player1_col = (player1_move - 1) % 3;

  // Place the player's move on the board
  board[player1_row][player1_col] = player1;

  // Print the board
  printf("\n");
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
  printf("\n");

  // Get the AI's move
  int ai_move_number = ai_move(board);

  // Convert the move to a row and column index
  int ai_move_row = (ai_move_number - 1) / 3;
  int ai_move_col = (ai_move_number - 1) % 3;

  // Place the AI's move on the board
  board[ai_move_row][ai_move_col] = player2;

  // Print the board
  printf("\n");
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
  printf("\n");

  // Check if the game is over
  int game_over = evaluate_board(board);

  // Print the game over message
  if (game_over == 1) {
    printf("You win!\n");
  } else if (game_over == -1) {
    printf("The AI wins!\n");
  } else {
    printf("It's a draw!\n");
  }

  return 0;
}

// AI function to make a move
int ai_move(char board[3][3]) {
  // Get the best move using the minimax algorithm
  int best_move = minimax(board, 0, 0);

  // Return the best move
  return best_move;
}

// Minimax algorithm to evaluate the board
int minimax(char board[3][3], int depth, int is_maximizing) {
  // Check if the game is over
  int game_over = evaluate_board(board);

  // If the game is over, return the score
  if (game_over != 0) {
    return game_over;
  }

  // If this is the maximizing player's turn, find the best move
  if (is_maximizing) {
    // Initialize the best move to the worst possible score
    int best_score = -1000;

    // Loop through all possible moves
    for (int i = 0; i < 3; i++) {
      for (int j = 0; j < 3; j++) {
        // If the cell is empty, try placing the move there
        if (board[i][j] == ' ') {
          // Place the move on the board
          board[i][j] = player2;

          // Recursively call minimax to evaluate the new board
          int score = minimax(board, depth + 1, 0);

          // Undo the move
          board[i][j] = ' ';

          // Update the best move if the new score is better
          if (score > best_score) {
            best_score = score;
          }
        }
      }
    }

    // Return the best score
    return best_score;
  } else {
    // If this is the minimizing player's turn, find the worst move
    // Initialize the best move to the best possible score
    int best_score = 1000;

    // Loop through all possible moves
    for (int i = 0; i < 3; i++) {
      for (int j = 0; j < 3; j++) {
        // If the cell is empty, try placing the move there
        if (board[i][j] == ' ') {
          // Place the move on the board
          board[i][j] = player1;

          // Recursively call minimax to evaluate the new board
          int score = minimax(board, depth + 1, 1);

          // Undo the move
          board[i][j] = ' ';

          // Update the best move if the new score is worse
          if (score < best_score) {
            best_score = score;
          }
        }
      }
    }

    // Return the best score
    return best_score;
  }
}

// Function to evaluate the board
int evaluate_board(char board[3][3]) {
  // Check if there is a winner
  for (int i = 0; i < 3; i++) {
    // Check the rows
    if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
      if (board[i][0] == player1) {
        return 1;
      } else if (board[i][0] == player2) {
        return -1;
      }
    }

    // Check the columns
    if (board[0][i] != ' ' && board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
      if (board[0][i] == player1) {
        return 1;
      } else if (board[0][i] == player2) {
        return -1;
      }
    }
  }

  // Check the diagonals
  if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
    if (board[0][0] == player1) {
      return 1;
    } else if (board[0][0] == player2) {
      return -1;
    }
  }
  if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
    if (board[0][2] == player1) {
      return 1;
    } else if (board[0][2] == player2) {
      return -1;
    }
  }

  // Check if the game is a draw
  int num_empty_cells = 0;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (board[i][j] == ' ') {
        num_empty_cells++;
      }
    }
  }
  if (num_empty_cells == 0) {
    return 0;
  }

  // The game is not over yet
  return 0;
}