//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define NUM_BINGO_NUMBERS 75

int main() {
  // Initialize random number generator
  srand(time(NULL));

  // Create bingo board
  int bingoBoard[BINGO_SIZE][BINGO_SIZE];
  for (int i = 0; i < BINGO_SIZE; i++) {
    for (int j = 0; j < BINGO_SIZE; j++) {
      bingoBoard[i][j] = -1;
    }
  }

  // Generate random bingo numbers
  int bingoNumbers[NUM_BINGO_NUMBERS];
  for (int i = 0; i < NUM_BINGO_NUMBERS; i++) {
    bingoNumbers[i] = i + 1;
  }

  // Shuffle bingo numbers
  for (int i = 0; i < NUM_BINGO_NUMBERS; i++) {
    int j = rand() % NUM_BINGO_NUMBERS;
    int temp = bingoNumbers[i];
    bingoNumbers[i] = bingoNumbers[j];
    bingoNumbers[j] = temp;
  }

  // Fill bingo board with random bingo numbers
  int index = 0;
  for (int i = 0; i < BINGO_SIZE; i++) {
    for (int j = 0; j < BINGO_SIZE; j++) {
      bingoBoard[i][j] = bingoNumbers[index++];
    }
  }

  // Print bingo board
  printf("Bingo Board:\n");
  for (int i = 0; i < BINGO_SIZE; i++) {
    for (int j = 0; j < BINGO_SIZE; j++) {
      printf("%d ", bingoBoard[i][j]);
    }
    printf("\n");
  }

  // Play bingo
  int calledNumbers[NUM_BINGO_NUMBERS];
  for (int i = 0; i < NUM_BINGO_NUMBERS; i++) {
    calledNumbers[i] = -1;
  }

  int winningNumber = -1;
  while (winningNumber == -1) {
    // Get next random number
    int randomNumber = rand() % NUM_BINGO_NUMBERS;
    if (calledNumbers[randomNumber] == -1) {
      calledNumbers[randomNumber] = 1;

      // Check if anyone has won
      for (int i = 0; i < BINGO_SIZE; i++) {
        // Check rows
        int rowBingo = 1;
        for (int j = 0; j < BINGO_SIZE; j++) {
          if (bingoBoard[i][j] != calledNumbers[bingoBoard[i][j] - 1]) {
            rowBingo = 0;
            break;
          }
        }
        if (rowBingo) {
          winningNumber = bingoNumbers[randomNumber];
          break;
        }

        // Check columns
        int columnBingo = 1;
        for (int j = 0; j < BINGO_SIZE; j++) {
          if (bingoBoard[j][i] != calledNumbers[bingoBoard[j][i] - 1]) {
            columnBingo = 0;
            break;
          }
        }
        if (columnBingo) {
          winningNumber = bingoNumbers[randomNumber];
          break;
        }

        // Check diagonals
        int diagonalBingo1 = 1;
        for (int j = 0; j < BINGO_SIZE; j++) {
          if (bingoBoard[j][j] != calledNumbers[bingoBoard[j][j] - 1]) {
            diagonalBingo1 = 0;
            break;
          }
        }
        if (diagonalBingo1) {
          winningNumber = bingoNumbers[randomNumber];
          break;
        }

        int diagonalBingo2 = 1;
        for (int j = 0; j < BINGO_SIZE; j++) {
          if (bingoBoard[j][BINGO_SIZE - j - 1] !=
              calledNumbers[bingoBoard[j][BINGO_SIZE - j - 1] - 1]) {
            diagonalBingo2 = 0;
            break;
          }
        }
        if (diagonalBingo2) {
          winningNumber = bingoNumbers[randomNumber];
          break;
        }
      }
    }
  }

  // Print winning number
  printf("Winning number: %d\n", winningNumber);

  return 0;
}