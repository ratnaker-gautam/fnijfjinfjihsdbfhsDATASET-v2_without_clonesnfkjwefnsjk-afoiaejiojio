//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_ROWS 5
#define BINGO_COLS 5

// Function to initialize the bingo card with random numbers
void initialize_card(int card[BINGO_ROWS][BINGO_COLS]) {
  int i, j;

  for (i = 0; i < BINGO_ROWS; i++) {
    for (j = 0; j < BINGO_COLS; j++) {
      card[i][j] = rand() % 100 + 1;
    }
  }
}

// Function to print the bingo card
void print_card(int card[BINGO_ROWS][BINGO_COLS]) {
  int i, j;

  for (i = 0; i < BINGO_ROWS; i++) {
    for (j = 0; j < BINGO_COLS; j++) {
      printf("%d  ", card[i][j]);
    }
    printf("\n");
  }
}

// Function to check if the number is present in the bingo card
int check_number(int card[BINGO_ROWS][BINGO_COLS], int number) {
  int i, j;

  for (i = 0; i < BINGO_ROWS; i++) {
    for (j = 0; j < BINGO_COLS; j++) {
      if (card[i][j] == number) {
        return 1;
      }
    }
  }

  return 0;
}

// Function to mark the number in the bingo card
void mark_number(int card[BINGO_ROWS][BINGO_COLS], int number) {
  int i, j;

  for (i = 0; i < BINGO_ROWS; i++) {
    for (j = 0; j < BINGO_COLS; j++) {
      if (card[i][j] == number) {
        card[i][j] = -1;
      }
    }
  }
}

// Function to check if the bingo card has won
int check_win(int card[BINGO_ROWS][BINGO_COLS]) {
  int i, j;
  int count_row, count_col, count_diag1, count_diag2;

  // Check rows
  for (i = 0; i < BINGO_ROWS; i++) {
    count_row = 0;
    for (j = 0; j < BINGO_COLS; j++) {
      if (card[i][j] == -1) {
        count_row++;
      }
    }
    if (count_row == BINGO_ROWS) {
      return 1;
    }
  }

  // Check columns
  for (i = 0; i < BINGO_COLS; i++) {
    count_col = 0;
    for (j = 0; j < BINGO_ROWS; j++) {
      if (card[j][i] == -1) {
        count_col++;
      }
    }
    if (count_col == BINGO_COLS) {
      return 1;
    }
  }

  // Check diagonals
  count_diag1 = 0;
  count_diag2 = 0;
  for (i = 0; i < BINGO_ROWS; i++) {
    if (card[i][i] == -1) {
      count_diag1++;
    }
    if (card[i][BINGO_ROWS - i - 1] == -1) {
      count_diag2++;
    }
  }
  if (count_diag1 == BINGO_ROWS || count_diag2 == BINGO_ROWS) {
    return 1;
  }

  return 0;
}

// Function to play the bingo game
void play_bingo(int card[BINGO_ROWS][BINGO_COLS]) {
  int number;

  printf("Let's play bingo!\n");
  printf("Here is your bingo card:\n");
  print_card(card);

  while (1) {
    printf("Enter a number between 1 and 100: ");
    scanf("%d", &number);

    if (check_number(card, number)) {
      printf("You got a number!\n");
      mark_number(card, number);
      print_card(card);

      if (check_win(card)) {
        printf("Congratulations! You won!\n");
        break;
      }
    } else {
      printf("Sorry, that number is not on your card.\n");
    }
  }
}

int main() {
  int card[BINGO_ROWS][BINGO_COLS];

  srand(time(NULL));
  initialize_card(card);
  play_bingo(card);

  return 0;
}