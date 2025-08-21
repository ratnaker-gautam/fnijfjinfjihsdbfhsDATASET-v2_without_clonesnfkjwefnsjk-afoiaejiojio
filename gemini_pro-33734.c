//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: mind-bending
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
  char *word;
  int count;
} Word;

int compareWords(const void *a, const void *b) {
  Word *word1 = (Word *)a;
  Word *word2 = (Word *)b;
  return strcmp(word1->word, word2->word);
}

int main() {
  // Create an array of words
  Word words[MAX_WORDS];
  int numWords = 0;

  // Read the input text
  char text[10000];
  fgets(text, 10000, stdin);

  // Tokenize the input text
  char *token = strtok(text, " ,.-!?\n");
  while (token != NULL) {
    // Convert the token to lowercase
    char *lowerToken = strdup(token);
    for (int i = 0; lowerToken[i] != '\0'; i++) {
      lowerToken[i] = tolower(lowerToken[i]);
    }

    // Check if the word is already in the array
    bool found = false;
    for (int i = 0; i < numWords; i++) {
      if (strcmp(words[i].word, lowerToken) == 0) {
        words[i].count++;
        found = true;
        break;
      }
    }

    // If the word is not in the array, add it
    if (!found) {
      words[numWords].word = lowerToken;
      words[numWords].count = 1;
      numWords++;
    }

    // Get the next token
    token = strtok(NULL, " ,.-!?\n");
  }

  // Sort the array of words
  qsort(words, numWords, sizeof(Word), compareWords);

  // Print the array of words
  for (int i = 0; i < numWords; i++) {
    printf("%s: %d\n", words[i].word, words[i].count);
  }

  // Free the memory allocated for the words
  for (int i = 0; i < numWords; i++) {
    free(words[i].word);
  }

  return 0;
}