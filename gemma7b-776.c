//Gemma-7B DATASET v1.0 Category: Typing Speed Test ; Style: introspective
#include <stdio.h>
#include <time.h>

#define MAX_WORDS 100

typedef struct Word {
  char word[20];
  int frequency;
} Word;

Word words[MAX_WORDS];

void main() {
  int i, j, k, time_start, time_end, total_time = 0, words_entered = 0;
  char input[20];

  // Initialize words array
  for (i = 0; i < MAX_WORDS; i++) {
    words[i].frequency = 0;
  }

  // Start timer
  time_start = clock();

  // Loop for word entry
  while (words_entered < MAX_WORDS) {
    printf("Enter a word: ");
    scanf("%s", input);

    // Check if word already exists
    for (j = 0; j < words_entered; j++) {
      if (strcmp(words[j].word, input) == 0) {
        words[j].frequency++;
        break;
      }
    }

    // If word does not exist, add it to the array
    if (j == words_entered) {
      strcpy(words[words_entered].word, input);
      words[words_entered].frequency = 1;
      words_entered++;
    }
  }

  // Stop timer
  time_end = clock();

  // Calculate total time
  total_time = time_end - time_start;

  // Print results
  printf("\nTotal time taken: %d seconds", total_time);

  // Print word frequencies
  printf("\nWord frequencies:");
  for (k = 0; k < words_entered; k++) {
    printf("\n%s: %d", words[k].word, words[k].frequency);
  }

  return;
}