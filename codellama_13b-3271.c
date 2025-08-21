//Code Llama-13B DATASET v1.0 Category: System administration ; Style: standalone
/*
 * Example: System Administration Program
 *
 * This program demonstrates how to perform some basic system administration tasks in C.
 * It uses the system() function to execute shell commands and the stat() function to get information about files.
 */

#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

int main() {
  // Display the current working directory
  char cwd[1024];
  if (getcwd(cwd, sizeof(cwd)) != NULL) {
    printf("Current working directory: %s\n", cwd);
  } else {
    perror("getcwd() error");
    return 1;
  }

  // Create a new directory
  if (mkdir("new_dir", 0755) == -1) {
    perror("mkdir() error");
    return 1;
  }

  // Change the current working directory to the new directory
  if (chdir("new_dir") == -1) {
    perror("chdir() error");
    return 1;
  }

  // Display the current working directory again
  if (getcwd(cwd, sizeof(cwd)) != NULL) {
    printf("Current working directory: %s\n", cwd);
  } else {
    perror("getcwd() error");
    return 1;
  }

  // Create a new file
  FILE *fp = fopen("new_file", "w");
  if (fp == NULL) {
    perror("fopen() error");
    return 1;
  }
  fprintf(fp, "This is a new file.\n");
  fclose(fp);

  // Display the file size
  struct stat st;
  if (stat("new_file", &st) == -1) {
    perror("stat() error");
    return 1;
  }
  printf("File size: %ld\n", st.st_size);

  // Remove the new file
  if (remove("new_file") == -1) {
    perror("remove() error");
    return 1;
  }

  // Remove the new directory
  if (rmdir("new_dir") == -1) {
    perror("rmdir() error");
    return 1;
  }

  return 0;
}