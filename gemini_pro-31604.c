//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_WORDS 100

typedef struct word {
  char* word;
  int length;
} word_t;

word_t words[NUM_WORDS];

void init_words() {
  FILE* file = fopen("words.txt", "r");
  if (file == NULL) {
    perror("Error opening words.txt");
    exit(EXIT_FAILURE);
  }
  int i = 0;
  char line[100];
  while (fgets(line, sizeof(line), file)) {
    words[i].word = strdup(line);
    words[i].length = strlen(line) - 1;  // Remove newline character
    i++;
  }
  fclose(file);
}

void free_words() {
  for (int i = 0; i < NUM_WORDS; i++) {
    free(words[i].word);
  }
}

int main() {
  init_words();

  // Display instructions
  printf("Welcome to the Cyberpunk Typing Speed Test.\n");
  printf("Rules:\n");
  printf("  1. You have 60 seconds to type as many words as possible.\n");
  printf("  2. Each word you type correctly will give you one point.\n");
  printf("  3. Your score will be displayed at the end of the test.\n");

  // Get start time
  clock_t start = clock();

  // Generate a random word
  int word_index = rand() % NUM_WORDS;
  word_t word = words[word_index];

  // Display the word
  printf("\n%s\n", word.word);

  // Get user input
  char input[100];
  scanf("%s", input);

  // Check if the input is correct
  if (strcmp(input, word.word) == 0) {
    printf("Correct!\n");
  } else {
    printf("Incorrect.\n");
  }

  // Get end time
  clock_t end = clock();

  // Calculate the time taken
  double time_taken = (double)(end - start) / CLOCKS_PER_SEC;

  // Calculate the score
  int score = word.length / time_taken;

  // Display the score
  printf("\nYour score is %d.\n", score);

  free_words();

  return 0;
}