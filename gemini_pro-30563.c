//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define NUM_ROWS 5
#define NUM_COLS 5
#define WIN_NUMBERS 5

// Function prototypes
void initializeBoard(int board[NUM_ROWS][NUM_COLS]);
void printBoard(int board[NUM_ROWS][NUM_COLS]);
void generateNumbers(int numbers[WIN_NUMBERS]);
void checkBoard(int board[NUM_ROWS][NUM_COLS], int numbers[WIN_NUMBERS]);

// Main function
int main() {

  // Seed the random number generator
  srand(time(NULL));

  // Initialize the game board
  int board[NUM_ROWS][NUM_COLS];
  initializeBoard(board);

  // Print the game board
  printf("Welcome to Bingo! Here's your board:\n");
  printBoard(board);

  // Generate the winning numbers
  int numbers[WIN_NUMBERS];
  generateNumbers(numbers);

  // Check the game board for a win
  checkBoard(board, numbers);

  return 0;
}

// Function to initialize the game board
void initializeBoard(int board[NUM_ROWS][NUM_COLS]) {
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      board[i][j] = 0;
    }
  }
}

// Function to print the game board
void printBoard(int board[NUM_ROWS][NUM_COLS]) {
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }
}

// Function to generate the winning numbers
void generateNumbers(int numbers[WIN_NUMBERS]) {
  for (int i = 0; i < WIN_NUMBERS; i++) {
    numbers[i] = rand() % (NUM_ROWS * NUM_COLS) + 1;
  }
}

// Function to check the game board for a win
void checkBoard(int board[NUM_ROWS][NUM_COLS], int numbers[WIN_NUMBERS]) {
  // Check for a horizontal win
  for (int i = 0; i < NUM_ROWS; i++) {
    int count = 0;
    for (int j = 0; j < NUM_COLS; j++) {
      if (board[i][j] == numbers[j]) {
        count++;
      }
    }
    if (count == WIN_NUMBERS) {
      printf("You win! Horizontal bingo!\n");
      return;
    }
  }

  // Check for a vertical win
  for (int i = 0; i < NUM_ROWS; i++) {
    int count = 0;
    for (int j = 0; j < NUM_COLS; j++) {
      if (board[j][i] == numbers[j]) {
        count++;
      }
    }
    if (count == WIN_NUMBERS) {
      printf("You win! Vertical bingo!\n");
      return;
    }
  }

  // Check for a diagonal win
  int count = 0;
  for (int i = 0; i < NUM_ROWS; i++) {
    if (board[i][i] == numbers[i]) {
      count++;
    }
  }
  if (count == WIN_NUMBERS) {
    printf("You win! Diagonal bingo!\n");
    return;
  }

  // Check for a reverse diagonal win
  count = 0;
  for (int i = 0; i < NUM_ROWS; i++) {
    if (board[i][NUM_ROWS - 1 - i] == numbers[i]) {
      count++;
    }
  }
  if (count == WIN_NUMBERS) {
    printf("You win! Reverse diagonal bingo!\n");
    return;
  }

  // No win yet
  printf("No win yet. Keep playing!\n");
}