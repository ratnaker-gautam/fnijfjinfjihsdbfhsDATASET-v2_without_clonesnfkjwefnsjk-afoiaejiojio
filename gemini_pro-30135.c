//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SIZE 5
#define MIN_NUMBER 1
#define MAX_NUMBER 99
#define MAX_NUMBER_DRAWN 15

typedef struct {
  int number;
  int drawn;
} number_t;

typedef struct {
  number_t numbers[MAX_SIZE][MAX_SIZE];
  int drawn_numbers[MAX_NUMBER_DRAWN];
  int drawn_count;
  int winner;
} board_t;

int compare_numbers(const void *a, const void *b) {
  number_t *n1 = (number_t *)a;
  number_t *n2 = (number_t *)b;

  return n1->number - n2->number;
}

void print_board(board_t *board) {
  for (int i = 0; i < MAX_SIZE; i++) {
    for (int j = 0; j < MAX_SIZE; j++) {
      printf("%02d ", board->numbers[i][j].number);
    }
    printf("\n");
  }
}

int check_for_winner(board_t *board) {
  // Check rows
  for (int i = 0; i < MAX_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < MAX_SIZE; j++) {
      count += board->numbers[i][j].drawn;
    }
    if (count == MAX_SIZE) {
      return 1;
    }
  }

  // Check columns
  for (int i = 0; i < MAX_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < MAX_SIZE; j++) {
      count += board->numbers[j][i].drawn;
    }
    if (count == MAX_SIZE) {
      return 1;
    }
  }

  // Check diagonals
  int count = 0;
  for (int i = 0; i < MAX_SIZE; i++) {
    count += board->numbers[i][i].drawn;
  }
  if (count == MAX_SIZE) {
    return 1;
  }

  count = 0;
  for (int i = 0; i < MAX_SIZE; i++) {
    count += board->numbers[i][MAX_SIZE - 1 - i].drawn;
  }
  if (count == MAX_SIZE) {
    return 1;
  }

  return 0;
}

int main() {
  srand(time(NULL));

  board_t board;
  memset(&board, 0, sizeof(board_t));

  // Initialize the board with random numbers
  for (int i = 0; i < MAX_SIZE; i++) {
    for (int j = 0; j < MAX_SIZE; j++) {
      int number;
      do {
        number = rand() % (MAX_NUMBER - MIN_NUMBER + 1) + MIN_NUMBER;
      } while (board.numbers[i][j].number == number);
      board.numbers[i][j].number = number;
    }
  }

  // Sort the numbers in each row
  for (int i = 0; i < MAX_SIZE; i++) {
    qsort(board.numbers[i], MAX_SIZE, sizeof(number_t), compare_numbers);
  }

  // Print the board
  printf("Your board:\n");
  print_board(&board);

  // Draw numbers until there is a winner
  while (board.winner == 0) {
    // Draw a random number
    int number;
    do {
      number = rand() % (MAX_NUMBER - MIN_NUMBER + 1) + MIN_NUMBER;
    } while (board.drawn_numbers[number] == 1);
    board.drawn_numbers[number] = 1;
    board.drawn_count++;

    // Check if the drawn number is on the board
    for (int i = 0; i < MAX_SIZE; i++) {
      for (int j = 0; j < MAX_SIZE; j++) {
        if (board.numbers[i][j].number == number) {
          board.numbers[i][j].drawn = 1;
        }
      }
    }

    // Check for a winner
    board.winner = check_for_winner(&board);
  }

  // Print the winning board
  printf("Winning board:\n");
  print_board(&board);

  // Print the number of draws it took to get a winner
  printf("It took %d draws to get a winner.\n", board.drawn_count);

  return 0;
}