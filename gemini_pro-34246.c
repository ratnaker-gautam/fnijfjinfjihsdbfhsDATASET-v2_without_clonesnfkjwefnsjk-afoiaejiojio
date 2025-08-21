//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: puzzling
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define the maximum number of words that can be counted
#define MAX_WORDS 100

// Define the maximum length of a word that can be counted
#define MAX_WORD_LENGTH 100

// Define the maximum number of characters that can be read from the input file
#define MAX_INPUT_LENGTH 1000

// Define the token that will be used to separate words in the input file
#define TOKEN " "

// Declare the global variables that will be used to count the words
int word_count = 0;
char words[MAX_WORDS][MAX_WORD_LENGTH];

// Function to read the input file and count the words
int count_words(char *filename) {
  // Open the input file
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    printf("Error opening file %s.\n", filename);
    return -1;
  }

  // Read the input file character by character
  char input[MAX_INPUT_LENGTH];
  while (fgets(input, MAX_INPUT_LENGTH, file) != NULL) {
    // Tokenize the input file into words
    char *token = strtok(input, TOKEN);
    while (token != NULL) {
      // Check if the word is valid
      if (strlen(token) > 0 && strlen(token) <= MAX_WORD_LENGTH) {
        // Copy the word to the global array
        strcpy(words[word_count], token);

        // Increment the word count
        word_count++;
      }

      // Get the next token
      token = strtok(NULL, TOKEN);
    }
  }

  // Close the input file
  fclose(file);

  // Return the word count
  return word_count;
}

// Function to print the words that were counted
void print_words() {
  // Print the words that were counted
  for (int i = 0; i < word_count; i++) {
    printf("%s\n", words[i]);
  }
}

// Main function
int main(int argc, char *argv[]) {
  // Check if the user provided a filename
  if (argc < 2) {
    printf("Please provide a filename.\n");
    return -1;
  }

  // Count the words in the input file
  int word_count = count_words(argv[1]);
  if (word_count == -1) {
    return -1;
  }

  // Print the words that were counted
  print_words();

  // Return 0 to indicate success
  return 0;
}