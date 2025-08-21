//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: visionary
#include <stdlib.h>
#include <stdio.h>

// Define the table size
#define TABLE_SIZE 8

// Define the player types
#define PLAYER_X 'X'
#define PLAYER_O 'O'

// Define the game states
#define GAME_STATE_IN_PROGRESS 0
#define GAME_STATE_PLAYER_X_WINS 1
#define GAME_STATE_PLAYER_O_WINS 2
#define GAME_STATE_TIE 3

// Define the table
char table[TABLE_SIZE][TABLE_SIZE];

// Define the current player
char current_player = PLAYER_X;

// Define the game state
int game_state = GAME_STATE_IN_PROGRESS;

// Function to print the table
void print_table() {
  for (int i = 0; i < TABLE_SIZE; i++) {
    for (int j = 0; j < TABLE_SIZE; j++) {
      printf("%c ", table[i][j]);
    }
    printf("\n");
  }
}

// Function to check if the game is over
int check_game_over() {
  // Check if there is a winner
  for (int i = 0; i < TABLE_SIZE; i++) {
    // Check if there is a winner in the row
    if (table[i][0] != ' ' && table[i][0] == table[i][1] && table[i][1] == table[i][2]) {
      return table[i][0] == PLAYER_X ? GAME_STATE_PLAYER_X_WINS : GAME_STATE_PLAYER_O_WINS;
    }
    // Check if there is a winner in the column
    if (table[0][i] != ' ' && table[0][i] == table[1][i] && table[1][i] == table[2][i]) {
      return table[0][i] == PLAYER_X ? GAME_STATE_PLAYER_X_WINS : GAME_STATE_PLAYER_O_WINS;
    }
  }
  // Check if there is a winner in the diagonal
  if (table[0][0] != ' ' && table[0][0] == table[1][1] && table[1][1] == table[2][2]) {
    return table[0][0] == PLAYER_X ? GAME_STATE_PLAYER_X_WINS : GAME_STATE_PLAYER_O_WINS;
  }
  if (table[0][2] != ' ' && table[0][2] == table[1][1] && table[1][1] == table[2][0]) {
    return table[0][2] == PLAYER_X ? GAME_STATE_PLAYER_X_WINS : GAME_STATE_PLAYER_O_WINS;
  }
  // Check if there is a tie
  int count = 0;
  for (int i = 0; i < TABLE_SIZE; i++) {
    for (int j = 0; j < TABLE_SIZE; j++) {
      if (table[i][j] != ' ') {
        count++;
      }
    }
  }
  if (count == TABLE_SIZE * TABLE_SIZE) {
    return GAME_STATE_TIE;
  }
  // The game is still in progress
  return GAME_STATE_IN_PROGRESS;
}

// Function to get the player's move
void get_player_move() {
  int row, column;
  printf("Enter the row and column for your move (1-3): ");
  scanf("%d %d", &row, &column);
  // Check if the move is valid
  while (table[row - 1][column - 1] != ' ' || row < 1 || row > TABLE_SIZE || column < 1 || column > TABLE_SIZE) {
    printf("Invalid move. Enter a valid move: ");
    scanf("%d %d", &row, &column);
  }
  // Make the move
  table[row - 1][column - 1] = current_player;
}

// Function to switch the current player
void switch_player() {
  if (current_player == PLAYER_X) {
    current_player = PLAYER_O;
  } else {
    current_player = PLAYER_X;
  }
}

// Function to play the game
void play_game() {
  // Print the table
  print_table();
  // Get the player's move
  get_player_move();
  // Check if the game is over
  game_state = check_game_over();
  // Switch the current player
  switch_player();
}

// Main function
int main() {
  // Initialize the table
  for (int i = 0; i < TABLE_SIZE; i++) {
    for (int j = 0; j < TABLE_SIZE; j++) {
      table[i][j] = ' ';
    }
  }

  // Play the game
  while (game_state == GAME_STATE_IN_PROGRESS) {
    play_game();
  }

  // Print the game over message
  if (game_state == GAME_STATE_PLAYER_X_WINS) {
    printf("Player X wins!\n");
  } else if (game_state == GAME_STATE_PLAYER_O_WINS) {
    printf("Player O wins!\n");
  } else {
    printf("Tie!\n");
  }

  return 0;
}