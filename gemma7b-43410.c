//Gemma-7B DATASET v1.0 Category: Typing Speed Test ; Style: sophisticated
#include <stdio.h>
#include <time.h>

#define MAX_WORDS 100
#define WORDS_PER_LINE 20

int main() {

  char words[MAX_WORDS][WORDS_PER_LINE];
  int i, j, k, score = 0, time_start, time_end;

  // Allocate memory for words
  for (i = 0; i < MAX_WORDS; i++) {
    for (j = 0; j < WORDS_PER_LINE; j++) {
      words[i][j] = '\0';
    }
  }

  // Generate random words
  for (i = 0; i < MAX_WORDS; i++) {
    for (j = 0; j < WORDS_PER_LINE; j++) {
      words[i][j] = (char)rand() % 26 + 'a';
    }
  }

  // Start the timer
  time_start = clock();

  // Challenge the user to type the words as quickly as possible
  printf("Type the following words as quickly as possible:\n");
  for (k = 0; k < MAX_WORDS; k++) {
    for (i = 0; i < WORDS_PER_LINE; i++) {
      printf("%s ", words[k][i]);
    }
    printf("\n");
  }

  // Stop the timer
  time_end = clock();

  // Calculate the time taken
  int time_taken = time_end - time_start;

  // Calculate the score
  score = (WORDS_PER_LINE * MAX_WORDS) - time_taken;

  // Display the score
  printf("Your score: %d\n", score);

  return 0;
}