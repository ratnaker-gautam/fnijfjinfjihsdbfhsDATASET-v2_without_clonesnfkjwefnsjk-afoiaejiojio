//GEMINI-pro DATASET v1.0 Category: Game ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the board size
#define BOARD_SIZE 5

// Define the player symbols
#define PLAYER_X 'X'
#define PLAYER_O 'O'

// Define the game states
#define GAME_STATE_PLAYING 0
#define GAME_STATE_X_WINS 1
#define GAME_STATE_O_WINS 2
#define GAME_STATE_TIE 3

// Create the game board
char board[BOARD_SIZE][BOARD_SIZE];

// Initialize the game state
int game_state = GAME_STATE_PLAYING;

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

// Function to check if the game is over
int check_game_over() {
  // Check for X wins
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][0] == PLAYER_X && board[i][1] == PLAYER_X && board[i][2] == PLAYER_X) {
      return GAME_STATE_X_WINS;
    }
    if (board[0][i] == PLAYER_X && board[1][i] == PLAYER_X && board[2][i] == PLAYER_X) {
      return GAME_STATE_X_WINS;
    }
  }

  // Check for O wins
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][0] == PLAYER_O && board[i][1] == PLAYER_O && board[i][2] == PLAYER_O) {
      return GAME_STATE_O_WINS;
    }
    if (board[0][i] == PLAYER_O && board[1][i] == PLAYER_O && board[2][i] == PLAYER_O) {
      return GAME_STATE_O_WINS;
    }
  }

  // Check for a tie
  int tie = 1;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        tie = 0;
        break;
      }
    }
  }
  if (tie) {
    return GAME_STATE_TIE;
  }

  // The game is still playing
  return GAME_STATE_PLAYING;
}

// Function to get the player's move
int get_player_move(char player) {
  int move;
  do {
    printf("Player %c, enter your move (1-9): ", player);
    scanf("%d", &move);
  } while (move < 1 || move > 9 || board[(move - 1) / 3][(move - 1) % 3] != ' ');
  return move;
}

// Function to play the game
void play_game() {
  // Initialize the game board
  initialize_board();

  // Print the game board
  print_board();

  // Loop until the game is over
  while (game_state == GAME_STATE_PLAYING) {
    // Get the player X's move
    int move_x = get_player_move(PLAYER_X);

    // Place the player X's symbol on the board
    board[(move_x - 1) / 3][(move_x - 1) % 3] = PLAYER_X;

    // Print the game board
    print_board();

    // Check if the game is over
    game_state = check_game_over();

    // If the game is not over, get the player O's move
    if (game_state == GAME_STATE_PLAYING) {
      // Get the player O's move
      int move_o = get_player_move(PLAYER_O);

      // Place the player O's symbol on the board
      board[(move_o - 1) / 3][(move_o - 1) % 3] = PLAYER_O;

      // Print the game board
      print_board();

      // Check if the game is over
      game_state = check_game_over();
    }
  }

  // Print the game result
  if (game_state == GAME_STATE_X_WINS) {
    printf("Player X wins!\n");
  } else if (game_state == GAME_STATE_O_WINS) {
    printf("Player O wins!\n");
  } else if (game_state == GAME_STATE_TIE) {
    printf("Tie!\n");
  }
}

// Main function
int main() {
  srand(time(NULL));

  // Play the game
  play_game();

  return 0;
}