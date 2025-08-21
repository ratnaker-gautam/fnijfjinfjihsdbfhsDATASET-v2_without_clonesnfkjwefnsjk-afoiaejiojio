//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define PLAYER1 'X'
#define PLAYER2 'O'
#define EMPTY ' '

// Function to print the game board
void print_board(char board[BOARD_SIZE][BOARD_SIZE]) {
  printf("\n");
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

// Function to check if the game is over
int check_game_over(char board[BOARD_SIZE][BOARD_SIZE]) {
  // Check for rows
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != EMPTY) {
      return 1;
    }
  }

  // Check for columns
  for (int j = 0; j < BOARD_SIZE; j++) {
    if (board[0][j] == board[1][j] && board[1][j] == board[2][j] && board[0][j] != EMPTY) {
      return 1;
    }
  }

  // Check for diagonals
  if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != EMPTY) {
    return 1;
  }
  if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != EMPTY) {
    return 1;
  }

  // Check for a tie
  int num_empty = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == EMPTY) {
        num_empty++;
      }
    }
  }

  if (num_empty == 0) {
    return 2;
  }

  // Game is not over
  return 0;
}

// Function to get the best move for the AI
int get_best_move(char board[BOARD_SIZE][BOARD_SIZE], char player) {
  int best_score = -1000;
  int best_move = -1;

  // Loop through all empty cells
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == EMPTY) {
        // Make the move
        board[i][j] = player;

        // Recursively call get_best_move to get the score for the move
        int score = -get_best_move(board, (player == PLAYER1) ? PLAYER2 : PLAYER1);

        // Undo the move
        board[i][j] = EMPTY;

        // Update the best score and move if the current score is better
        if (score > best_score) {
          best_score = score;
          best_move = i * BOARD_SIZE + j;
        }
      }
    }
  }

  return best_move;
}

// Function to play the game
void play_game() {
  // Create the game board
  char board[BOARD_SIZE][BOARD_SIZE];
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = EMPTY;
    }
  }

  // Let the user choose who goes first
  int player = (rand() % 2 == 0) ? PLAYER1 : PLAYER2;

  // Main game loop
  while (1) {
    // Print the game board
    print_board(board);

    // Get the player's move
    int move;
    if (player == PLAYER1) {
      printf("Enter your move (row, column): ");
      scanf(" %d %d", &move, &move);
      move--;
    } else {
      // Get the AI's move
      move = get_best_move(board, player);
    }

    // Make the move
    board[move / BOARD_SIZE][move % BOARD_SIZE] = player;

    // Check if the game is over
    int result = check_game_over(board);
    if (result == 1) {
      // Print the winner
      if (player == PLAYER1) {
        printf("You win!\n");
      } else {
        printf("The AI wins!\n");
      }
      break;
    } else if (result == 2) {
      // Print a tie
      printf("Tie game!\n");
      break;
    }

    // Switch players
    player = (player == PLAYER1) ? PLAYER2 : PLAYER1;
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play the game
  play_game();

  return 0;
}