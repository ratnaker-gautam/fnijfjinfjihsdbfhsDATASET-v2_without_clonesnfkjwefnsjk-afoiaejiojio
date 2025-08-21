//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
  // Get ready for the most exhilarating typing speed test of your life!

  // Initialize the timer, text, and user input
  clock_t start, end;
  char text[1000], input[1000];
  int i;

  // Display the instructions and get the user's input
  printf("Get your fingers ready, because the typing speed test is about to begin!\n");
  printf("Type the following text as accurately and quickly as you can:\n\n");

  // Generate a random text of 1000 characters
  for (i = 0; i < 1000; i++) {
    text[i] = (rand() % 26) + 'a';
  }

  printf("%s\n", text);
  printf("\nPress Enter to start the test!\n");
  getchar();

  // Start the timer
  start = clock();

  // Get the user's input
  printf("Type the text you see above:\n");
  scanf("%s", input);

  // Stop the timer
  end = clock();

  // Calculate the time taken and the number of errors
  double time_taken = (double)(end - start) / CLOCKS_PER_SEC;
  int errors = 0;
  for (i = 0; i < 1000; i++) {
    if (text[i] != input[i])
      errors++;
  }

  // Display the results
  printf("\nYour typing speed is: %.2f words per minute\n", 
         (1000 / 5) / time_taken);
  printf("You made %d errors\n", errors);

  // Congratulations!
  printf("\nCongratulations on completing the typing speed test! Keep practicing and you'll be a typing ninja in no time!\n");

  return 0;
}