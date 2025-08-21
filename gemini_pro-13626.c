//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create a 5x5 bingo card
  int card[5][5];
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      card[i][j] = 0;
    }
  }

  // Generate random numbers for the bingo card
  for (int i = 0; i < 25; i++) {
    int num = rand() % 75 + 1;
    int row = rand() % 5;
    int col = rand() % 5;

    // Make sure the number is not already on the card
    while (card[row][col] != 0) {
      row = rand() % 5;
      col = rand() % 5;
    }

    // Place the number on the card
    card[row][col] = num;
  }

  // Print the bingo card
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      printf("%2d ", card[i][j]);
    }
    printf("\n");
  }

  // Play the bingo game
  int num;
  while (1) {
    // Get a random number
    num = rand() % 75 + 1;

    // Check if the number is on the card
    int found = 0;
    for (int i = 0; i < 5; i++) {
      for (int j = 0; j < 5; j++) {
        if (card[i][j] == num) {
          // Mark the number as found
          card[i][j] = -1;
          found = 1;
          break;
        }
      }
      if (found) break;
    }

    // Check if the player has won
    int won = 1;
    for (int i = 0; i < 5; i++) {
      int row_win = 1;
      int col_win = 1;
      for (int j = 0; j < 5; j++) {
        if (card[i][j] != -1) row_win = 0;
        if (card[j][i] != -1) col_win = 0;
      }
      if (row_win || col_win) {
        won = 1;
        break;
      }
    }

    // Print the winning message
    if (won) {
      printf("You won!\n");
      break;
    }
  }

  return 0;
}