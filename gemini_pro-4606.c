//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5
#define NUM_MINES 5

typedef struct {
  int value;
  int is_mine;
  int is_revealed;
} cell;

void init_table(cell table[ROWS][COLS]) {
  int i, j;
  for (i = 0; i < ROWS; i++) {
    for (j = 0; j < COLS; j++) {
      table[i][j].value = 0;
      table[i][j].is_mine = 0;
      table[i][j].is_revealed = 0;
    }
  }
}

void set_mines(cell table[ROWS][COLS]) {
  int i, j, k;
  srand(time(NULL));
  for (i = 0; i < NUM_MINES; i++) {
    do {
      j = rand() % ROWS;
      k = rand() % COLS;
    } while (table[j][k].is_mine);
    table[j][k].is_mine = 1;
  }
}

void count_neighbors(cell table[ROWS][COLS]) {
  int i, j, k, l;
  for (i = 0; i < ROWS; i++) {
    for (j = 0; j < COLS; j++) {
      if (table[i][j].is_mine) {
        for (k = i - 1; k <= i + 1; k++) {
          for (l = j - 1; l <= j + 1; l++) {
            if (k >= 0 && k < ROWS && l >= 0 && l < COLS && !table[k][l].is_mine) {
              table[k][l].value++;
            }
          }
        }
      }
    }
  }
}

void print_table(cell table[ROWS][COLS]) {
  int i, j;
  printf("  ");
  for (i = 0; i < COLS; i++) {
    printf("%d ", i + 1);
  }
  printf("\n");
  for (i = 0; i < ROWS; i++) {
    printf("%d ", i + 1);
    for (j = 0; j < COLS; j++) {
      if (!table[i][j].is_revealed) {
        printf("? ");
      } else if (table[i][j].is_mine) {
        printf("* ");
      } else {
        printf("%d ", table[i][j].value);
      }
    }
    printf("\n");
  }
}

int get_input(int *row, int *col) {
  int input;
  do {
    printf("Enter row and column (e.g. 1 3): ");
    scanf("%d %d", row, col);
    if (*row < 1 || *row > ROWS || *col < 1 || *col > COLS) {
      printf("Invalid input. Try again.\n");
      input = 0;
    } else {
      input = 1;
    }
  } while (!input);
  return input;
}

int play_game(cell table[ROWS][COLS]) {
  int game_over = 0;
  int won = 0;
  int num_revealed = 0;
  int row, col;
  while (!game_over) {
    print_table(table);
    if (get_input(&row, &col)) {
      if (table[row - 1][col - 1].is_mine) {
        game_over = 1;
        printf("You lose!\n");
      } else {
        table[row - 1][col - 1].is_revealed = 1;
        num_revealed++;
        if (num_revealed == ROWS * COLS - NUM_MINES) {
          game_over = 1;
          won = 1;
          printf("You win!\n");
        }
      }
    }
  }
  return won;
}

int main() {
  cell table[ROWS][COLS];
  init_table(table);
  set_mines(table);
  count_neighbors(table);
  play_game(table);
  return 0;
}