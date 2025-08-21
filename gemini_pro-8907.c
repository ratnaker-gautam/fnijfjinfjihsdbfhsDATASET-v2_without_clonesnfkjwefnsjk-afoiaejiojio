//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

// Declare the dictionary
char* dictionary[MAX_WORDS];

// Load the dictionary from a file
void load_dictionary(char* filename) {
  FILE* file = fopen(filename, "r");
  if (file == NULL) {
    fprintf(stderr, "Error opening dictionary file\n");
    exit(1);
  }

  int i = 0;
  char line[MAX_WORD_LENGTH];
  while (fgets(line, MAX_WORD_LENGTH, file) != NULL) {
    line[strcspn(line, "\n")] = 0; // Remove newline character
    dictionary[i] = strdup(line);
    i++;
  }

  fclose(file);
}

// Check if a word is in the dictionary
int is_in_dictionary(char* word) {
  for (int i = 0; i < MAX_WORDS; i++) {
    if (strcmp(word, dictionary[i]) == 0) {
      return 1;
    }
  }

  return 0;
}

// Check the spelling of a word
void check_spelling(char* word) {
  if (is_in_dictionary(word)) {
    printf("%s is spelled correctly.\n", word);
  } else {
    printf("%s is not spelled correctly.\n", word);
  }
}

// Get a word from the user
char* get_word() {
  char* word = malloc(MAX_WORD_LENGTH);
  printf("Enter a word: ");
  scanf("%s", word);
  return word;
}

// Free the memory allocated for the dictionary
void free_dictionary() {
  for (int i = 0; i < MAX_WORDS; i++) {
    free(dictionary[i]);
  }
}

// Main function
int main() {
  // Load the dictionary
  load_dictionary("dictionary.txt");

  // Get a word from the user
  char* word = get_word();

  // Check the spelling of the word
  check_spelling(word);

  // Free the memory allocated for the word
  free(word);

  // Free the memory allocated for the dictionary
  free_dictionary();

  return 0;
}