//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TRUE 1
#define FALSE 0

int main() {
  // Initialize variables
  int testDuration = 60;  // Test duration in seconds
  int numWords = 100;    // Number of words in the test
  int numChars = 0;       // Number of characters typed by the user
  int numErrors = 0;      // Number of errors made by the user
  int startTime = 0;      // Start time of the test
  int endTime = 0;        // End time of the test
  float wpm = 0.0;        // Words per minute

  // Generate random words
  char words[numWords][20];
  for (int i = 0; i < numWords; i++) {
    for (int j = 0; j < 20; j++) {
      words[i][j] = (rand() % 26) + 'a';
    }
  }

  // Print instructions
  printf("Typing Speed Test\n");
  printf("Instructions:\n");
  printf("  1. Start typing when the countdown begins.\n");
  printf("  2. Type the words exactly as they appear on the screen.\n");
  printf("  3. Press Enter when you have finished typing all the words.\n");

  // Get user input
  printf("\nPress Enter to start the test: ");
  getchar();

  // Start the timer
  startTime = time(NULL);

  // Run the test
  int i = 0;
  while (i < numWords && (endTime - startTime) < testDuration) {
    // Print the word
    printf("%s  ", words[i]);

    // Get the user's input
    char input[20];
    scanf("%s", input);

    // Check for errors
    int error = FALSE;
    for (int j = 0; j < 20; j++) {
      if (input[j] != words[i][j]) {
        error = TRUE;
        break;
      }
    }

    // Update the number of errors
    if (error) {
      numErrors++;
    } else {
      numChars += strlen(words[i]);
    }

    // Update the word count
    i++;

    // Update the end time
    endTime = time(NULL);
  }

  // Calculate the words per minute
  wpm = (float)numChars / 5 / ((endTime - startTime) / 60.0);

  // Print the results
  printf("\nTest Results:\n");
  printf("  Total Words: %d\n", numWords);
  printf("  Total Characters: %d\n", numChars);
  printf("  Total Errors: %d\n", numErrors);
  printf("  Words Per Minute: %.2f\n", wpm);

  return 0;
}