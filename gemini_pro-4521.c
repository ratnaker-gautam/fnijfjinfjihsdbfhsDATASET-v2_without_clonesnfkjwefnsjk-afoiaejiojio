//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: protected
#include <stdio.h>
#include <stdlib.h>

// Define the table size
#define TABLE_SIZE 10

// Define the player types
#define PLAYER_ONE 1
#define PLAYER_TWO 2

// Define the game states
#define GAME_STATE_PLAYING 1
#define GAME_STATE_OVER 2

// Define the winning conditions
#define WIN_CONDITION_ROW 1
#define WIN_CONDITION_COLUMN 2
#define WIN_CONDITION_DIAGONAL 3

// Define the table
int table[TABLE_SIZE][TABLE_SIZE];

// Define the current player
int current_player = PLAYER_ONE;

// Define the game state
int game_state = GAME_STATE_PLAYING;

// Function to initialize the table
void initialize_table() {
  for (int i = 0; i < TABLE_SIZE; i++) {
    for (int j = 0; j < TABLE_SIZE; j++) {
      table[i][j] = 0;
    }
  }
}

// Function to print the table
void print_table() {
  for (int i = 0; i < TABLE_SIZE; i++) {
    for (int j = 0; j < TABLE_SIZE; j++) {
      printf("%d ", table[i][j]);
    }
    printf("\n");
  }
}

// Function to check if a player has won
int check_win(int player) {
  // Check for a win in a row
  for (int i = 0; i < TABLE_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < TABLE_SIZE; j++) {
      if (table[i][j] == player) {
        count++;
      }
    }
    if (count == TABLE_SIZE) {
      return WIN_CONDITION_ROW;
    }
  }

  // Check for a win in a column
  for (int j = 0; j < TABLE_SIZE; j++) {
    int count = 0;
    for (int i = 0; i < TABLE_SIZE; i++) {
      if (table[i][j] == player) {
        count++;
      }
    }
    if (count == TABLE_SIZE) {
      return WIN_CONDITION_COLUMN;
    }
  }

  // Check for a win in a diagonal
  int count_diagonal1 = 0;
  int count_diagonal2 = 0;
  for (int i = 0; i < TABLE_SIZE; i++) {
    if (table[i][i] == player) {
      count_diagonal1++;
    }
    if (table[i][TABLE_SIZE - i - 1] == player) {
      count_diagonal2++;
    }
  }
  if (count_diagonal1 == TABLE_SIZE || count_diagonal2 == TABLE_SIZE) {
    return WIN_CONDITION_DIAGONAL;
  }

  // No win condition met
  return 0;
}

// Function to get the player's move
int get_move(int player) {
  int move;
  printf("Player %d, enter your move: ", player);
  scanf("%d", &move);
  return move;
}

// Function to make a move
void make_move(int player, int move) {
  int row = move / TABLE_SIZE;
  int column = move % TABLE_SIZE;
  table[row][column] = player;
}

// Function to play the game
void play_game() {
  while (game_state == GAME_STATE_PLAYING) {
    // Get the player's move
    int move = get_move(current_player);

    // Make the move
    make_move(current_player, move);

    // Check if the player has won
    int win_condition = check_win(current_player);
    if (win_condition != 0) {
      printf("Player %d wins!\n", current_player);
      game_state = GAME_STATE_OVER;
      break;
    }

    // Switch to the other player
    current_player = current_player == PLAYER_ONE ? PLAYER_TWO : PLAYER_ONE;
  }
}

// Main function
int main() {
  // Initialize the table
  initialize_table();

  // Play the game
  play_game();

  return 0;
}