//GEMINI-pro DATASET v1.0 Category: System administration ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main() {
  // Get the current working directory.
  char cwd[1024];
  if (getcwd(cwd, sizeof(cwd)) == NULL) {
    perror("getcwd() failed");
    return EXIT_FAILURE;
  }

  // Print the current working directory.
  printf("Current working directory: %s\n", cwd);

  // Change the current working directory.
  if (chdir("/tmp") == -1) {
    perror("chdir() failed");
    return EXIT_FAILURE;
  }

  // Get the new current working directory.
  if (getcwd(cwd, sizeof(cwd)) == NULL) {
    perror("getcwd() failed");
    return EXIT_FAILURE;
  }

  // Print the new current working directory.
  printf("New current working directory: %s\n", cwd);

  // Create a new file.
  FILE *fp = fopen("test.txt", "w");
  if (fp == NULL) {
    perror("fopen() failed");
    return EXIT_FAILURE;
  }

  // Write some data to the file.
  fprintf(fp, "Hello, world!\n");

  // Close the file.
  fclose(fp);

  // Delete the file.
  if (unlink("test.txt") == -1) {
    perror("unlink() failed");
    return EXIT_FAILURE;
  }

  // Exit successfully.
  return EXIT_SUCCESS;
}