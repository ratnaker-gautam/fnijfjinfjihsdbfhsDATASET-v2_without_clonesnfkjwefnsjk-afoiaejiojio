//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Board dimensions
#define ROWS 6
#define COLS 7

// Player types
#define PLAYER1 'X'
#define PLAYER2 'O'
#define EMPTY ' '

// Game state
#define PLAYING 0
#define DRAW 1
#define PLAYER1_WINS 2
#define PLAYER2_WINS 3

// Function prototypes
void print_board(char board[ROWS][COLS]);
int check_win(char board[ROWS][COLS]);
void player_move(char board[ROWS][COLS], char player);
void computer_move(char board[ROWS][COLS]);
int is_valid_move(char board[ROWS][COLS], int col);

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create the game board
  char board[ROWS][COLS];
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      board[i][j] = EMPTY;
    }
  }

  // Print the initial board
  print_board(board);

  // Game loop
  int game_state = PLAYING;
  while (game_state == PLAYING) {
    // Player 1's turn
    player_move(board, PLAYER1);

    // Check if Player 1 has won
    game_state = check_win(board);
    if (game_state != PLAYING) {
      break;
    }

    // Computer's turn
    computer_move(board);

    // Check if the computer has won
    game_state = check_win(board);
    if (game_state != PLAYING) {
      break;
    }
  }

  // Print the final board
  print_board(board);

  // Print the game result
  switch (game_state) {
    case DRAW:
      printf("Draw!\n");
      break;
    case PLAYER1_WINS:
      printf("Player 1 wins!\n");
      break;
    case PLAYER2_WINS:
      printf("Computer wins!\n");
      break;
  }

  return 0;
}

// Print the game board
void print_board(char board[ROWS][COLS]) {
  printf("\n");
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("| %c ", board[i][j]);
    }
    printf("|\n");
  }
  printf("\n");
}

// Check if there is a winner
int check_win(char board[ROWS][COLS]) {
  // Check for horizontal wins
  for (int i = 0; i < ROWS; i++) {
    if (board[i][0] != EMPTY && board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][2] == board[i][3]) {
      return board[i][0] == PLAYER1 ? PLAYER1_WINS : PLAYER2_WINS;
    }
  }

  // Check for vertical wins
  for (int j = 0; j < COLS; j++) {
    if (board[0][j] != EMPTY && board[0][j] == board[1][j] && board[1][j] == board[2][j] && board[2][j] == board[3][j]) {
      return board[0][j] == PLAYER1 ? PLAYER1_WINS : PLAYER2_WINS;
    }
  }

  // Check for diagonal wins
  if (board[0][0] != EMPTY && board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[2][2] == board[3][3]) {
    return board[0][0] == PLAYER1 ? PLAYER1_WINS : PLAYER2_WINS;
  }
  if (board[0][3] != EMPTY && board[0][3] == board[1][2] && board[1][2] == board[2][1] && board[2][1] == board[3][0]) {
    return board[0][3] == PLAYER1 ? PLAYER1_WINS : PLAYER2_WINS;
  }

  // Check for a draw
  int num_empty_cells = 0;
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      if (board[i][j] == EMPTY) {
        num_empty_cells++;
      }
    }
  }
  if (num_empty_cells == 0) {
    return DRAW;
  }

  // No winner yet
  return PLAYING;
}

// Get a valid move from the player
void player_move(char board[ROWS][COLS], char player) {
  int col;
  do {
    printf("Player %c's turn. Enter a column (1-7): ", player);
    scanf("%d", &col);
  } while (!is_valid_move(board, col - 1));

  // Drop the player's piece into the chosen column
  int row = ROWS - 1;
  while (row >= 0 && board[row][col - 1] != EMPTY) {
    row--;
  }
  board[row][col - 1] = player;
}

// Get a valid move from the computer
void computer_move(char board[ROWS][COLS]) {
  int col;
  do {
    col = rand() % COLS;
  } while (!is_valid_move(board, col));

  // Drop the computer's piece into the chosen column
  int row = ROWS - 1;
  while (row >= 0 && board[row][col] != EMPTY) {
    row--;
  }
  board[row][col] = PLAYER2;
}

// Check if a move is valid
int is_valid_move(char board[ROWS][COLS], int col) {
  return col >= 0 && col < COLS && board[0][col] == EMPTY;
}