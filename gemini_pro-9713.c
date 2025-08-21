//GEMINI-pro DATASET v1.0 Category: Game ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board size
#define BOARD_SIZE 10

// Define the number of player
#define NUM_PLAYER 2

// Define the player symbols
#define PLAYER_ONE 'X'
#define PLAYER_TWO 'O'

// Define the game state
#define GAME_STATE_IN_PROGRESS 0
#define GAME_STATE_PLAYER_ONE_WIN 1
#define GAME_STATE_PLAYER_TWO_WIN 2
#define GAME_STATE_DRAW 3

// Define the game board
char board[BOARD_SIZE][BOARD_SIZE];

// Define the current player
int current_player = PLAYER_ONE;

// Define the game state
int game_state = GAME_STATE_IN_PROGRESS;

// Function to initialize the game board
void initialize_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = ' ';
    }
  }
}

// Function to print the game board
void print_board() {
  printf("\n");
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

// Function to get the player input
int get_player_input() {
  int input;
  printf("Player %d, enter your move (1-%d): ", current_player, BOARD_SIZE);
  scanf("%d", &input);
  return input;
}

// Function to place the player symbol on the game board
void place_symbol(int row, int col) {
  board[row][col] = current_player;
}

// Function to check if the game is over
int check_game_over() {
  // Check for horizontal win
  for (int i = 0; i < BOARD_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == current_player) {
        count++;
      }
    }
    if (count == BOARD_SIZE) {
      return current_player == PLAYER_ONE ? GAME_STATE_PLAYER_ONE_WIN : GAME_STATE_PLAYER_TWO_WIN;
    }
  }

  // Check for vertical win
  for (int j = 0; j < BOARD_SIZE; j++) {
    int count = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
      if (board[i][j] == current_player) {
        count++;
      }
    }
    if (count == BOARD_SIZE) {
      return current_player == PLAYER_ONE ? GAME_STATE_PLAYER_ONE_WIN : GAME_STATE_PLAYER_TWO_WIN;
    }
  }

  // Check for diagonal win
  int count1 = 0;
  for (int i = 0, j = 0; i < BOARD_SIZE && j < BOARD_SIZE; i++, j++) {
    if (board[i][j] == current_player) {
      count1++;
    }
  }
  if (count1 == BOARD_SIZE) {
    return current_player == PLAYER_ONE ? GAME_STATE_PLAYER_ONE_WIN : GAME_STATE_PLAYER_TWO_WIN;
  }

  int count2 = 0;
  for (int i = 0, j = BOARD_SIZE - 1; i < BOARD_SIZE && j >= 0; i++, j--) {
    if (board[i][j] == current_player) {
      count2++;
    }
  }
  if (count2 == BOARD_SIZE) {
    return current_player == PLAYER_ONE ? GAME_STATE_PLAYER_ONE_WIN : GAME_STATE_PLAYER_TWO_WIN;
  }

  // Check for draw
  int count_empty = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        count_empty++;
      }
    }
  }
  if (count_empty == 0) {
    return GAME_STATE_DRAW;
  }

  return GAME_STATE_IN_PROGRESS;
}

// Function to start the game
void start_game() {
  // Initialize the game board
  initialize_board();

  // Print the game board
  print_board();

  // While the game is in progress
  while (game_state == GAME_STATE_IN_PROGRESS) {
    // Get the player input
    int row = get_player_input();
    int col = get_player_input();

    // Place the player symbol on the game board
    place_symbol(row - 1, col - 1);

    // Print the game board
    print_board();

    // Check if the game is over
    game_state = check_game_over();

    // Switch the player
    current_player = current_player == PLAYER_ONE ? PLAYER_TWO : PLAYER_ONE;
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

int main() {
  srand(time(NULL));
  start_game();
  return 0;
}