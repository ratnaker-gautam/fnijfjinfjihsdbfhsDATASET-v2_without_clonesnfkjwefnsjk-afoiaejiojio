//GEMINI-pro DATASET v1.0 Category: Game ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board
#define BOARD_SIZE 8
char board[BOARD_SIZE][BOARD_SIZE];

// Define the player symbols
#define PLAYER1_SYMBOL 'X'
#define PLAYER2_SYMBOL 'O'

// Define the game states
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
  printf("  ");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
  }
  printf("\n");

  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

// Function to get the player's move
int get_move(char player_symbol) {
  int move;

  printf("Player %c, enter your move (1-8): ", player_symbol);
  scanf("%d", &move);

  return move - 1;
}

// Function to check if the move is valid
int is_valid_move(int move) {
  return move >= 0 && move < BOARD_SIZE && board[move / BOARD_SIZE][move % BOARD_SIZE] == ' ';
}

// Function to make the move
void make_move(int move, char player_symbol) {
  board[move / BOARD_SIZE][move % BOARD_SIZE] = player_symbol;
}

// Function to check if the game is over
int is_game_over() {
  // Check for win
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (
      board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2] ||
      board[0][i] != ' ' && board[0][i] == board[1][i] && board[1][i] == board[2][i]
    ) {
      return GAME_STATE_PLAYER1_WIN;
    }
  }

  // Check for draw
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

  // Otherwise, the game is still in progress
  return GAME_STATE_IN_PROGRESS;
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the game board
  init_board();

  // Print the game board
  print_board();

  // Main game loop
  int game_state = GAME_STATE_IN_PROGRESS;
  while (game_state == GAME_STATE_IN_PROGRESS) {
    // Get the player 1's move
    int move1 = get_move(PLAYER1_SYMBOL);

    // Check if the move is valid
    while (!is_valid_move(move1)) {
      printf("Invalid move. Please try again.\n");
      move1 = get_move(PLAYER1_SYMBOL);
    }

    // Make the move
    make_move(move1, PLAYER1_SYMBOL);

    // Print the game board
    print_board();

    // Check if the game is over
    game_state = is_game_over();

    // If the game is not over, get the player 2's move
    if (game_state == GAME_STATE_IN_PROGRESS) {
      int move2 = get_move(PLAYER2_SYMBOL);

      // Check if the move is valid
      while (!is_valid_move(move2)) {
        printf("Invalid move. Please try again.\n");
        move2 = get_move(PLAYER2_SYMBOL);
      }

      // Make the move
      make_move(move2, PLAYER2_SYMBOL);

      // Print the game board
      print_board();

      // Check if the game is over
      game_state = is_game_over();
    }
  }

  // Print the final game state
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