//Code Llama-13B DATASET v1.0 Category: Table Game ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_ROWS 6
#define NUM_COLS 7

// Function prototypes
void print_table(int table[NUM_ROWS][NUM_COLS]);
int check_win(int table[NUM_ROWS][NUM_COLS], int row, int col);
void make_move(int table[NUM_ROWS][NUM_COLS], int row, int col, int player);
void print_winner(int player);

int main() {
  int table[NUM_ROWS][NUM_COLS] = {{0, 0, 0, 0, 0, 0, 0},
                                  {0, 0, 0, 0, 0, 0, 0},
                                  {0, 0, 0, 0, 0, 0, 0},
                                  {0, 0, 0, 0, 0, 0, 0},
                                  {0, 0, 0, 0, 0, 0, 0},
                                  {0, 0, 0, 0, 0, 0, 0}};

  int player = 1;
  int row, col;

  srand(time(NULL));

  print_table(table);

  while (1) {
    printf("Player %d, enter row and column (e.g. 3 4): ", player);
    scanf("%d %d", &row, &col);

    if (row < 1 || row > NUM_ROWS || col < 1 || col > NUM_COLS) {
      printf("Invalid move.\n");
      continue;
    }

    if (table[row - 1][col - 1] != 0) {
      printf("Cell is already occupied.\n");
      continue;
    }

    make_move(table, row, col, player);
    print_table(table);

    if (check_win(table, row, col)) {
      print_winner(player);
      break;
    }

    player = 3 - player;
  }

  return 0;
}

void print_table(int table[NUM_ROWS][NUM_COLS]) {
  int i, j;

  printf("  1 2 3 4 5 6 7\n");

  for (i = 0; i < NUM_ROWS; i++) {
    printf("%d ", i + 1);
    for (j = 0; j < NUM_COLS; j++) {
      if (table[i][j] == 1) {
        printf("X ");
      } else if (table[i][j] == 2) {
        printf("O ");
      } else {
        printf(". ");
      }
    }
    printf("\n");
  }
}

int check_win(int table[NUM_ROWS][NUM_COLS], int row, int col) {
  int i, j;

  // Check rows
  for (i = 0; i < NUM_ROWS; i++) {
    int count = 0;
    for (j = 0; j < NUM_COLS; j++) {
      if (table[i][j] == table[row - 1][col - 1]) {
        count++;
      }
    }
    if (count == 4) {
      return 1;
    }
  }

  // Check columns
  for (j = 0; j < NUM_COLS; j++) {
    int count = 0;
    for (i = 0; i < NUM_ROWS; i++) {
      if (table[i][j] == table[row - 1][col - 1]) {
        count++;
      }
    }
    if (count == 4) {
      return 1;
    }
  }

  // Check diagonals
  for (i = 0; i < NUM_ROWS; i++) {
    for (j = 0; j < NUM_COLS; j++) {
      int count = 0;
      if (i == row - 1 && j == col - 1) {
        continue;
      }
      if (i < row - 1 && j < col - 1) {
        for (int k = 0; k < 4; k++) {
          if (table[i + k][j + k] == table[row - 1][col - 1]) {
            count++;
          }
        }
      } else if (i < row - 1 && j > col - 1) {
        for (int k = 0; k < 4; k++) {
          if (table[i + k][j - k] == table[row - 1][col - 1]) {
            count++;
          }
        }
      } else if (i > row - 1 && j < col - 1) {
        for (int k = 0; k < 4; k++) {
          if (table[i - k][j + k] == table[row - 1][col - 1]) {
            count++;
          }
        }
      } else if (i > row - 1 && j > col - 1) {
        for (int k = 0; k < 4; k++) {
          if (table[i - k][j - k] == table[row - 1][col - 1]) {
            count++;
          }
        }
      }
      if (count == 4) {
        return 1;
      }
    }
  }

  return 0;
}

void make_move(int table[NUM_ROWS][NUM_COLS], int row, int col, int player) {
  table[row - 1][col - 1] = player;
}

void print_winner(int player) {
  if (player == 1) {
    printf("Player 1 wins!\n");
  } else {
    printf("Player 2 wins!\n");
  }
}