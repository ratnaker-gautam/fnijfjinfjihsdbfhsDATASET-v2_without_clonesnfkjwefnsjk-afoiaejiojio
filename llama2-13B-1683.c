//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: safe
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define WORD_COUNT_MAX 10000

// Function to count words in a given string
int countWords(const char* str) {
  int wordCount = 0;
  char* token = strtok(str, " ");
  while (token != NULL) {
    wordCount++;
    token = strtok(NULL, " ");
  }
  return wordCount;
}

// Function to print the word count and the average word length
void printWordStats(const char* str, int wordCount) {
  int averageWordLen = 0;
  char* token = strtok(str, " ");
  while (token != NULL) {
    averageWordLen += strcspn(token, " ");
  }
  averageWordLen /= wordCount;
  printf("Word Count: %d\nAverage Word Length: %d\n", wordCount, averageWordLen);
}

int main() {
  // Sample text to count words
  char text[] = "The quick brown fox jumps over the lazy dog";

  // Count words in the sample text
  int wordCount = countWords(text);

  // Print word count and average word length
  printWordStats(text, wordCount);

  // Test the word count function with different inputs
  char* inputs[] = {
    "",
    "Hello World!",
    "This is a test string",
    "The quick brown fox jumps over the lazy dog",
    "   This is a test string   "
  };
  int i;
  for (i = 0; i < sizeof(inputs) / sizeof(char*); i++) {
    wordCount = countWords(inputs[i]);
    printf("Word Count for %s: %d\n", inputs[i], wordCount);
  }

  return 0;
}