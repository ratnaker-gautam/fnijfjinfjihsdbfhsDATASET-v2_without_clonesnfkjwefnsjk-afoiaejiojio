//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to count the number of words in a given string
int countWords(char *str) {
  int wordCount = 0;
  int inWord = 0;

  for (int i = 0; i < strlen(str); i++) {
    if (!inWord && str[i] != ' ') {
      wordCount++;
      inWord = 1;
    } else if (inWord && str[i] == ' ') {
      inWord = 0;
    }
  }

  return wordCount;
}

// Function to count the number of characters in a given string
int countCharacters(char *str) {
  int charCount = 0;

  for (int i = 0; i < strlen(str); i++) {
    charCount++;
  }

  return charCount;
}

// Function to count the number of lines in a given string
int countLines(char *str) {
  int lineCount = 0;

  for (int i = 0; i < strlen(str); i++) {
    if (str[i] == '\n') {
      lineCount++;
    }
  }

  return lineCount;
}

// Function to print the word count, character count, and line count of a given string
void printWordCount(char *str) {
  int wordCount = countWords(str);
  int charCount = countCharacters(str);
  int lineCount = countLines(str);

  printf("Word Count: %d\n", wordCount);
  printf("Character Count: %d\n", charCount);
  printf("Line Count: %d\n", lineCount);
}

// Main function
int main() {
  // Get the input string from the user
  char str[1000];
  printf("Enter a string: ");
  scanf("%[^\n]%*c", str);

  // Print the word count, character count, and line count of the given string
  printWordCount(str);

  return 0;
}