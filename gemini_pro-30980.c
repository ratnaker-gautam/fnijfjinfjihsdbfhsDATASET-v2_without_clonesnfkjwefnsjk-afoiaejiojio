//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to count the number of words in a string
int countWords(char *string) {
  int count = 0;
  int length = strlen(string);
  for (int i = 0; i < length; i++) {
    if (string[i] == ' ' || string[i] == '\t' || string[i] == '\n') {
      count++;
    }
  }
  return count;
}

// Function to count the number of characters in a string
int countCharacters(char *string) {
  int count = 0;
  int length = strlen(string);
  for (int i = 0; i < length; i++) {
    if (string[i] != ' ' && string[i] != '\t' && string[i] != '\n') {
      count++;
    }
  }
  return count;
}

// Function to count the number of lines in a string
int countLines(char *string) {
  int count = 0;
  int length = strlen(string);
  for (int i = 0; i < length; i++) {
    if (string[i] == '\n') {
      count++;
    }
  }
  return count;
}

// Function to count the number of words, characters, and lines in a string
void countWordsCharactersLines(char *string) {
  int words = countWords(string);
  int characters = countCharacters(string);
  int lines = countLines(string);
  printf("Words: %d\n", words);
  printf("Characters: %d\n", characters);
  printf("Lines: %d\n", lines);
}

// Main function
int main() {
  char string[] = "This is a sample string with multiple words, characters, and lines.";
  printf("String: %s\n", string);
  countWordsCharactersLines(string);
  return 0;
}