//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Global constants
#define NUM_ROWS 6
#define NUM_COLS 7
#define NUM_TO_WIN 4

// Function prototypes
void initialise_board(char board[NUM_ROWS][NUM_COLS]);
void print_board(char board[NUM_ROWS][NUM_COLS]);
int check_win(char board[NUM_ROWS][NUM_COLS], char player);
int make_move(char board[NUM_ROWS][NUM_COLS], char player);
int ai_move(char board[NUM_ROWS][NUM_COLS], char player);

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialise the board
  char board[NUM_ROWS][NUM_COLS];
  initialise_board(board);

  // Print the board
  print_board(board);

  // Get the first move from the player
  int player = 'X';
  int move = make_move(board, player);

  // Loop until someone wins or there is a draw
  while (check_win(board, player) == 0 && move != -1) {
    // Print the board
    print_board(board);

    // Get the next move from the player
    player = player == 'X' ? 'O' : 'X';
    move = make_move(board, player);

    // Check if the player has won
    if (check_win(board, player)) {
      printf("Player %c has won!\n", player);
      break;
    }

    // Get the AI's move
    move = ai_move(board, player);

    // Check if the AI has won
    if (check_win(board, player)) {
      printf("The AI has won!\n");
      break;
    }
  }

  // If there is a draw
  if (move == -1) {
    printf("It's a draw!\n");
  }

  return 0;
}

// Initialise the board
void initialise_board(char board[NUM_ROWS][NUM_COLS]) {
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      board[i][j] = ' ';
    }
  }
}

// Print the board
void print_board(char board[NUM_ROWS][NUM_COLS]) {
  printf("\n");
  for (int i = NUM_ROWS - 1; i >= 0; i--) {
    for (int j = 0; j < NUM_COLS; j++) {
      printf("| %c ", board[i][j]);
    }
    printf("|\n");
  }
  printf("\n");
}

// Check if there is a win
int check_win(char board[NUM_ROWS][NUM_COLS], char player) {
  // Check for a horizontal win
  for (int i = 0; i < NUM_ROWS; i++) {
    int count = 0;
    for (int j = 0; j < NUM_COLS; j++) {
      if (board[i][j] == player) {
        count++;
      } else {
        count = 0;
      }
      if (count >= NUM_TO_WIN) {
        return 1;
      }
    }
  }

  // Check for a vertical win
  for (int j = 0; j < NUM_COLS; j++) {
    int count = 0;
    for (int i = 0; i < NUM_ROWS; i++) {
      if (board[i][j] == player) {
        count++;
      } else {
        count = 0;
      }
      if (count >= NUM_TO_WIN) {
        return 1;
      }
    }
  }

  // Check for a diagonal win
  for (int i = 0; i < NUM_ROWS - NUM_TO_WIN + 1; i++) {
    for (int j = 0; j < NUM_COLS - NUM_TO_WIN + 1; j++) {
      int count = 0;
      for (int k = 0; k < NUM_TO_WIN; k++) {
        if (board[i + k][j + k] == player) {
          count++;
        }
      }
      if (count >= NUM_TO_WIN) {
        return 1;
      }
    }
  }

  // Check for a reverse diagonal win
  for (int i = NUM_ROWS - 1; i >= NUM_TO_WIN - 1; i--) {
    for (int j = 0; j < NUM_COLS - NUM_TO_WIN + 1; j++) {
      int count = 0;
      for (int k = 0; k < NUM_TO_WIN; k++) {
        if (board[i - k][j + k] == player) {
          count++;
        }
      }
      if (count >= NUM_TO_WIN) {
        return 1;
      }
    }
  }

  // No win
  return 0;
}

// Get the player's move
int make_move(char board[NUM_ROWS][NUM_COLS], char player) {
  int move;
  printf("Player %c, enter your move (1-%d): ", player, NUM_COLS);
  scanf("%d", &move);
  move--;
  if (move < 0 || move >= NUM_COLS || board[NUM_ROWS - 1][move] != ' ') {
    printf("Invalid move. Please try again.\n");
    return -1;
  }

  // Drop the piece into the board
  for (int i = NUM_ROWS - 1; i >= 0; i--) {
    if (board[i][move] == ' ') {
      board[i][move] = player;
      break;
    }
  }

  return move;
}

// Get the AI's move
int ai_move(char board[NUM_ROWS][NUM_COLS], char player) {
  // Get the opponent's player
  char opponent = player == 'X' ? 'O' : 'X';

  // Check for a winning move
  for (int i = 0; i < NUM_COLS; i++) {
    // If the AI can win in this column, make that move
    if (board[0][i] == ' ' && check_win(board, player)) {
      board[0][i] = player;
      return i;
    }
  }

  // Check for a blocking move
  for (int i = 0; i < NUM_COLS; i++) {
    // If the opponent can win in this column, block that move
    if (board[0][i] == ' ' && check_win(board, opponent)) {
      board[0][i] = player;
      return i;
    }
  }

  // Check for a fork
  for (int i = 0; i < NUM_COLS; i++) {
    // If the AI can create a fork, make that move
    if (board[0][i] == ' ') {
      board[0][i] = player;
      if (check_win(board, player) || check_win(board, opponent)) {
        return i;
      }
      board[0][i] = ' ';
    }
  }

  // Check for a blocking fork
  for (int i = 0; i < NUM_COLS; i++) {
    // If the opponent can create a fork, block that move
    if (board[0][i] == ' ') {
      board[0][i] = opponent;
      if (check_win(board, player) || check_win(board, opponent)) {
        board[0][i] = player;
        return i;
      }
      board[0][i] = ' ';
    }
  }

  // Make a random move
  int move;
  do {
    move = rand() % NUM_COLS;
  } while (board[0][move] != ' ');
  board[0][move] = player;

  return move;
}