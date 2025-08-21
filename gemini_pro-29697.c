//GEMINI-pro DATASET v1.0 Category: Game ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board
#define BOARD_SIZE 9
char board[BOARD_SIZE][BOARD_SIZE];

// Define the player symbols
#define PLAYER1 'X'
#define PLAYER2 'O'

// Define the game state
#define GAME_STATE_IN_PROGRESS 0
#define GAME_STATE_PLAYER1_WIN 1
#define GAME_STATE_PLAYER2_WIN 2
#define GAME_STATE_DRAW 3

// Function to initialize the game board
void init_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = ' ';
    }
  }
}

// Function to print the game board
void print_board() {
  printf("  1 2 3   4 5 6   7 8 9\n");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("|%c", board[i][j]);
    }
    printf("|\n");
  }
}

// Function to get the player's move
int get_move(char player) {
  int move;
  while (1) {
    printf("Player %c, enter your move (1-9): ", player);
    scanf("%d", &move);
    if (move >= 1 && move <= BOARD_SIZE) {
      return move - 1;
    } else {
      printf("Invalid move. Please try again.\n");
    }
  }
}

// Function to make a move on the game board
void make_move(int move, char player) {
  int row = move / BOARD_SIZE;
  int col = move % BOARD_SIZE;
  board[row][col] = player;
}

// Function to check if the game is over
int check_game_over() {
  // Check for a win in rows
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
      return board[i][0] == PLAYER1 ? GAME_STATE_PLAYER1_WIN : GAME_STATE_PLAYER2_WIN;
    }
  }

  // Check for a win in columns
  for (int j = 0; j < BOARD_SIZE; j++) {
    if (board[0][j] != ' ' && board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
      return board[0][j] == PLAYER1 ? GAME_STATE_PLAYER1_WIN : GAME_STATE_PLAYER2_WIN;
    }
  }

  // Check for a win in diagonals
  if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
    return board[0][0] == PLAYER1 ? GAME_STATE_PLAYER1_WIN : GAME_STATE_PLAYER2_WIN;
  }
  if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
    return board[0][2] == PLAYER1 ? GAME_STATE_PLAYER1_WIN : GAME_STATE_PLAYER2_WIN;
  }

  // Check for a draw
  int num_empty_cells = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        num_empty_cells++;
      }
    }
  }
  if (num_empty_cells == 0) {
    return GAME_STATE_DRAW;
  }

  // Game is still in progress
  return GAME_STATE_IN_PROGRESS;
}

// Main game loop
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the game board
  init_board();

  // Print the game board
  print_board();

  // Start the game loop
  int game_state = GAME_STATE_IN_PROGRESS;
  char current_player = PLAYER1;
  while (game_state == GAME_STATE_IN_PROGRESS) {
    // Get the player's move
    int move = get_move(current_player);

    // Make the move on the game board
    make_move(move, current_player);

    // Print the game board
    print_board();

    // Check if the game is over
    game_state = check_game_over();

    // Switch to the other player
    current_player = current_player == PLAYER1 ? PLAYER2 : PLAYER1;
  }

  // Print the game result
  switch (game_state) {
    case GAME_STATE_PLAYER1_WIN:
      printf("Player 1 wins!\n");
      break;
    case GAME_STATE_PLAYER2_WIN:
      printf("Player 2 wins!\n");
      break;
    case GAME_STATE_DRAW:
      printf("Draw!\n");
      break;
  }

  return 0;
}