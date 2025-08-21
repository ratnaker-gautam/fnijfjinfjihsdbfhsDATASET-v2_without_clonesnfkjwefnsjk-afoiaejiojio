//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: Dennis Ritchie
// C Bingo Simulator
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 5
#define MAX_COLS 5
#define MAX_BINGO_NUMBERS 25

// Global variables
int bingo_numbers[MAX_BINGO_NUMBERS];
int bingo_grid[MAX_ROWS][MAX_COLS];
int row_count[MAX_ROWS] = {0};
int col_count[MAX_COLS] = {0};
int bingo_card[MAX_ROWS][MAX_COLS];
int bingo_card_row_count[MAX_ROWS] = {0};
int bingo_card_col_count[MAX_COLS] = {0};
int row_index, col_index;

// Function to generate a random number
int random_number(int min, int max) {
  return (rand() % (max - min + 1)) + min;
}

// Function to generate a bingo card
void generate_bingo_card() {
  for (row_index = 0; row_index < MAX_ROWS; row_index++) {
    for (col_index = 0; col_index < MAX_COLS; col_index++) {
      bingo_card[row_index][col_index] = random_number(0, MAX_BINGO_NUMBERS - 1);
    }
  }
}

// Function to check if a number is on the bingo card
int check_bingo_card(int number) {
  for (row_index = 0; row_index < MAX_ROWS; row_index++) {
    for (col_index = 0; col_index < MAX_COLS; col_index++) {
      if (bingo_card[row_index][col_index] == number) {
        return 1;
      }
    }
  }
  return 0;
}

// Function to check if a row or column has a bingo
int check_row_or_column(int row_index, int col_index) {
  if (row_count[row_index] == MAX_COLS || col_count[col_index] == MAX_ROWS) {
    return 1;
  }
  return 0;
}

// Function to check if there is a bingo
int check_bingo() {
  for (row_index = 0; row_index < MAX_ROWS; row_index++) {
    for (col_index = 0; col_index < MAX_COLS; col_index++) {
      if (check_bingo_card(bingo_grid[row_index][col_index])) {
        row_count[row_index]++;
        col_count[col_index]++;
        if (check_row_or_column(row_index, col_index)) {
          return 1;
        }
      }
    }
  }
  return 0;
}

// Main function
int main() {
  srand(time(NULL));
  generate_bingo_card();
  for (row_index = 0; row_index < MAX_ROWS; row_index++) {
    for (col_index = 0; col_index < MAX_COLS; col_index++) {
      bingo_grid[row_index][col_index] = random_number(0, MAX_BINGO_NUMBERS - 1);
    }
  }
  while (1) {
    for (row_index = 0; row_index < MAX_ROWS; row_index++) {
      for (col_index = 0; col_index < MAX_COLS; col_index++) {
        if (check_bingo_card(bingo_grid[row_index][col_index])) {
          bingo_card_row_count[row_index]++;
          bingo_card_col_count[col_index]++;
          if (check_row_or_column(row_index, col_index)) {
            printf("BINGO!\n");
            return 0;
          }
        }
      }
    }
  }
  return 0;
}