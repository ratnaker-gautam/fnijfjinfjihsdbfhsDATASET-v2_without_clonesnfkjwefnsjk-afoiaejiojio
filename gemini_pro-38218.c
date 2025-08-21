//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a word
#define MAX_WORD_LENGTH 100

// Create a struct to store the word and its count
typedef struct {
  char word[MAX_WORD_LENGTH];
  int count;
} WordCount;

// Create an array of WordCount structs to store the words and their counts
WordCount wordCounts[1000];

// Initialize the global variables
int numWords = 0;

// Function to add a word to the array of word counts
void addWord(char *word) {
  // Check if the word is already in the array
  for (int i = 0; i < numWords; i++) {
    if (strcmp(wordCounts[i].word, word) == 0) {
      // Increment the count of the word
      wordCounts[i].count++;
      return;
    }
  }

  // If the word is not in the array, add it to the end
  strcpy(wordCounts[numWords].word, word);
  wordCounts[numWords].count = 1;
  numWords++;
}

// Function to print the array of word counts
void printWordCounts() {
  for (int i = 0; i < numWords; i++) {
    printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
  }
}

// Main function
int main() {
  // Get the input from the user
  char input[1000];
  printf("Enter a string: ");
  fgets(input, 1000, stdin);

  // Tokenize the input string into words
  char *token = strtok(input, " ");
  while (token != NULL) {
    // Add the word to the array of word counts
    addWord(token);

    // Get the next token
    token = strtok(NULL, " ");
  }

  // Print the array of word counts
  printWordCounts();

  return 0;
}