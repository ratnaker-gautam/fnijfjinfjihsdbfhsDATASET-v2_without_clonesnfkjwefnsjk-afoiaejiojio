//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a word
#define MAX_WORD_LENGTH 100

// Define the maximum number of words in a file
#define MAX_WORDS 1000

// Create a struct to store the word and its count
typedef struct {
  char word[MAX_WORD_LENGTH];
  int count;
} WordCount;

// Create an array to store the words and their counts
WordCount wordCounts[MAX_WORDS];

// Initialize the word count array
void initializeWordCounts() {
  for (int i = 0; i < MAX_WORDS; i++) {
    wordCounts[i].count = 0;
  }
}

// Get the next word from the file
char* getNextWord(FILE* file) {
  // Allocate memory for the word
  char* word = malloc(MAX_WORD_LENGTH);

  // Read the next word from the file
  int c = fgetc(file);

  // If the end of the file has been reached, return NULL
  if (c == EOF) {
    return NULL;
  }

  // Skip any whitespace characters
  while (isspace(c)) {
    c = fgetc(file);
  }

  // Read the word
  int i = 0;
  while (!isspace(c) && c != EOF) {
    word[i++] = (char)c;
    c = fgetc(file);
  }

  // Null-terminate the word
  word[i] = '\0';

  // Return the word
  return word;
}

// Add a word to the word count array
void addWord(char* word) {
  // Find the index of the word in the word count array
  int index = -1;
  for (int i = 0; i < MAX_WORDS; i++) {
    if (strcmp(wordCounts[i].word, word) == 0) {
      index = i;
      break;
    }
  }

  // If the word is not found, add it to the array
  if (index == -1) {
    strcpy(wordCounts[index].word, word);
    wordCounts[index].count = 1;
  } else {
    // If the word is found, increment its count
    wordCounts[index].count++;
  }
}

// Print the word counts
void printWordCounts() {
  for (int i = 0; i < MAX_WORDS; i++) {
    if (wordCounts[i].count > 0) {
      printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
  }
}

// Main function
int main() {
  // Open the file
  FILE* file = fopen("input.txt", "r");

  // If the file could not be opened, print an error message and exit
  if (file == NULL) {
    printf("Error: Could not open file.\n");
    return 1;
  }

  // Initialize the word count array
  initializeWordCounts();

  // Get the next word from the file
  char* word;
  while ((word = getNextWord(file)) != NULL) {
    // Add the word to the word count array
    addWord(word);

    // Free the memory allocated for the word
    free(word);
  }

  // Close the file
  fclose(file);

  // Print the word counts
  printWordCounts();

  return 0;
}