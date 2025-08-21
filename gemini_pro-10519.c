//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store word and its count
typedef struct {
  char *word;
  int count;
} WordCount;

// Comparator function for qsort()
int compareWords(const void *a, const void *b) {
  WordCount *w1 = (WordCount *)a;
  WordCount *w2 = (WordCount *)b;
  return strcmp(w1->word, w2->word);
}

// Function to count words in a string
int countWords(char *str) {
  int count = 0;
  char *token = strtok(str, " ");
  while (token != NULL) {
    count++;
    token = strtok(NULL, " ");
  }
  return count;
}

// Function to create a WordCount array from a string
WordCount *createWordCountArray(char *str) {
  int wordCount = countWords(str);
  WordCount *wordCountArray = malloc(sizeof(WordCount) * wordCount);

  char *token = strtok(str, " ");
  int index = 0;
  while (token != NULL) {
    wordCountArray[index].word = strdup(token);
    wordCountArray[index].count = 1;
    index++;
    token = strtok(NULL, " ");
  }

  return wordCountArray;
}

// Function to count occurrences of each word in a WordCount array
void countWordOccurrences(WordCount *wordCountArray, int wordCount) {
  for (int i = 0; i < wordCount; i++) {
    for (int j = i + 1; j < wordCount; j++) {
      if (strcmp(wordCountArray[i].word, wordCountArray[j].word) == 0) {
        wordCountArray[i].count++;
        free(wordCountArray[j].word);
        for (int k = j; k < wordCount - 1; k++) {
          wordCountArray[k] = wordCountArray[k + 1];
        }
        wordCount--;
        j--;
      }
    }
  }
}

// Function to sort the WordCount array by word
void sortWordCountArray(WordCount *wordCountArray, int wordCount) {
  qsort(wordCountArray, wordCount, sizeof(WordCount), compareWords);
}

// Function to print the WordCount array
void printWordCountArray(WordCount *wordCountArray, int wordCount) {
  for (int i = 0; i < wordCount; i++) {
    printf("%s: %d\n", wordCountArray[i].word, wordCountArray[i].count);
  }
}

// Main function
int main() {
  char *str = "Hello world this is a sample string to count words";

  // Count words in the string
  int wordCount = countWords(str);

  // Create a WordCount array from the string
  WordCount *wordCountArray = createWordCountArray(str);

  // Count occurrences of each word in the WordCount array
  countWordOccurrences(wordCountArray, wordCount);

  // Sort the WordCount array by word
  sortWordCountArray(wordCountArray, wordCount);

  // Print the WordCount array
  printWordCountArray(wordCountArray, wordCount);

  // Free the allocated memory
  for (int i = 0; i < wordCount; i++) {
    free(wordCountArray[i].word);
  }
  free(wordCountArray);

  return 0;
}