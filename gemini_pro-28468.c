//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a word
#define MAX_WORD_LENGTH 100

// Define the maximum number of words in a file
#define MAX_WORDS 10000

// Define the structure of a word
typedef struct {
  char word[MAX_WORD_LENGTH];
  int count;
} Word;

// Initialize the word count tool
void init_word_count_tool(Word *words) {
  for (int i = 0; i < MAX_WORDS; i++) {
    words[i].count = 0;
  }
}

// Insert a word into the word count tool
void insert_word(Word *words, char *word) {
  // Check if the word is already in the word count tool
  for (int i = 0; i < MAX_WORDS; i++) {
    if (strcmp(words[i].word, word) == 0) {
      words[i].count++;
      return;
    }
  }

  // If the word is not in the word count tool, insert it
  for (int i = 0; i < MAX_WORDS; i++) {
    if (words[i].count == 0) {
      strcpy(words[i].word, word);
      words[i].count = 1;
      return;
    }
  }
}

// Print the word count tool
void print_word_count_tool(Word *words) {
  for (int i = 0; i < MAX_WORDS; i++) {
    if (words[i].count > 0) {
      printf("%s: %d\n", words[i].word, words[i].count);
    }
  }
}

// Free the memory allocated by the word count tool
void free_word_count_tool(Word *words) {
  // No memory is allocated by the word count tool, so this function does nothing
}

// Main function
int main() {
  // Initialize the word count tool
  Word words[MAX_WORDS];
  init_word_count_tool(words);

  // Read the input file
  FILE *file = fopen("input.txt", "r");
  if (file == NULL) {
    printf("Error opening input file.\n");
    return EXIT_FAILURE;
  }

  // Read the words from the input file
  char word[MAX_WORD_LENGTH];
  while (fscanf(file, "%s", word) != EOF) {
    // Insert the word into the word count tool
    insert_word(words, word);
  }

  // Close the input file
  fclose(file);

  // Print the word count tool
  print_word_count_tool(words);

  // Free the memory allocated by the word count tool
  free_word_count_tool(words);

  return EXIT_SUCCESS;
}