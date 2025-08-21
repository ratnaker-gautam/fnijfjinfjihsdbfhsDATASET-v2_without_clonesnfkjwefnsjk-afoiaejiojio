//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// BINGO card constants
#define CARD_SIZE 5
#define ROW_COUNT 5
#define COL_COUNT 5

// Bingo board and generated numbers
int board[CARD_SIZE][CARD_SIZE];
int generated_numbers[75];

// Function prototypes
void initialize_board(int board[][CARD_SIZE]);
void print_board(int board[][CARD_SIZE]);
void generate_numbers(int numbers[]);
void check_board(int board[][CARD_SIZE], int number);
int is_bingo(int board[][CARD_SIZE]);

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the bingo board
  initialize_board(board);

  // Print the initial bingo board
  printf("Welcome to Bingo! Here's your initial board:\n");
  print_board(board);

  // Generate 75 unique random numbers
  generate_numbers(generated_numbers);

  // Start the game loop
  int number_index = 0;
  while (number_index < 75) {
    int number = generated_numbers[number_index];

    // Check if the number is on the board
    check_board(board, number);

    // Check if there's a bingo
    if (is_bingo(board)) {
      // Bingo!
      printf("BINGO! You win!\n");
      break;
    }

    // Print the generated number and the updated board
    printf("Generated number: %d\n", number);
    print_board(board);

    // Increment the number index
    number_index++;
  }

  // If there's no bingo after 75 numbers, it's a tie
  if (number_index == 75) {
    printf("It's a tie! Better luck next time!\n");
  }

  return 0;
}

// Initialize the bingo board with random numbers
void initialize_board(int board[][CARD_SIZE]) {
  for (int i = 0; i < ROW_COUNT; i++) {
    for (int j = 0; j < COL_COUNT; j++) {
      board[i][j] = rand() % 75 + 1;
    }
  }
}

// Print the bingo board
void print_board(int board[][CARD_SIZE]) {
  for (int i = 0; i < ROW_COUNT; i++) {
    for (int j = 0; j < COL_COUNT; j++) {
      printf("%2d ", board[i][j]);
    }
    printf("\n");
  }
}

// Generate 75 unique random numbers
void generate_numbers(int numbers[]) {
  int i = 0;
  while (i < 75) {
    int number = rand() % 75 + 1;
    if (!contains(numbers, number, i)) {
      numbers[i++] = number;
    }
  }
}

// Check if the given number is on the board
void check_board(int board[][CARD_SIZE], int number) {
  for (int i = 0; i < ROW_COUNT; i++) {
    for (int j = 0; j < COL_COUNT; j++) {
      if (board[i][j] == number) {
        board[i][j] = -1;
        return;
      }
    }
  }
}

// Check if there's a bingo
int is_bingo(int board[][CARD_SIZE]) {
  // Check rows
  for (int i = 0; i < ROW_COUNT; i++) {
    int count = 0;
    for (int j = 0; j < COL_COUNT; j++) {
      if (board[i][j] == -1) {
        count++;
      }
    }
    if (count == COL_COUNT) {
      return 1;
    }
  }

  // Check columns
  for (int i = 0; i < COL_COUNT; i++) {
    int count = 0;
    for (int j = 0; j < ROW_COUNT; j++) {
      if (board[j][i] == -1) {
        count++;
      }
    }
    if (count == ROW_COUNT) {
      return 1;
    }
  }

  // Check diagonals
  int count1 = 0, count2 = 0;
  for (int i = 0; i < ROW_COUNT; i++) {
    if (board[i][i] == -1) {
      count1++;
    }
    if (board[i][ROW_COUNT - i - 1] == -1) {
      count2++;
    }
  }
  if (count1 == ROW_COUNT || count2 == ROW_COUNT) {
    return 1;
  }

  // No bingo yet
  return 0;
}

// Utility function to check if an array contains a given number
int contains(int arr[], int number, int size) {
  for (int i = 0; i < size; i++) {
    if (arr[i] == number) {
      return 1;
    }
  }
  return 0;
}