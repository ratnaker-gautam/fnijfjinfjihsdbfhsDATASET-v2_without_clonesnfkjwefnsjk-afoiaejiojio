//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <dirent.h>
#include <unistd.h>

// Function to read a file and print its contents
void read_file(const char *filename) {
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    perror("Error opening file");
    return;
  }

  char buffer[1024];
  while (fgets(buffer, sizeof(buffer), file) != NULL) {
    printf("%s\n", buffer);
  }

  fclose(file);
}

// Function to write a file and print its contents
void write_file(const char *filename) {
  FILE *file = fopen(filename, "w");
  if (file == NULL) {
    perror("Error opening file");
    return;
  }

  char buffer[1024];
  printf("Hello, world! This is a test file.\n");
  fprintf(file, "%s", buffer);

  fclose(file);
}

// Function to delete a file
void delete_file(const char *filename) {
  if (remove(filename) == -1) {
    perror("Error deleting file");
    return;
  }

  printf("File %s deleted successfully\n", filename);
}

int main() {
  // Example usage of file handling functions

  // Read a file
  read_file("example.txt");

  // Write to a file
  write_file("new_file.txt");

  // Delete a file
  delete_file("old_file.txt");

  return 0;
}