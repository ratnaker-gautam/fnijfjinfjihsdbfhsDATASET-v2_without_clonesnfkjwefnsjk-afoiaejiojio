//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: surrealist
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100
#define MAX_LEN 100

int main() {
  // Initialize variables
  char words[MAX_WORDS][MAX_LEN];
  int num_words;
  int i, j;
  char input[MAX_LEN];
  int errors = 0;
  int start_time, end_time;
  float speed;

  // Load the dictionary
  FILE *file = fopen("words.txt", "r");
  if (file == NULL) {
    printf("Error opening file.\n");
    return 1;
  }
  num_words = 0;
  while (fgets(words[num_words], MAX_LEN, file) != NULL) {
    num_words++;
  }
  fclose(file);

  // Get the current time
  start_time = time(NULL);

  // Start the typing test
  printf("Start typing!\n");
  for (i = 0; i < num_words; i++) {
    // Print the word
    printf("%s ", words[i]);

    // Get the input
    scanf("%s", input);

    // Check for errors
    if (strcmp(input, words[i]) != 0) {
      errors++;
    }
  }

  // Get the current time
  end_time = time(NULL);

  // Calculate the typing speed
  speed = (float)(num_words - errors) / (float)(end_time - start_time) * 60;

  // Print the results
  printf("Your typing speed is %.2f words per minute.\n", speed);
  if (errors > 0) {
    printf("You made %d errors.\n", errors);
  }

  return 0;
}