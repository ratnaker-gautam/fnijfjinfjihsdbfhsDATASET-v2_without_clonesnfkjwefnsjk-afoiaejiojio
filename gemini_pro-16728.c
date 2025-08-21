//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TABLE_SIZE 9

int table[TABLE_SIZE][TABLE_SIZE];
int player_turn;

void init_table() {
  for (int i = 0; i < TABLE_SIZE; i++) {
    for (int j = 0; j < TABLE_SIZE; j++) {
      table[i][j] = 0;
    }
  }
}

void print_table() {
  printf("\n");
  for (int i = 0; i < TABLE_SIZE; i++) {
    for (int j = 0; j < TABLE_SIZE; j++) {
      printf("%d ", table[i][j]);
    }
    printf("\n");
  }
}

int check_winner() {
  // Check rows
  for (int i = 0; i < TABLE_SIZE; i++) {
    if (table[i][0] != 0 && table[i][0] == table[i][1] && table[i][1] == table[i][2]) {
      return table[i][0];
    }
  }

  // Check columns
  for (int j = 0; j < TABLE_SIZE; j++) {
    if (table[0][j] != 0 && table[0][j] == table[1][j] && table[1][j] == table[2][j]) {
      return table[0][j];
    }
  }

  // Check diagonals
  if (table[0][0] != 0 && table[0][0] == table[1][1] && table[1][1] == table[2][2]) {
    return table[0][0];
  }

  if (table[0][2] != 0 && table[0][2] == table[1][1] && table[1][1] == table[2][0]) {
    return table[0][2];
  }

  // Check for draw
  int draw = 1;
  for (int i = 0; i < TABLE_SIZE; i++) {
    for (int j = 0; j < TABLE_SIZE; j++) {
      if (table[i][j] == 0) {
        draw = 0;
      }
    }
  }

  if (draw) {
    return 3;
  }

  return 0;
}

void player_move() {
  int row, col;

  printf("Player %d's turn:\n", player_turn);
  printf("Enter row (0-2): ");
  scanf("%d", &row);
  printf("Enter column (0-2): ");
  scanf("%d", &col);

  if (row < 0 || row >= TABLE_SIZE || col < 0 || col >= TABLE_SIZE || table[row][col] != 0) {
    printf("Invalid move. Try again.\n");
    player_move();
  } else {
    table[row][col] = player_turn;
  }
}

int main() {
  srand(time(NULL));

  // Initialize the table
  init_table();

  // Print the initial table
  print_table();

  // Game loop
  while (1) {
    // Player 1's turn
    player_turn = 1;
    player_move();

    // Print the table
    print_table();

    // Check if there is a winner
    int winner = check_winner();
    if (winner != 0) {
      if (winner == 3) {
        printf("Draw!\n");
      } else {
        printf("Player %d wins!\n", winner);
      }
      break;
    }

    // Player 2's turn
    player_turn = 2;
    player_move();

    // Print the table
    print_table();

    // Check if there is a winner
    winner = check_winner();
    if (winner != 0) {
      if (winner == 3) {
        printf("Draw!\n");
      } else {
        printf("Player %d wins!\n", winner);
      }
      break;
    }
  }

  return 0;
}