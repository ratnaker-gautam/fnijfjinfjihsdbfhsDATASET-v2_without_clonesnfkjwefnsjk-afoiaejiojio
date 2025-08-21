//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum size of the input string
#define MAX_STRING_SIZE 1024

// Define the maximum number of words in the input string
#define MAX_WORDS 100

// Define the maximum length of a word
#define MAX_WORD_LENGTH 32

// Define the number of iterations to perform
#define ITERATIONS 1000000

// Define the function to tokenize the input string
char **tokenize(char *input, int *num_words) {
  // Allocate memory for the array of words
  char **words = malloc(MAX_WORDS * sizeof(char *));

  // Initialize the number of words to 0
  *num_words = 0;

  // Tokenize the input string
  char *word = strtok(input, " ");
  while (word != NULL) {
    // Copy the word into the array of words
    words[*num_words] = strdup(word);

    // Increment the number of words
    (*num_words)++;

    // Get the next word
    word = strtok(NULL, " ");
  }

  // Return the array of words
  return words;
}

// Define the function to reverse the order of the words in the input string
char *reverse_words(char *input) {
  // Allocate memory for the reversed string
  char *reversed = malloc(MAX_STRING_SIZE * sizeof(char));

  // Initialize the index of the reversed string
  int index = 0;

  // Tokenize the input string
  int num_words;
  char **words = tokenize(input, &num_words);

  // Reverse the order of the words in the input string
  for (int i = num_words - 1; i >= 0; i--) {
    // Copy the word into the reversed string
    strcpy(reversed + index, words[i]);

    // Increment the index of the reversed string
    index += strlen(words[i]);

    // Add a space to the reversed string
    reversed[index] = ' ';

    // Increment the index of the reversed string
    index++;
  }

  // Remove the last space from the reversed string
  reversed[index - 1] = '\0';

  // Free the memory allocated for the array of words
  for (int i = 0; i < num_words; i++) {
    free(words[i]);
  }
  free(words);

  // Return the reversed string
  return reversed;
}

// Define the main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Generate a random input string
  char input[MAX_STRING_SIZE];
  for (int i = 0; i < MAX_STRING_SIZE - 1; i++) {
    input[i] = 'a' + (rand() % 26);
  }
  input[MAX_STRING_SIZE - 1] = '\0';

  // Reverse the order of the words in the input string
  char *reversed = reverse_words(input);

  // Print the original and reversed strings
  printf("Original string: %s\n", input);
  printf("Reversed string: %s\n", reversed);

  // Free the memory allocated for the reversed string
  free(reversed);

  return 0;
}