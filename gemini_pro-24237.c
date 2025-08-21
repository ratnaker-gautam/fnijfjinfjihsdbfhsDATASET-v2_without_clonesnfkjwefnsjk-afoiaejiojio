//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A struct to hold a word and its count
typedef struct WordCount {
  char *word;
  int count;
} WordCount;

// A function to compare two WordCount structs by count
int compareWordCount(const void *a, const void *b) {
  const WordCount *wc1 = (const WordCount *)a;
  const WordCount *wc2 = (const WordCount *)b;

  return wc2->count - wc1->count;
}

// A function to count the words in a string
int countWords(const char *string) {
  int wordCount = 0;
  int inWord = 0;

  for (int i = 0; i < strlen(string); i++) {
    if (isalpha(string[i])) {
      if (!inWord) {
        wordCount++;
        inWord = 1;
      }
    } else {
      inWord = 0;
    }
  }

  return wordCount;
}

// A function to create a WordCount struct for a word
WordCount *createWordCount(const char *word) {
  WordCount *wc = malloc(sizeof(WordCount));
  wc->word = malloc(strlen(word) + 1);
  strcpy(wc->word, word);
  wc->count = 1;

  return wc;
}

// A function to add a word to a WordCount array
void addWordToArray(WordCount **array, int *size, const char *word) {
  int found = 0;

  // Check if the word is already in the array
  for (int i = 0; i < *size; i++) {
    if (strcmp(array[i]->word, word) == 0) {
      array[i]->count++;
      found = 1;
      break;
    }
  }

  // If the word is not in the array, add it
  if (!found) {
    *size = *size + 1;
    array = realloc(array, *size * sizeof(WordCount *));
    array[*size - 1] = createWordCount(word);
  }
}

// A function to print the WordCount array
void printWordCountArray(WordCount **array, int size) {
  // Sort the array by count
  qsort(array, size, sizeof(WordCount *), compareWordCount);

  // Print the array
  printf("Word\tCount\n");
  for (int i = 0; i < size; i++) {
    printf("%s\t%d\n", array[i]->word, array[i]->count);
  }
}

// A function to free the WordCount array
void freeWordCountArray(WordCount **array, int size) {
  for (int i = 0; i < size; i++) {
    free(array[i]->word);
    free(array[i]);
  }

  free(array);
}

int main() {
  // The string to count the words in
  const char *string = "Romeo, Romeo! Wherefore art thou Romeo?";

  // Count the words in the string
  int wordCount = countWords(string);

  // Create an array to store the WordCount structs
  WordCount **array = malloc(wordCount * sizeof(WordCount *));
  int size = 0;

  // Tokenize the string and add each word to the array
  char *token = strtok(string, " ,");
  while (token != NULL) {
    addWordToArray(array, &size, token);
    token = strtok(NULL, " ,");
  }

  // Print the WordCount array
  printWordCountArray(array, size);

  // Free the WordCount array
  freeWordCountArray(array, size);

  return 0;
}