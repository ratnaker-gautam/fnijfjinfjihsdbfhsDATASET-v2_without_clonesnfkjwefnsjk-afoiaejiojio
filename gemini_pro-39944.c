//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Defines the maximum length of the text to be typed
#define MAX_TEXT_LEN 1000

// Defines the maximum number of seconds allowed for the test
#define MAX_TIME_SEC 60

// Defines the minimum number of characters per second required to pass the test
#define MIN_CPS 20

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random text of length MAX_TEXT_LEN
  char text[MAX_TEXT_LEN + 1];
  for (int i = 0; i < MAX_TEXT_LEN; i++) {
    text[i] = 'a' + rand() % 26;
  }
  text[MAX_TEXT_LEN] = '\0';

  // Print the text to the console
  printf("Type the following text as quickly and accurately as possible:\n\n%s\n\n", text);

  // Start the timer
  time_t start_time = time(NULL);

  // Get the user's input
  char input[MAX_TEXT_LEN + 1];
  scanf("%s", input);

  // Stop the timer
  time_t end_time = time(NULL);

  // Calculate the elapsed time in seconds
  int elapsed_time = end_time - start_time;

  // Calculate the number of characters per second (CPS)
  int cps = strlen(input) / elapsed_time;

  // Print the results
  printf("\nYour typing speed is %d CPS.\n", cps);

  // Check if the user passed the test
  if (cps >= MIN_CPS) {
    printf("Congratulations! You passed the test.\n");
  } else {
    printf("Sorry, you did not pass the test.\n");
  }

  return 0;
}