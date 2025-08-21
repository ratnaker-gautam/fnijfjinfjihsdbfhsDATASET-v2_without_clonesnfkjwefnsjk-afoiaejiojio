//GEMINI-pro DATASET v1.0 Category: Game ; Style: lively
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

// Define the game board size
#define BOARD_SIZE 9

// Define the player symbols
#define PLAYER_1 'X'
#define PLAYER_2 'O'

// Define the game status
#define GAME_IN_PROGRESS 0
#define PLAYER_1_WINS 1
#define PLAYER_2_WINS 2
#define TIE 3

// Create the game board
char board[BOARD_SIZE][BOARD_SIZE];

// Initialize the game status
int game_status = GAME_IN_PROGRESS;

// Initialize the current player
char current_player = PLAYER_1;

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
  printf("\n");
}

// Function to check if a player has won
int check_win() {
  // Check rows for a win
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
      return board[i][0] == PLAYER_1 ? PLAYER_1_WINS : PLAYER_2_WINS;
    }
  }

  // Check columns for a win
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[0][i] != ' ' && board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
      return board[0][i] == PLAYER_1 ? PLAYER_1_WINS : PLAYER_2_WINS;
    }
  }

  // Check diagonals for a win
  if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
    return board[0][0] == PLAYER_1 ? PLAYER_1_WINS : PLAYER_2_WINS;
  }
  if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
    return board[0][2] == PLAYER_1 ? PLAYER_1_WINS : PLAYER_2_WINS;
  }

  // Check for a tie
  int num_empty_cells = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        num_empty_cells++;
      }
    }
  }

  if (num_empty_cells == 0) {
    return TIE;
  }

  // No winner yet
  return GAME_IN_PROGRESS;
}

// Function to get the player's move
int get_move(char player) {
  int move;
  printf("Player %c, enter your move (1-9): ", player);
  scanf("%d", &move);

  // Validate the move
  while (move < 1 || move > 9 || board[(move - 1) / 3][(move - 1) % 3] != ' ') {
    printf("Invalid move. Try again: ");
    scanf("%d", &move);
  }

  return move;
}

// Function to make a move
void make_move(int move) {
  board[(move - 1) / 3][(move - 1) % 3] = current_player;

  // Switch the current player
  current_player = current_player == PLAYER_1 ? PLAYER_2 : PLAYER_1;
}

// Function to play the game
void play_game() {
  // Initialize the game board
  initialize_board();

  // Print the game board
  print_board();

  // Main game loop
  while (game_status == GAME_IN_PROGRESS) {
    // Get the player's move
    int move = get_move(current_player);

    // Make the move
    make_move(move);

    // Check if the player has won
    game_status = check_win();

    // Print the game board
    print_board();
  }

  // Print the game result
  if (game_status == PLAYER_1_WINS) {
    printf("Player 1 wins!\n");
  } else if (game_status == PLAYER_2_WINS) {
    printf("Player 2 wins!\n");
  } else {
    printf("Tie!\n");
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play the game
  play_game();

  return 0;
}