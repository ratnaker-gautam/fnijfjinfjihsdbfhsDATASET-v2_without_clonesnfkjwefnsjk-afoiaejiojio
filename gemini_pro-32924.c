//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Constants
#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64
#define MAX_WORDS_PER_LINE 100

// Function prototypes
int read_file(char *filename, char *text);
void print_file(char *text);
void find_words(char *text, char *words[], int *num_words);
void print_words(char *words[], int num_words);

// Main function
int main(int argc, char *argv[]) {
  // Check if the user provided a filename
  if (argc != 2) {
    printf("Usage: %s filename\n", argv[0]);
    return EXIT_FAILURE;
  }

  // Read the file into a string
  char text[MAX_LINE_LENGTH * MAX_WORDS_PER_LINE];
  if (read_file(argv[1], text) == EXIT_FAILURE) {
    return EXIT_FAILURE;
  }

  // Find all the words in the text
  char *words[MAX_WORDS_PER_LINE];
  int num_words;
  find_words(text, words, &num_words);

  // Print the words
  print_words(words, num_words);

  return EXIT_SUCCESS;
}

// Reads a file into a string
int read_file(char *filename, char *text) {
  // Open the file
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    printf("Error: could not open file %s\n", filename);
    return EXIT_FAILURE;
  }

  // Read the file into a string
  int num_lines = 0;
  int num_chars = 0;
  while (fgets(text + num_chars, MAX_LINE_LENGTH, file) != NULL) {
    num_lines++;
    num_chars += strlen(text + num_chars);
  }

  // Close the file
  fclose(file);

  return EXIT_SUCCESS;
}

// Prints a string to the screen
void print_file(char *text) {
  // Print the string
  printf("%s", text);
}

// Finds all the words in a string
void find_words(char *text, char *words[], int *num_words) {
  // Initialize the number of words
  *num_words = 0;

  // Tokenize the string
  char *token = strtok(text, " ");
  while (token != NULL) {
    // Add the token to the array of words
    words[*num_words] = token;
    (*num_words)++;

    // Get the next token
    token = strtok(NULL, " ");
  }
}

// Prints an array of words to the screen
void print_words(char *words[], int num_words) {
  // Print the words
  for (int i = 0; i < num_words; i++) {
    printf("%s\n", words[i]);
  }
}