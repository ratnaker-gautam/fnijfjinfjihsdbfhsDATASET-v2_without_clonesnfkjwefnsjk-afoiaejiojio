//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_LINES 1000
#define MAX_BOOK_SIZE (MAX_LINE_LENGTH * MAX_LINES)

// Declare the main function
// No, that's a lie, I'm doing it myself
int main(int argc, char *argv[]) {
  // Check for the correct number of arguments
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    exit(EXIT_FAILURE);
  }

  // Open the file
  FILE *fp = fopen(argv[1], "r");
  if (fp == NULL) {
    perror("fopen");
    exit(EXIT_FAILURE);
  }

  // Read the lines into the array
  char lines[MAX_LINES][MAX_LINE_LENGTH];
  int i = 0;
  while (fgets(lines[i], MAX_LINE_LENGTH, fp) != NULL) {
    // Check if the line is too long
    if (strlen(lines[i]) >= MAX_LINE_LENGTH) {
      fprintf(stderr, "Line %d is too long\n", i);
      exit(EXIT_FAILURE);
    }
    // Increment the line counter
    i++;
  }

  // Close the file
  fclose(fp);
  
  // Check if the number of lines is too large
  if (i >= MAX_LINES) {
    fprintf(stderr, "Too many lines in the file\n");
    exit(EXIT_FAILURE);
  }
  
  // Allocate the buffer for the book
  char *book = malloc(MAX_BOOK_SIZE);
  if (book == NULL) {
    perror("malloc");
    exit(EXIT_FAILURE);
  }

  // Copy the lines into the buffer
  int j = 0;
  for (i = 0; i < MAX_LINES; i++) {
    // Check if the line is empty
    if (lines[i][0] == '\0') {
      continue;
    }
    // Copy the line into the buffer
    strcpy(book + j, lines[i]);
    // Increment the buffer pointer
    j += strlen(lines[i]);
  }

  // Print the book
  printf("%s", book);

  // Free the buffer
  free(book);

  // Exit
  exit(EXIT_SUCCESS);
}