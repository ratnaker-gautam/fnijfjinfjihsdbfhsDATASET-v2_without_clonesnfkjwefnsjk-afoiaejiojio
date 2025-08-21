//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

enum {
  PAIR_COUNT = 10,
  PAIR_LENGTH = 3,
  MAX_PAIRS = PAIR_COUNT * PAIR_LENGTH,
};

char *pairs[] = {
  "ABC", "DEF", "GHI", "JKL", "MNO",
  "PQR", "STU", "VWX", "YZ0", "123",
};

bool matches(char *a, char *b) {
  for (int i = 0; i < PAIR_LENGTH; i++) {
    if (a[i] != b[i]) {
      return false;
    }
  }
  return true;
}

int main() {
  srand(time(NULL));
  char *board[MAX_PAIRS];
  char *guesses[MAX_PAIRS];

  // Initialize the board with randomized pairs
  for (int i = 0; i < MAX_PAIRS; i++) {
    int pair_index = rand() % PAIR_COUNT;
    board[i] = pairs[pair_index];
  }

  // Initialize guesses with nulls
  for (int i = 0; i < MAX_PAIRS; i++) {
    guesses[i] = NULL;
  }

  // Game loop
  int guesses_made = 0;
  while (true) {
    // Prompt the user for input
    printf("Enter two positions (e.g. 1 5): ");
    int pos1, pos2;
    scanf("%d %d", &pos1, &pos2);

    // Decrement positions to account for zero-based indexing
    pos1--;
    pos2--;

    // Check if the positions are valid
    if (pos1 < 0 || pos1 >= MAX_PAIRS ||
        pos2 < 0 || pos2 >= MAX_PAIRS) {
      printf("Invalid input. Please enter two positions between 1 and %d.\n", MAX_PAIRS);
      continue;
    }

    // Check if the positions have already been guessed
    if (guesses[pos1] != NULL || guesses[pos2] != NULL) {
      printf("Those positions have already been guessed.\n");
      continue;
    }

    // Reveal the cards
    guesses[pos1] = board[pos1];
    guesses[pos2] = board[pos2];

    // Check if the cards match
    if (matches(guesses[pos1], guesses[pos2])) {
      printf("Match!\n");
      guesses_made += 2;

      // Check if the game is over
      if (guesses_made == MAX_PAIRS) {
        printf("You win!\n");
        break;
      }
    } else {
      printf("No match.\n");
    }
  }

  return 0;
}