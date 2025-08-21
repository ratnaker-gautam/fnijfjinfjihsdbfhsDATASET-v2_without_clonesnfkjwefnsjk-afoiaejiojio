//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board size
#define BOARD_SIZE 5

// Define the player symbols
#define PLAYER_ONE 'X'
#define PLAYER_TWO 'O'

// Define the game state
#define GAME_STATE_PLAYING 0
#define GAME_STATE_PLAYER_ONE_WIN 1
#define GAME_STATE_PLAYER_TWO_WIN 2
#define GAME_STATE_DRAW 3

// Define the game board
char board[BOARD_SIZE][BOARD_SIZE];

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
      printf("| %c ", board[i][j]);
    }
    printf("|\n");
  }
}

// Function to get the player's move
int get_player_move(char player_symbol) {
  int move;

  printf("Player %c, enter your move (1-%d): ", player_symbol, BOARD_SIZE * BOARD_SIZE);
  scanf("%d", &move);

  return move;
}

// Function to check if the move is valid
int is_valid_move(int move) {
  int row = (move - 1) / BOARD_SIZE;
  int col = (move - 1) % BOARD_SIZE;

  return board[row][col] == ' ';
}

// Function to make the move
void make_move(int move, char player_symbol) {
  int row = (move - 1) / BOARD_SIZE;
  int col = (move - 1) % BOARD_SIZE;

  board[row][col] = player_symbol;
}

// Function to check if the game is over
int is_game_over() {
  // Check for a win in any row
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
      return board[i][0] == PLAYER_ONE ? GAME_STATE_PLAYER_ONE_WIN : GAME_STATE_PLAYER_TWO_WIN;
    }
  }

  // Check for a win in any column
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[0][i] != ' ' && board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
      return board[0][i] == PLAYER_ONE ? GAME_STATE_PLAYER_ONE_WIN : GAME_STATE_PLAYER_TWO_WIN;
    }
  }

  // Check for a win in any diagonal
  if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
    return board[0][0] == PLAYER_ONE ? GAME_STATE_PLAYER_ONE_WIN : GAME_STATE_PLAYER_TWO_WIN;
  }

  if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
    return board[0][2] == PLAYER_ONE ? GAME_STATE_PLAYER_ONE_WIN : GAME_STATE_PLAYER_TWO_WIN;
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

  return num_empty_cells == 0 ? GAME_STATE_DRAW : GAME_STATE_PLAYING;
}

// Function to play the game
void play_game() {
  int game_state = GAME_STATE_PLAYING;
  int player_turn = 1;

  while (game_state == GAME_STATE_PLAYING) {
    // Get the player's move
    int move = get_player_move(player_turn == 1 ? PLAYER_ONE : PLAYER_TWO);

    // Check if the move is valid
    while (!is_valid_move(move)) {
      printf("Invalid move. Try again.\n");
      move = get_player_move(player_turn == 1 ? PLAYER_ONE : PLAYER_TWO);
    }

    // Make the move
    make_move(move, player_turn == 1 ? PLAYER_ONE : PLAYER_TWO);

    // Print the game board
    print_board();

    // Check if the game is over
    game_state = is_game_over();

    // Switch players
    player_turn = player_turn == 1 ? 2 : 1;
  }

  // Print the game result
  switch (game_state) {
    case GAME_STATE_PLAYER_ONE_WIN:
      printf("Player One wins!\n");
      break;
    case GAME_STATE_PLAYER_TWO_WIN:
      printf("Player Two wins!\n");
      break;
    case GAME_STATE_DRAW:
      printf("Draw!\n");
      break;
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the game board
  init_board();

  // Print the game board
  print_board();

  // Play the game
  play_game();

  return 0;
}