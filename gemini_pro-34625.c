//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// The star-crossed lovers
const char *romeo = "Romeo";
const char *juliet = "Juliet";

// The bingo card
int card[5][5];

// The bingo numbers
int numbers[75];

// The bingo caller
void call_number() {
  // Pick a random number
  int number = rand() % 75;

  // Print the number
  printf("%d\n", number);

  // Mark the number on the card
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (card[i][j] == number) {
        card[i][j] = -1;
      }
    }
  }
}

// Check if Romeo has won
bool romeo_has_won() {
  // Check the rows
  for (int i = 0; i < 5; i++) {
    bool row_won = true;
    for (int j = 0; j < 5; j++) {
      if (card[i][j] != -1) {
        row_won = false;
      }
    }
    if (row_won) {
      return true;
    }
  }

  // Check the columns
  for (int j = 0; j < 5; j++) {
    bool column_won = true;
    for (int i = 0; i < 5; i++) {
      if (card[i][j] != -1) {
        column_won = false;
      }
    }
    if (column_won) {
      return true;
    }
  }

  // Check the diagonals
  bool diagonal_won = true;
  for (int i = 0; i < 5; i++) {
    if (card[i][i] != -1) {
      diagonal_won = false;
    }
  }
  if (diagonal_won) {
    return true;
  }

  diagonal_won = true;
  for (int i = 0; i < 5; i++) {
    if (card[i][4 - i] != -1) {
      diagonal_won = false;
    }
  }
  if (diagonal_won) {
    return true;
  }

  // Romeo has not won
  return false;
}

// Check if Juliet has won
bool juliet_has_won() {
  // Check the rows
  for (int i = 0; i < 5; i++) {
    bool row_won = true;
    for (int j = 0; j < 5; j++) {
      if (card[i][j] != -1) {
        row_won = false;
      }
    }
    if (row_won) {
      return true;
    }
  }

  // Check the columns
  for (int j = 0; j < 5; j++) {
    bool column_won = true;
    for (int i = 0; i < 5; i++) {
      if (card[i][j] != -1) {
        column_won = false;
      }
    }
    if (column_won) {
      return true;
    }
  }

  // Check the diagonals
  bool diagonal_won = true;
  for (int i = 0; i < 5; i++) {
    if (card[i][i] != -1) {
      diagonal_won = false;
    }
  }
  if (diagonal_won) {
    return true;
  }

  diagonal_won = true;
  for (int i = 0; i < 5; i++) {
    if (card[i][4 - i] != -1) {
      diagonal_won = false;
    }
  }
  if (diagonal_won) {
    return true;
  }

  // Juliet has not won
  return false;
}

// Play the game
void play_game() {
  // Initialize the card
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      card[i][j] = 0;
    }
  }

  // Initialize the numbers
  for (int i = 0; i < 75; i++) {
    numbers[i] = i + 1;
  }

  // Shuffle the numbers
  for (int i = 0; i < 75; i++) {
    int r = rand() % 75;
    int tmp = numbers[i];
    numbers[i] = numbers[r];
    numbers[r] = tmp;
  }

  // Call the numbers
  while (!romeo_has_won() && !juliet_has_won()) {
    call_number();
  }

  // Print the winning message
  if (romeo_has_won()) {
    printf("%s wins!\n", romeo);
  } else {
    printf("%s wins!\n", juliet);
  }
}

int main() {
  // Set the random seed
  srand(time(NULL));

  // Play the game
  play_game();

  return 0;
}