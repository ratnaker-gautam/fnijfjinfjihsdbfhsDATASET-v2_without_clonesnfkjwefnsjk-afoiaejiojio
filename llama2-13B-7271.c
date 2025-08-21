//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

// Global variables
const int MAX_WORD_LENGTH = 20;
const int MIN_WORD_LENGTH = 3;
int wordCount[26]; // Array to store word counts
int totalWords = 0;

// Function to count words in a given string
void countWords(char *str) {
  int i, j;
  char word[MAX_WORD_LENGTH + 1]; // Array to store words

  // Iterate through the string and count words
  for (i = 0; i < strlen(str); i++) {
    if (isalpha(str[i])) {
      // Initialize word index and word length
      int wordIndex = 0;
      int wordLength = 0;

      // Iterate through the word
      for (j = i; j < strlen(str) && isalpha(str[j]); j++) {
        wordLength++;
        word[wordIndex++] = str[j];

        // Check for word length
        if (wordLength >= MIN_WORD_LENGTH && wordLength <= MAX_WORD_LENGTH) {
          // Increment word count
          wordCount[tolower(word[0]) - 'a']++;
        }
      }
    }
  }

  // Increment total words
  totalWords += strlen(str);
}

// Main function
int main() {
  char str[100]; // Array to store input string
  int i;

  // Print header
  printf("Word Count Tool\n");
  printf("-----------------\n");

  // Prompt user for input string
  printf("Enter a string: ");
  fgets(str, 100, stdin);

  // Count words in input string
  countWords(str);

  // Print word counts
  for (i = 0; i < 26; i++) {
    if (wordCount[i]) {
      printf("%c: %d\n", i + 'a', wordCount[i]);
    }
  }

  // Print total words
  printf("Total words: %d\n", totalWords);

  return 0;
}