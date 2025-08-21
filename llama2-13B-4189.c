//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: active
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Global variables
int wordCount = 0;
int charCount = 0;
int sentenceCount = 0;

// Function to count words
void countWords(char *text) {
  char *token;
  token = strtok(text, " ");
  while (token != NULL) {
    wordCount++;
    token = strtok(NULL, " ");
  }
}

// Function to count characters
void countChars(char *text) {
  int i = 0;
  while (text[i] != '\0') {
    charCount++;
    i++;
  }
}

// Function to count sentences
void countSentences(char *text) {
  char *token;
  token = strtok(text, ".!?");
  while (token != NULL) {
    sentenceCount++;
    token = strtok(NULL, ".!?");
  }
}

int main() {
  // Ask user for text input
  printf("Enter a text: ");
  char text[100];
  fgets(text, 100, stdin);

  // Call functions to count words, characters, and sentences
  countWords(text);
  countChars(text);
  countSentences(text);

  // Display results
  printf("Number of words: %d\n", wordCount);
  printf("Number of characters: %d\n", charCount);
  printf("Number of sentences: %d\n", sentenceCount);

  return 0;
}