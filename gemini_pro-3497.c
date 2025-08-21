//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the game board dimensions
#define WIDTH 8
#define HEIGHT 8

// Define the player types
#define PLAYER_ONE 'X'
#define PLAYER_TWO 'O'

// Define the game states
#define STATE_PLAYING 0
#define STATE_DRAW 1
#define STATE_WIN 2

// Define the game board
char board[WIDTH][HEIGHT];

// Define the current player
char current_player = PLAYER_ONE;

// Define the game state
int game_state = STATE_PLAYING;

// Initialize the game board
void init_board() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      board[i][j] = ' ';
    }
  }
}

// Print the game board
void print_board() {
  printf("\n");
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
  printf("\n");
}

// Get the player's move
int get_move() {
  int move;
  printf("Enter your move (1-64): ");
  scanf("%d", &move);
  return move;
}

// Check if the move is valid
int is_valid_move(int move) {
  int row = (move - 1) / 8;
  int col = (move - 1) % 8;
  return board[row][col] == ' ';
}

// Make the move
void make_move(int move) {
  int row = (move - 1) / 8;
  int col = (move - 1) % 8;
  board[row][col] = current_player;
}

// Check if the game is over
int is_game_over() {
  // Check for a win
  for (int i = 0; i < WIDTH; i++) {
    if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][2] == board[i][3] && board[i][3] == board[i][4] && board[i][4] == board[i][5] && board[i][5] == board[i][6] && board[i][6] == board[i][7]) {
      return STATE_WIN;
    }
  }
  for (int j = 0; j < HEIGHT; j++) {
    if (board[0][j] != ' ' && board[0][j] == board[1][j] && board[1][j] == board[2][j] && board[2][j] == board[3][j] && board[3][j] == board[4][j] && board[4][j] == board[5][j] && board[5][j] == board[6][j] && board[6][j] == board[7][j]) {
      return STATE_WIN;
    }
  }
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      if (board[i][j] != ' ' && board[i][j] == board[i+1][j+1] && board[i+1][j+1] == board[i+2][j+2] && board[i+2][j+2] == board[i+3][j+3] && board[i+3][j+3] == board[i+4][j+4] && board[i+4][j+4] == board[i+5][j+5] && board[i+5][j+5] == board[i+6][j+6] && board[i+6][j+6] == board[i+7][j+7]) {
        return STATE_WIN;
      }
    }
  }
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 7; j >= 0; j--) {
      if (board[i][j] != ' ' && board[i][j] == board[i+1][j-1] && board[i+1][j-1] == board[i+2][j-2] && board[i+2][j-2] == board[i+3][j-3] && board[i+3][j-3] == board[i+4][j-4] && board[i+4][j-4] == board[i+5][j-5] && board[i+5][j-5] == board[i+6][j-6] && board[i+6][j-6] == board[i+7][j-7]) {
        return STATE_WIN;
      }
    }
  }

  // Check for a draw
  int num_empty_cells = 0;
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      if (board[i][j] == ' ') {
        num_empty_cells++;
      }
    }
  }
  if (num_empty_cells == 0) {
    return STATE_DRAW;
  }

  // The game is still playing
  return STATE_PLAYING;
}

// Switch the current player
void switch_player() {
  if (current_player == PLAYER_ONE) {
    current_player = PLAYER_TWO;
  } else {
    current_player = PLAYER_ONE;
  }
}

// Play the game
void play_game() {
  // Initialize the game board
  init_board();

  // Print the game board
  print_board();

  // While the game is still playing
  while (game_state == STATE_PLAYING) {
    // Get the player's move
    int move = get_move();

    // Check if the move is valid
    if (!is_valid_move(move)) {
      printf("Invalid move. Please try again.\n");
      continue;
    }

    // Make the move
    make_move(move);

    // Print the game board
    print_board();

    // Check if the game is over
    game_state = is_game_over();

    // Switch the current player
    switch_player();
  }

  // Print the game result
  if (game_state == STATE_WIN) {
    printf("%c wins!\n", current_player);
  } else if (game_state == STATE_DRAW) {
    printf("Draw!\n");
  }
}

int main() {
  //srand(time(NULL));

  // Play the game
  play_game();

  return 0;
}