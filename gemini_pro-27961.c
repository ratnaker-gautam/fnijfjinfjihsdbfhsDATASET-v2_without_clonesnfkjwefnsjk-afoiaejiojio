//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5

int main() {
  // Set up the random number generator
  srand(time(NULL));

  // Create the bingo board
  int bingo_board[BINGO_SIZE][BINGO_SIZE];
  for (int i = 0; i < BINGO_SIZE; i++) {
    for (int j = 0; j < BINGO_SIZE; j++) {
      bingo_board[i][j] = rand() % 100 + 1;
    }
  }

  // Print the bingo board
  printf("The bingo board is:\n");
  for (int i = 0; i < BINGO_SIZE; i++) {
    for (int j = 0; j < BINGO_SIZE; j++) {
      printf("%3d ", bingo_board[i][j]);
    }
    printf("\n");
  }

  // Get the numbers to be called
  int numbers[100];
  for (int i = 0; i < 100; i++) {
    numbers[i] = rand() % 100 + 1;
  }

  // Play the bingo game
  int bingo = 0;
  int called_numbers[BINGO_SIZE * BINGO_SIZE];
  int called_numbers_index = 0;
  for (int i = 0; i < 100; i++) {
    // Check if the number has already been called
    int found = 0;
    for (int j = 0; j < called_numbers_index; j++) {
      if (numbers[i] == called_numbers[j]) {
        found = 1;
        break;
      }
    }

    // If the number has not been called, add it to the list of called numbers
    if (!found) {
      called_numbers[called_numbers_index++] = numbers[i];

      // Check if the number is on the bingo board
      for (int j = 0; j < BINGO_SIZE; j++) {
        for (int k = 0; k < BINGO_SIZE; k++) {
          if (numbers[i] == bingo_board[j][k]) {
            bingo_board[j][k] = 0;

            // Check if there is a bingo
            int bingo_row = 1;
            int bingo_col = 1;
            int bingo_diag = 1;
            int bingo_diag2 = 1;
            for (int l = 0; l < BINGO_SIZE; l++) {
              bingo_row &= (bingo_board[j][l] == 0);
              bingo_col &= (bingo_board[l][k] == 0);
              bingo_diag &= (bingo_board[l][l] == 0);
              bingo_diag2 &= (bingo_board[l][BINGO_SIZE - 1 - l] == 0);
            }
            if (bingo_row || bingo_col || bingo_diag || bingo_diag2) {
              bingo = 1;
              break;
            }
          }
        }
      }
    }

    // Print the list of called numbers
    printf("The called numbers are:\n");
    for (int j = 0; j < called_numbers_index; j++) {
      printf("%3d ", called_numbers[j]);
    }
    printf("\n");

    // Check if there is a bingo
    if (bingo) {
      printf("Bingo!\n");
      break;
    }
  }

  // Print the final bingo board
  printf("The final bingo board is:\n");
  for (int i = 0; i < BINGO_SIZE; i++) {
    for (int j = 0; j < BINGO_SIZE; j++) {
      printf("%3d ", bingo_board[i][j]);
    }
    printf("\n");
  }

  return 0;
}