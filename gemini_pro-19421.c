//GEMINI-pro DATASET v1.0 Category: System administration ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

// Define some colors for the text
#define RED "\x1b[31m"
#define GREEN "\x1b[32m"
#define YELLOW "\x1b[33m"
#define BLUE "\x1b[34m"
#define MAGENTA "\x1b[35m"
#define CYAN "\x1b[36m"
#define RESET "\x1b[0m"

// Define the main function
int main() {
  // Get the current working directory
  char cwd[1024];
  if (getcwd(cwd, sizeof(cwd)) == NULL) {
    perror("getcwd() error");
    return EXIT_FAILURE;
  }

  // Print the current working directory
  printf("Current working directory: %s\n", cwd);

  // Create a directory called "test"
  if (mkdir("test", 0755) == -1) {
    perror("mkdir() error");
    return EXIT_FAILURE;
  }

  // Change the current working directory to "test"
  if (chdir("test") == -1) {
    perror("chdir() error");
    return EXIT_FAILURE;
  }

  // Print the current working directory
  printf("Current working directory: %s\n", cwd);

  // Create a file called "test.txt"
  FILE *fp = fopen("test.txt", "w");
  if (fp == NULL) {
    perror("fopen() error");
    return EXIT_FAILURE;
  }

  // Write some text to the file
  fprintf(fp, "Hello world!\n");

  // Close the file
  fclose(fp);

  // Print the contents of the file
  fp = fopen("test.txt", "r");
  if (fp == NULL) {
    perror("fopen() error");
    return EXIT_FAILURE;
  }

  char buffer[1024];
  while (fgets(buffer, sizeof(buffer), fp) != NULL) {
    printf("%s", buffer);
  }

  // Close the file
  fclose(fp);

  // Delete the file "test.txt"
  if (remove("test.txt") == -1) {
    perror("remove() error");
    return EXIT_FAILURE;
  }

  // Change the current working directory back to the previous directory
  if (chdir("..") == -1) {
    perror("chdir() error");
    return EXIT_FAILURE;
  }

  // Print the current working directory
  printf("Current working directory: %s\n", cwd);

  // Delete the directory "test"
  if (rmdir("test") == -1) {
    perror("rmdir() error");
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}