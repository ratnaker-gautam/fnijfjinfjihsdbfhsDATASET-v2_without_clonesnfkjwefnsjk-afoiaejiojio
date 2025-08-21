//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the maximum number of words to count
#define MAX_WORDS 1000

// Define the structure of a word count
struct word_count {
  char *word;
  int count;
};

// Define the function to compare two word counts
int compare_word_counts(const void *a, const void *b) {
  const struct word_count *word_count_a = a;
  const struct word_count *word_count_b = b;
  return strcmp(word_count_a->word, word_count_b->word);
}

// Define the main function
int main() {
  // Create an array to store the word counts
  struct word_count word_counts[MAX_WORDS];

  // Initialize the word counts
  for (int i = 0; i < MAX_WORDS; i++) {
    word_counts[i].word = NULL;
    word_counts[i].count = 0;
  }

  // Get the input text from the user
  char input_text[1000];
  printf("Enter the text to count the words in:\n");
  fgets(input_text, sizeof(input_text), stdin);

  // Tokenize the input text into words
  char *token = strtok(input_text, " ");
  while (token != NULL) {
    // Convert the word to lowercase
    char *lowercase_token = strdup(token);
    for (int i = 0; lowercase_token[i] != '\0'; i++) {
      lowercase_token[i] = tolower(lowercase_token[i]);
    }

    // Find the word count for the lowercase word
    int index = -1;
    for (int i = 0; i < MAX_WORDS; i++) {
      if (word_counts[i].word != NULL && strcmp(word_counts[i].word, lowercase_token) == 0) {
        index = i;
        break;
      }
    }

    // If the word count was not found, create a new one
    if (index == -1) {
      index = 0;
      while (word_counts[index].word != NULL) {
        index++;
      }
      word_counts[index].word = lowercase_token;
      word_counts[index].count = 0;
    }

    // Increment the word count
    word_counts[index].count++;

    // Get the next token
    token = strtok(NULL, " ");
  }

  // Sort the word counts
  qsort(word_counts, MAX_WORDS, sizeof(struct word_count), compare_word_counts);

  // Print the word counts
  printf("Word\tCount\n");
  for (int i = 0; i < MAX_WORDS; i++) {
    if (word_counts[i].word != NULL) {
      printf("%s\t%d\n", word_counts[i].word, word_counts[i].count);
    }
  }

  // Free the memory allocated for the word counts
  for (int i = 0; i < MAX_WORDS; i++) {
    if (word_counts[i].word != NULL) {
      free(word_counts[i].word);
    }
  }

  return 0;
}