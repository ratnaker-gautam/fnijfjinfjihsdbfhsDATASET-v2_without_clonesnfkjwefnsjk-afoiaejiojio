//GEMINI-pro DATASET v1.0 Category: Game ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board
#define BOARD_WIDTH 8
#define BOARD_HEIGHT 8

// Define the player pieces
#define PLAYER1 'X'
#define PLAYER2 'O'

// Define the game state
#define GAME_STATE_PLAYING 0
#define GAME_STATE_PLAYER1_WIN 1
#define GAME_STATE_PLAYER2_WIN 2
#define GAME_STATE_DRAW 3

// Define the game board
char board[BOARD_WIDTH][BOARD_HEIGHT];

// Define the current player
char current_player = PLAYER1;

// Define the game state
int game_state = GAME_STATE_PLAYING;

// Function to print the game board
void print_board() {
  for (int i = 0; i < BOARD_HEIGHT; i++) {
    for (int j = 0; j < BOARD_WIDTH; j++) {
      printf("%c", board[i][j]);
    }
    printf("\n");
  }
}

// Function to get a valid move from the player
int get_move(char player) {
  int move;
  while (1) {
    printf("Player %c, enter your move (1-8): ", player);
    scanf("%d", &move);
    if (move < 1 || move > 8) {
      printf("Invalid move. Please enter a number between 1 and 8.\n");
    } else if (board[move - 1][0] != ' ') {
      printf("Invalid move. That column is full.\n");
    } else {
      return move - 1;
    }
  }
}

// Function to make a move on the game board
void make_move(int move) {
  for (int i = BOARD_HEIGHT - 1; i >= 0; i--) {
    if (board[i][move] == ' ') {
      board[i][move] = current_player;
      break;
    }
  }
}

// Function to check if the game is over
int check_game_over() {
  // Check for a horizontal win
  for (int i = 0; i < BOARD_HEIGHT; i++) {
    if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][2] == board[i][3]) {
      return current_player == PLAYER1 ? GAME_STATE_PLAYER1_WIN : GAME_STATE_PLAYER2_WIN;
    }
  }

  // Check for a vertical win
  for (int i = 0; i < BOARD_WIDTH; i++) {
    if (board[0][i] != ' ' && board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[2][i] == board[3][i]) {
      return current_player == PLAYER1 ? GAME_STATE_PLAYER1_WIN : GAME_STATE_PLAYER2_WIN;
    }
  }

  // Check for a diagonal win
  if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[2][2] == board[3][3]) {
    return current_player == PLAYER1 ? GAME_STATE_PLAYER1_WIN : GAME_STATE_PLAYER2_WIN;
  }

  if (board[0][3] != ' ' && board[0][3] == board[1][2] && board[1][2] == board[2][1] && board[2][1] == board[3][0]) {
    return current_player == PLAYER1 ? GAME_STATE_PLAYER1_WIN : GAME_STATE_PLAYER2_WIN;
  }

  // Check for a draw
  int num_empty_cells = 0;
  for (int i = 0; i < BOARD_HEIGHT; i++) {
    for (int j = 0; j < BOARD_WIDTH; j++) {
      if (board[i][j] == ' ') {
        num_empty_cells++;
      }
    }
  }

  if (num_empty_cells == 0) {
    return GAME_STATE_DRAW;
  }

  // The game is not over
  return GAME_STATE_PLAYING;
}

// Function to play the game
void play_game() {
  // Initialize the game board
  for (int i = 0; i < BOARD_HEIGHT; i++) {
    for (int j = 0; j < BOARD_WIDTH; j++) {
      board[i][j] = ' ';
    }
  }

  // Print the game board
  print_board();

  // While the game is not over
  while (game_state == GAME_STATE_PLAYING) {
    // Get a move from the current player
    int move = get_move(current_player);

    // Make the move on the game board
    make_move(move);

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
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play the game
  play_game();

  return 0;
}