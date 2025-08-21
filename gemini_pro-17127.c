//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_LEN 100

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a list of random words
  char words[MAX_WORDS][MAX_LEN];
  for (int i = 0; i < MAX_WORDS; i++) {
    // Generate a random length for the word
    int len = rand() % MAX_LEN + 1;

    // Generate a random string of characters
    for (int j = 0; j < len; j++) {
      words[i][j] = 'a' + rand() % 26;
    }

    // Null-terminate the string
    words[i][len] = '\0';
  }

  // Get the current time
  time_t start_time = time(NULL);

  // Start the typing test
  printf("Start typing!\n");
  char input[MAX_LEN];
  int errors = 0;
  int correct = 0;
  int i = 0;
  while (i < MAX_WORDS) {
    // Get the next word
    char *word = words[i];

    // Print the word
    printf("%s ", word);

    // Get the user's input
    scanf("%s", input);

    // Check if the input is correct
    if (strcmp(input, word) == 0) {
      correct++;
    } else {
      errors++;
    }

    // Move on to the next word
    i++;
  }

  // Get the current time
  time_t end_time = time(NULL);

  // Calculate the typing speed
  double time_taken = difftime(end_time, start_time);
  double speed = (double)correct / time_taken;

  // Print the results
  printf("Typing speed: %.2f words per minute\n", speed);
  printf("Errors: %d\n", errors);
  printf("Correct: %d\n", correct);

  return 0;
}