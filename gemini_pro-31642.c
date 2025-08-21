//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board
#define BOARD_SIZE 8
char board[BOARD_SIZE][BOARD_SIZE];

// Define the player pieces
#define PLAYER1 'X'
#define PLAYER2 'O'

// Define the game state
#define GAME_IN_PROGRESS 0
#define PLAYER1_WINS 1
#define PLAYER2_WINS 2
#define DRAW 3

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
int get_move(char player) {
  int move;

  while (1) {
    printf("Player %c, enter your move (1-%d): ", player, BOARD_SIZE);
    scanf("%d", &move);

    if (move < 1 || move > BOARD_SIZE) {
      printf("Invalid move. Please try again.\n");
    } else if (board[move - 1][move - 1] != ' ') {
      printf("That space is already taken. Please try again.\n");
    } else {
      break;
    }
  }

  return move - 1;
}

// Function to check if the game is over
int check_game_over() {
  // Check for a win in the rows
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
      return board[i][0] == PLAYER1 ? PLAYER1_WINS : PLAYER2_WINS;
    }
  }

  // Check for a win in the columns
  for (int j = 0; j < BOARD_SIZE; j++) {
    if (board[0][j] != ' ' && board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
      return board[0][j] == PLAYER1 ? PLAYER1_WINS : PLAYER2_WINS;
    }
  }

  // Check for a win in the diagonals
  if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
    return board[0][0] == PLAYER1 ? PLAYER1_WINS : PLAYER2_WINS;
  }
  if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
    return board[0][2] == PLAYER1 ? PLAYER1_WINS : PLAYER2_WINS;
  }

  // Check for a draw
  int num_empty_spaces = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        num_empty_spaces++;
      }
    }
  }

  if (num_empty_spaces == 0) {
    return DRAW;
  }

  // The game is still in progress
  return GAME_IN_PROGRESS;
}

// Function to play the game
void play_game() {
  // Initialize the game board
  init_board();

  // Set the current player to player 1
  char current_player = PLAYER1;

  // While the game is in progress
  while (check_game_over() == GAME_IN_PROGRESS) {
    // Print the game board
    print_board();

    // Get the player's move
    int move = get_move(current_player);

    // Place the player's piece on the board
    board[move / BOARD_SIZE][move % BOARD_SIZE] = current_player;

    // Switch the current player
    current_player = current_player == PLAYER1 ? PLAYER2 : PLAYER1;
  }

  // Print the game board
  print_board();

  // Check the game state
  int game_state = check_game_over();

  // Announce the winner
  if (game_state == PLAYER1_WINS) {
    printf("Player 1 wins!\n");
  } else if (game_state == PLAYER2_WINS) {
    printf("Player 2 wins!\n");
  } else {
    printf("Draw!\n");
  }
}

int main() {
  srand(time(NULL));

  // Play the game
  play_game();

  return 0;
}