//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000

typedef struct {
  char *word;
  int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
  WordFrequency *wa = (WordFrequency *)a;
  WordFrequency *wb = (WordFrequency *)b;

  return strcmp(wa->word, wb->word);
}

int main() {
  char *text = "this is a sample text with repeated words like the word the";
  char *token;
  char *words[MAX_WORDS];
  int numWords = 0;
  int i, j;

  // Tokenize the text into words
  token = strtok(text, " ");
  while (token != NULL) {
    words[numWords++] = token;
    token = strtok(NULL, " ");
  }

  // Count the frequency of each word
  WordFrequency wordFrequencies[MAX_WORDS];
  for (i = 0; i < numWords; i++) {
    wordFrequencies[i].word = words[i];
    wordFrequencies[i].count = 0;
  }

  for (i = 0; i < numWords; i++) {
    for (j = 0; j < numWords; j++) {
      if (strcmp(wordFrequencies[i].word, wordFrequencies[j].word) == 0) {
        wordFrequencies[i].count++;
      }
    }
  }

  // Sort the word frequencies in descending order
  qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);

  // Print the word frequencies
  for (i = 0; i < numWords; i++) {
    printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].count);
  }

  return 0;
}