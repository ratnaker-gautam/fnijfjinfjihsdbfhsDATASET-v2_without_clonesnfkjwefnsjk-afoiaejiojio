//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: irregular
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define some macros for convenience
#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 128

// Define a structure to represent a word
typedef struct {
  char *word;
  int count;
} Word;

// Define a function to compare two words
int compareWords(const void *a, const void *b) {
  const Word *wa = (const Word *)a;
  const Word *wb = (const Word *)b;
  return strcmp(wa->word, wb->word);
}

// Define a function to print a word
void printWord(const Word *w) {
  printf("%s: %d\n", w->word, w->count);
}

// Main function
int main() {
  // Get the input text from the user
  char text[MAX_LINE_LENGTH];
  printf("Enter the text to be processed: ");
  fgets(text, MAX_LINE_LENGTH, stdin);

  // Tokenize the text into words
  char *words[MAX_LINE_LENGTH];
  int numWords = 0;
  char *token = strtok(text, " ");
  while (token != NULL) {
    words[numWords++] = token;
    token = strtok(NULL, " ");
  }

  // Count the occurrences of each word
  Word wordCounts[MAX_WORD_LENGTH];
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
      wordCounts[numWordCounts].word = words[i];
      wordCounts[numWordCounts].count = 1;
      numWordCounts++;
    }
  }

  // Sort the word counts in descending order
  qsort(wordCounts, numWordCounts, sizeof(Word), compareWords);

  // Print the word counts
  printf("The word counts are:\n");
  for (int i = 0; i < numWordCounts; i++) {
    printWord(&wordCounts[i]);
  }

  return 0;
}