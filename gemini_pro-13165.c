//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ROWS 8
#define COLS 8
#define NUM_BOMBS 10

typedef struct {
  int bombs_around;
  int revealed;
  int flagged;
} cell;

cell table[ROWS][COLS];

void initialize_table() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      table[i][j].bombs_around = 0;
      table[i][j].revealed = 0;
      table[i][j].flagged = 0;
    }
  }
}

void plant_bombs() {
  srand(time(NULL));
  for (int i = 0; i < NUM_BOMBS; i++) {
    int row = rand() % ROWS;
    int col = rand() % COLS;
    table[row][col].bombs_around = -1;
  }
}

void calculate_bombs_around() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      if (table[i][j].bombs_around == -1) {
        continue;
      }
      for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
          int x = i + dx;
          int y = j + dy;
          if (x >= 0 && x < ROWS && y >= 0 && y < COLS &&
              table[x][y].bombs_around != -1) {
            table[x][y].bombs_around++;
          }
        }
      }
    }
  }
}

void print_table() {
  printf("   ");
  for (int i = 0; i < COLS; i++) {
    printf("%d ", i);
  }
  printf("\n");
  for (int i = 0; i < ROWS; i++) {
    printf("%d ", i);
    for (int j = 0; j < COLS; j++) {
      if (table[i][j].revealed) {
        if (table[i][j].bombs_around == -1) {
          printf("B ");
        } else {
          printf("%d ", table[i][j].bombs_around);
        }
      } else if (table[i][j].flagged) {
        printf("F ");
      } else {
        printf("? ");
      }
    }
    printf("\n");
  }
}

void reveal_cell(int row, int col) {
  if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
    return;
  }
  if (table[row][col].revealed || table[row][col].flagged) {
    return;
  }
  table[row][col].revealed = 1;
  if (table[row][col].bombs_around == 0) {
    for (int dx = -1; dx <= 1; dx++) {
      for (int dy = -1; dy <= 1; dy++) {
        int x = row + dx;
        int y = col + dy;
        reveal_cell(x, y);
      }
    }
  }
}

void flag_cell(int row, int col) {
  if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
    return;
  }
  table[row][col].flagged = !table[row][col].flagged;
}

int main() {
  initialize_table();
  plant_bombs();
  calculate_bombs_around();

  int game_over = 0;
  int won = 0;

  while (!game_over) {
    print_table();
    printf("Enter a command (reveal/flag): ");
    char command[10];
    scanf("%s", command);
    if (strcmp(command, "reveal") == 0) {
      int row, col;
      printf("Enter the row and column to reveal: ");
      scanf("%d %d", &row, &col);
      reveal_cell(row, col);
    } else if (strcmp(command, "flag") == 0) {
      int row, col;
      printf("Enter the row and column to flag: ");
      scanf("%d %d", &row, &col);
      flag_cell(row, col);
    } else {
      printf("Invalid command\n");
    }

    // Check if game over
    int bombs_left = NUM_BOMBS;
    int cells_left = ROWS * COLS;
    for (int i = 0; i < ROWS; i++) {
      for (int j = 0; j < COLS; j++) {
        if (table[i][j].revealed) {
          cells_left--;
        }
        if (table[i][j].flagged && table[i][j].bombs_around == -1) {
          bombs_left--;
        }
      }
    }
    if (bombs_left == 0) {
      won = 1;
      game_over = 1;
    } else if (cells_left == NUM_BOMBS) {
      game_over = 1;
    }
  }

  print_table();

  if (won) {
    printf("You win!\n");
  } else {
    printf("You lose!\n");
  }

  return 0;
}