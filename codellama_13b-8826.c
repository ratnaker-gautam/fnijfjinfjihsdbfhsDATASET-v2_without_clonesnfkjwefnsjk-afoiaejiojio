//Code Llama-13B DATASET v1.0 Category: Word Count Tool ; Style: irregular
/*
 * C Word Count Tool Example Program
 *
 * This program reads a text file and counts the number of words in it.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

int main(int argc, char *argv[]) {
  // Check if the correct number of arguments is passed
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  // Open the file
  FILE *file = fopen(argv[1], "r");
  if (file == NULL) {
    fprintf(stderr, "Error opening file %s\n", argv[1]);
    return 1;
  }

  // Read the file line by line
  int line_length;
  char line[MAX_LINE_LENGTH];
  while ((line_length = getline(&line, MAX_LINE_LENGTH, file)) != -1) {
    // Remove any whitespace characters from the line
    char *ptr = line;
    while (*ptr != '\0') {
      if (isspace(*ptr)) {
        *ptr = '\0';
      }
      ptr++;
    }

    // Count the number of words in the line
    char *word = strtok(line, " ");
    int word_count = 0;
    while (word != NULL) {
      word_count++;
      word = strtok(NULL, " ");
    }

    // Print the line and the number of words
    printf("Line %d: %d words\n", line_length, word_count);
  }

  // Close the file
  fclose(file);

  return 0;
}