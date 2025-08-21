//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random array of words
  char words[MAX_WORDS][MAX_WORD_LENGTH];
  for (int i = 0; i < MAX_WORDS; i++) {
    // Generate a random word length
    int wordLength = rand() % MAX_WORD_LENGTH + 1;

    // Generate a random word
    for (int j = 0; j < wordLength; j++) {
      words[i][j] = 'a' + rand() % 26;
    }
    words[i][wordLength] = '\0';
  }

  // Print the instructions
  printf("Type the following words as quickly and accurately as possible:\n");

  // Start the timer
  clock_t start = clock();

  // Get the user's input
  char input[MAX_WORD_LENGTH];
  int correct = 0;
  for (int i = 0; i < MAX_WORDS; i++) {
    printf("%s ", words[i]);
    scanf("%s", input);

    // Check if the user's input matches the word
    if (strcmp(input, words[i]) == 0) {
      correct++;
    }
  }

  // Stop the timer
  clock_t end = clock();

  // Calculate the typing speed
  double timeElapsed = (double)(end - start) / CLOCKS_PER_SEC;
  double typingSpeed = (double)correct / timeElapsed;

  // Print the results
  printf("\nYour typing speed is: %.2f words per minute\n", typingSpeed * 60);

  return 0;
}