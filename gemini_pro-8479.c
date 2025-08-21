//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
  char *word;
  int count;
} Word;

int compareWords(const void *a, const void *b) {
  Word *wordA = (Word *)a;
  Word *wordB = (Word *)b;
  return strcmp(wordA->word, wordB->word);
}

int main() {
  // Read the input text from stdin
  char *input = NULL;
  size_t inputLength = 0;
  getline(&input, &inputLength, stdin);

  // Tokenize the input text into words
  char *words[MAX_WORDS];
  int numWords = 0;
  char *word = strtok(input, " ");
  while (word != NULL && numWords < MAX_WORDS) {
    words[numWords++] = strdup(word);
    word = strtok(NULL, " ");
  }

  // Count the frequency of each word
  Word wordCounts[MAX_WORDS];
  int numWordCounts = 0;
  for (int i = 0; i < numWords; i++) {
    int found = 0;
    for (int j = 0; j < numWordCounts; j++) {
      if (strcmp(words[i], wordCounts[j].word) == 0) {
        wordCounts[j].count++;
        found = 1;
        break;
      }
    }
    if (!found) {
      wordCounts[numWordCounts].word = strdup(words[i]);
      wordCounts[numWordCounts].count = 1;
      numWordCounts++;
    }
  }

  // Sort the word counts in descending order
  qsort(wordCounts, numWordCounts, sizeof(Word), compareWords);

  // Print the word counts
  for (int i = 0; i < numWordCounts; i++) {
    printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
  }

  // Free the allocated memory
  for (int i = 0; i < numWordCounts; i++) {
    free(wordCounts[i].word);
  }
  for (int i = 0; i < numWords; i++) {
    free(words[i]);
  }
  free(input);

  return 0;
}