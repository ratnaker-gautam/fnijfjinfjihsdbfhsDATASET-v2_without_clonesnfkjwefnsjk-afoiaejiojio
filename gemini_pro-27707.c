//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to count the number of words in a string
int countWords(char *str) {
  int wordCount = 0;
  int inWord = 0;
  int i;

  for (i = 0; str[i] != '\0'; i++) {
    if (str[i] == ' ' || str[i] == '\n' || str[i] == '\t') {
      inWord = 0;
    } else if (!inWord) {
      wordCount++;
      inWord = 1;
    }
  }

  return wordCount;
}

// Function to count the number of characters in a string
int countChars(char *str) {
  int charCount = 0;
  int i;

  for (i = 0; str[i] != '\0'; i++) {
    charCount++;
  }

  return charCount;
}

// Function to count the number of lines in a string
int countLines(char *str) {
  int lineCount = 0;
  int i;

  for (i = 0; str[i] != '\0'; i++) {
    if (str[i] == '\n') {
      lineCount++;
    }
  }

  return lineCount;
}

// Function to print the results of the word, character, and line counts
void printResults(char *str, int wordCount, int charCount, int lineCount) {
  printf("Word count: %d\n", wordCount);
  printf("Character count: %d\n", charCount);
  printf("Line count: %d\n", lineCount);
}

// Main function
int main() {
  char *str = "This is a sample string. It has multiple lines and words.";

  int wordCount = countWords(str);
  int charCount = countChars(str);
  int lineCount = countLines(str);

  printResults(str, wordCount, charCount, lineCount);

  return 0;
}