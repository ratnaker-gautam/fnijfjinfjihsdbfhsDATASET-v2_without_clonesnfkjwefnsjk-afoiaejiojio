//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Table dimensions
#define ROWS 6
#define COLS 7

// Player types
#define PLAYER1 1
#define PLAYER2 2

// Game states
#define PLAYING 0
#define PLAYER1_WON 1
#define PLAYER2_WON 2
#define DRAW 3

// Table representation
char table[ROWS][COLS];

// Player turns
int player_turn = PLAYER1;

// Game state
int game_state = PLAYING;

// Function to initialize the table
void init_table() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      table[i][j] = ' ';
    }
  }
}

// Function to print the table
void print_table() {
  printf("  1 2 3 4 5 6 7\n");
  for (int i = 0; i < ROWS; i++) {
    printf("%d ", i + 1);
    for (int j = 0; j < COLS; j++) {
      printf("| %c ", table[i][j]);
    }
    printf("|\n");
  }
  printf("  ---------------\n");
}

// Function to get the column number from the player's input
int get_column() {
  int column;
  printf("Player %d, enter a column (1-7): ", player_turn);
  scanf("%d", &column);
  return column - 1;
}

// Function to check if the column is valid
int is_valid_column(int column) {
  return column >= 0 && column < COLS && table[0][column] == ' ';
}

// Function to drop a piece into the column
void drop_piece(int column) {
  int row = ROWS - 1;
  while (row >= 0 && table[row][column] == ' ') {
    row--;
  }
  table[row + 1][column] = player_turn == PLAYER1 ? 'X' : 'O';
}

// Function to check if there is a winner
int check_winner() {
  // Check for horizontal wins
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS - 3; j++) {
      if (table[i][j] != ' ' && table[i][j] == table[i][j + 1] && table[i][j] == table[i][j + 2] && table[i][j] == table[i][j + 3]) {
        return table[i][j] == 'X' ? PLAYER1_WON : PLAYER2_WON;
      }
    }
  }

  // Check for vertical wins
  for (int i = 0; i < ROWS - 3; i++) {
    for (int j = 0; j < COLS; j++) {
      if (table[i][j] != ' ' && table[i][j] == table[i + 1][j] && table[i][j] == table[i + 2][j] && table[i][j] == table[i + 3][j]) {
        return table[i][j] == 'X' ? PLAYER1_WON : PLAYER2_WON;
      }
    }
  }

  // Check for diagonal wins
  for (int i = 0; i < ROWS - 3; i++) {
    for (int j = 0; j < COLS - 3; j++) {
      if (table[i][j] != ' ' && table[i][j] == table[i + 1][j + 1] && table[i][j] == table[i + 2][j + 2] && table[i][j] == table[i + 3][j + 3]) {
        return table[i][j] == 'X' ? PLAYER1_WON : PLAYER2_WON;
      }
    }
  }

  for (int i = 0; i < ROWS - 3; i++) {
    for (int j = 3; j < COLS; j++) {
      if (table[i][j] != ' ' && table[i][j] == table[i + 1][j - 1] && table[i][j] == table[i + 2][j - 2] && table[i][j] == table[i + 3][j - 3]) {
        return table[i][j] == 'X' ? PLAYER1_WON : PLAYER2_WON;
      }
    }
  }

  // Check for a draw
  int count = 0;
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      if (table[i][j] != ' ') {
        count++;
      }
    }
  }
  if (count == ROWS * COLS) {
    return DRAW;
  }

  return PLAYING;
}

// Function to switch the player turn
void switch_player() {
  player_turn = player_turn == PLAYER1 ? PLAYER2 : PLAYER1;
}

// Main game loop
int main() {
  init_table();
  print_table();

  while (game_state == PLAYING) {
    int column = get_column();
    while (!is_valid_column(column)) {
      printf("Invalid column. Please enter a valid column (1-7): ");
      column = get_column();
    }
    drop_piece(column);
    print_table();
    game_state = check_winner();
    switch_player();
  }

  switch (game_state) {
    case PLAYER1_WON:
      printf("Player 1 wins!\n");
      break;
    case PLAYER2_WON:
      printf("Player 2 wins!\n");
      break;
    case DRAW:
      printf("Draw!\n");
      break;
  }

  return 0;
}