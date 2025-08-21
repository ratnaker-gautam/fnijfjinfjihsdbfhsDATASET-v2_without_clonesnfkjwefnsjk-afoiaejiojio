//GEMINI-pro DATASET v1.0 Category: File handling ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to read a line from a file
char *readLine(FILE *fp) {
  char *line = NULL;
  size_t len = 0;
  getline(&line, &len, fp);
  return line;
}

// Function to write a line to a file
void writeLine(FILE *fp, char *line) {
  fputs(line, fp);
  free(line);
}

// Function to copy a file
void copyFile(FILE *src, FILE *dst) {
  char *line;
  while ((line = readLine(src)) != NULL) {
    writeLine(dst, line);
  }
}

int main() {
  // Open the source file
  FILE *src = fopen("source.txt", "r");
  if (src == NULL) {
    perror("Error opening source file");
    return EXIT_FAILURE;
  }

  // Open the destination file
  FILE *dst = fopen("destination.txt", "w");
  if (dst == NULL) {
    perror("Error opening destination file");
    fclose(src);
    return EXIT_FAILURE;
  }

  // Copy the file
  copyFile(src, dst);

  // Close the files
  fclose(src);
  fclose(dst);

  return EXIT_SUCCESS;
}