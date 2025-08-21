//Code Llama-13B DATASET v1.0 Category: Word Count Tool ; Style: single-threaded
// Word count tool in a single-threaded style
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv) {
  // Check if the correct number of arguments is passed
  if (argc != 2) {
    printf("Usage: ./wordcount <file>\n");
    return 1;
  }

  // Open the file
  FILE *fp = fopen(argv[1], "r");
  if (fp == NULL) {
    printf("Error opening file\n");
    return 1;
  }

  // Create a buffer to read the file
  char buffer[BUFSIZ];

  // Variables to store the number of words
  int word_count = 0;
  int word_length = 0;

  // Read the file line by line
  while (fgets(buffer, BUFSIZ, fp) != NULL) {
    // Remove the newline character
    buffer[strcspn(buffer, "\n")] = '\0';

    // Iterate through the characters in the line
    for (int i = 0; i < strlen(buffer); i++) {
      // Check if the character is a space
      if (buffer[i] == ' ') {
        // Increment the word count
        word_count++;
      } else {
        // Increment the word length
        word_length++;
      }
    }
  }

  // Print the word count
  printf("Word count: %d\n", word_count);

  // Print the word length
  printf("Word length: %d\n", word_length);

  // Close the file
  fclose(fp);

  return 0;
}