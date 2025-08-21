//Gemma-7B DATASET v1.0 Category: Spell checking ; Style: scalable
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1024

typedef struct Word {
  char word[MAX_WORDS];
  int is_valid;
  int frequency;
} Word;

Word words[MAX_WORDS];

int main() {
  int i = 0;
  char input[MAX_WORDS];

  // Allocate memory for words
  for (i = 0; i < MAX_WORDS; i++) {
    words[i].word[0] = '\0';
    words[i].is_valid = 0;
    words[i].frequency = 0;
  }

  // Read input
  printf("Enter text: ");
  fgets(input, MAX_WORDS, stdin);

  // Tokenize the input
  char *token = strtok(input, " ");

  // Check each token for validity
  while (token) {
    int word_length = 0;
    char word[MAX_WORDS];

    // Create a word from the token
    strcpy(word, token);

    // Remove punctuation from the word
    for (i = 0; word[i] != '\0'; i++) {
      if (ispunct(word[i])) {
        word[i] = '\0';
      }
    }

    // Check if the word is valid
    for (i = 0; i < MAX_WORDS; i++) {
      if (strcmp(word, words[i].word) == 0) {
        words[i].is_valid = 1;
        words[i].frequency++;
      }
    }

    // Move to the next token
    token = strtok(NULL, " ");
  }

  // Print the results
  printf("Valid words:\n");
  for (i = 0; i < MAX_WORDS; i++) {
    if (words[i].is_valid) {
      printf("%s (%d)  ", words[i].word, words[i].frequency);
    }
  }

  return 0;
}