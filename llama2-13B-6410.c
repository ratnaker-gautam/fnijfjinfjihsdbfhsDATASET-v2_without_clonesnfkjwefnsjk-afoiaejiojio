//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: retro
#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX_WORD_COUNT 100

int main() {
  char words[MAX_WORD_COUNT][50];  // Array to store words
  int i, j, word_count = 0;        // Loop counters
  clock_t start, end;              // Time measurement

  // Retro-style splash screen
  printf("Welcome to the C Word Count Tool v1.0\n");
  printf("Please enter a text to count words: ");

  // Read input text
  fgets(words[0], 50, stdin);

  // Count words
  for (i = 0; i < MAX_WORD_COUNT; i++) {
    words[i][0] = '\0';
  }
  for (j = 0; j < strlen(words[0]); j++) {
    if (isalpha(words[0][j])) {
      words[word_count][0] = words[0][j];
      words[word_count][1] = '\0';
      word_count++;
    }
  }

  // Retro-style progress bar
  for (i = 0; i < word_count; i++) {
    printf(".");
  }
  printf("\n");

  // Time measurement
  start = clock();
  for (i = 0; i < word_count; i++) {
    words[i][0] = '\0';
  }
  end = clock();

  // Print results
  printf("Word count: %d\n", word_count);
  printf("Time taken: %fs\n", (double)(end - start) / CLOCKS_PER_SEC);

  // Retro-style farewell message
  printf("Thanks for using the C Word Count Tool v1.0\n");
  printf("Have a groovy day! ");

  return 0;
}