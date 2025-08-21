//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

int main() {
  int *ptr = NULL;
  char *str = NULL;
  FILE *fp = NULL;

  // Allocate memory for ptr.
  ptr = malloc(sizeof(int));
  if (ptr == NULL) {
    perror("malloc");
    return EXIT_FAILURE;
  }

  // Read a string from stdin.
  str = malloc(sizeof(char) * 100);
  if (str == NULL) {
    perror("malloc");
    free(ptr);
    return EXIT_FAILURE;
  }

  if (fgets(str, 100, stdin) == NULL) {
    perror("fgets");
    free(ptr);
    free(str);
    return EXIT_FAILURE;
  }

  // Convert the string to an integer.
  *ptr = atoi(str);

  // Open a file for writing.
  fp = fopen("test.txt", "w");
  if (fp == NULL) {
    perror("fopen");
    free(ptr);
    free(str);
    return EXIT_FAILURE;
  }

  // Write the integer to the file.
  if (fprintf(fp, "%d", *ptr) < 0) {
    perror("fprintf");
    fclose(fp);
    free(ptr);
    free(str);
    return EXIT_FAILURE;
  }

  // Close the file.
  if (fclose(fp) != 0) {
    perror("fclose");
    free(ptr);
    free(str);
    return EXIT_FAILURE;
  }

  // Free the memory allocated for ptr and str.
  free(ptr);
  free(str);

  return EXIT_SUCCESS;
}