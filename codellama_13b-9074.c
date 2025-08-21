//Code Llama-13B DATASET v1.0 Category: Word Count Tool ; Style: multivariable
/*
 * Word Count Tool Example Program
 *
 * Usage: ./word_count <file>
 *
 * Counts the number of words in the specified file and prints
 * the result to stdout.
 */

#include <stdio.h>
#include <string.h>

#define BUFSIZE 1024

int main(int argc, char *argv[]) {
  // Check if the user provided a file name
  if (argc < 2) {
    printf("Usage: %s <file>\n", argv[0]);
    return 1;
  }

  // Open the file
  FILE *file = fopen(argv[1], "r");
  if (file == NULL) {
    printf("Error: Unable to open file %s\n", argv[1]);
    return 1;
  }

  // Create a buffer to hold the file contents
  char buffer[BUFSIZE];

  // Read the file contents into the buffer
  while (fgets(buffer, BUFSIZE, file) != NULL) {
    // Remove newlines from the buffer
    buffer[strcspn(buffer, "\n")] = '\0';

    // Count the number of words in the buffer
    int word_count = 0;
    char *token = strtok(buffer, " ");
    while (token != NULL) {
      word_count++;
      token = strtok(NULL, " ");
    }

    // Print the word count
    printf("%d words found in %s\n", word_count, argv[1]);
  }

  // Close the file
  fclose(file);

  return 0;
}