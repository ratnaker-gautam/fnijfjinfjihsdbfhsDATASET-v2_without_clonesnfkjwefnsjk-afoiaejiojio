//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of words to count.
#define MAX_WORDS 10000

// Define the structure of a word.
typedef struct word {
  char *word;
  int count;
} word;

// Function to compare two words.
int compare_words(const void *a, const void *b) {
  const word *wa = (const word *)a;
  const word *wb = (const word *)b;
  return strcmp(wa->word, wb->word);
}

// Function to count the number of words in a string.
int count_words(char *string) {
  // Tokenize the string into words.
  char *token = strtok(string, " ");
  int word_count = 0;
  while (token != NULL) {
    word_count++;
    token = strtok(NULL, " ");
  }
  return word_count;
}

// Function to create a word structure from a string.
word *create_word(char *string) {
  // Allocate memory for the word structure.
  word *word = malloc(sizeof(word));
  if (word == NULL) {
    return NULL;
  }

  // Copy the string into the word structure.
  word->word = strdup(string);
  if (word->word == NULL) {
    free(word);
    return NULL;
  }

  // Initialize the word count to 1.
  word->count = 1;

  // Return the word structure.
  return word;
}

// Function to add a word to a list of words.
void add_word(word **words, int *word_count, word *word) {
  // Reallocate memory for the list of words if necessary.
  if (*word_count >= MAX_WORDS) {
    *words = realloc(*words, sizeof(word) * (*word_count + 1));
    if (*words == NULL) {
      return;
    }
  }

  // Add the word to the list of words.
  (*words)[*word_count] = *word;
  (*word_count)++;
}

// Function to print the list of words.
void print_words(word *words, int word_count) {
  // Sort the list of words.
  qsort(words, word_count, sizeof(word), compare_words);

  // Print the list of words.
  for (int i = 0; i < word_count; i++) {
    printf("%s: %d\n", words[i].word, words[i].count);
  }
}

// Function to free the memory allocated for the list of words.
void free_words(word *words, int word_count) {
  // Free the memory allocated for each word.
  for (int i = 0; i < word_count; i++) {
    free(words[i].word);
  }

  // Free the memory allocated for the list of words.
  free(words);
}

// Main function.
int main(int argc, char **argv) {
  // Check if the user has provided a file name.
  if (argc < 2) {
    printf("Usage: %s <file_name>\n", argv[0]);
    return 1;
  }

  // Open the file.
  FILE *file = fopen(argv[1], "r");
  if (file == NULL) {
    printf("Error: could not open file %s\n", argv[1]);
    return 1;
  }

  // Allocate memory for the list of words.
  word *words = malloc(sizeof(word) * MAX_WORDS);
  if (words == NULL) {
    fclose(file);
    return 1;
  }

  // Initialize the word count to 0.
  int word_count = 0;

  // Read the file line by line.
  char line[1024];
  while (fgets(line, sizeof(line), file) != NULL) {
    // Tokenize the line into words.
    char *token = strtok(line, " ");
    while (token != NULL) {
      // Create a word structure from the token.
      word *word = create_word(token);
      if (word == NULL) {
        fclose(file);
        free_words(words, word_count);
        return 1;
      }

      // Add the word to the list of words.
      add_word(&words, &word_count, word);

      // Get the next token.
      token = strtok(NULL, " ");
    }
  }

  // Close the file.
  fclose(file);

  // Print the list of words.
  print_words(words, word_count);

  // Free the memory allocated for the list of words.
  free_words(words, word_count);

  return 0;
}