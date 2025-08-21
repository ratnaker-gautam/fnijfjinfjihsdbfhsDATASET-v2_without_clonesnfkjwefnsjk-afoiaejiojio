//GEMINI-pro DATASET v1.0 Category: File handling ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of lines in a file
#define MAX_LINES 1000

// Define the maximum length of a line in a file
#define MAX_LINE_LENGTH 100

// Define the maximum number of characters in a word
#define MAX_WORD_LENGTH 20

// Main function
int main(int argc, char* argv[]) {
  // Check if the user has provided a filename
  if (argc < 2) {
    fprintf(stderr, "Error: No filename provided.\n");
    return EXIT_FAILURE;
  }

  // Open the file for reading
  FILE* file = fopen(argv[1], "r");

  // Check if the file was opened successfully
  if (file == NULL) {
    fprintf(stderr, "Error: Could not open file %s.\n", argv[1]);
    return EXIT_FAILURE;
  }

  // Read the file line by line
  char line[MAX_LINE_LENGTH];
  int line_count = 0;
  while (fgets(line, MAX_LINE_LENGTH, file)) {
    // Increment the line count
    line_count++;

    // Tokenize the line into words
    char* tokens[MAX_WORD_LENGTH];
    int token_count = 0;
    char* token = strtok(line, " ");
    while (token != NULL) {
      // Add the token to the array of tokens
      tokens[token_count] = token;
      token_count++;

      // Get the next token
      token = strtok(NULL, " ");
    }

    // Print the line and its tokens
    printf("Line %d: %s\n", line_count, line);
    for (int i = 0; i < token_count; i++) {
      printf("  Token %d: %s\n", i + 1, tokens[i]);
    }
  }

  // Close the file
  fclose(file);

  return EXIT_SUCCESS;
}