//Code Llama-13B DATASET v1.0 Category: Word Count Tool ; Style: protected
/*
 * Word Count Tool
 *
 * A simple C program to count the number of words in a given text file.
 *
 * Usage: word_count <file>
 *
 * Example: word_count example.txt
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
  // Check the number of arguments
  if (argc != 2) {
    printf("Usage: word_count <file>\n");
    return 1;
  }

  // Open the file
  FILE *file = fopen(argv[1], "r");
  if (file == NULL) {
    printf("Error: could not open file %s\n", argv[1]);
    return 1;
  }

  // Read the file line by line
  char *line = NULL;
  size_t len = 0;
  ssize_t read;
  int word_count = 0;
  while ((read = getline(&line, &len, file)) != -1) {
    // Tokenize the line into words
    char *token = strtok(line, " ");
    while (token != NULL) {
      word_count++;
      token = strtok(NULL, " ");
    }
  }

  // Print the word count
  printf("Word count: %d\n", word_count);

  // Close the file
  fclose(file);

  // Free the memory allocated by getline
  free(line);

  return 0;
}