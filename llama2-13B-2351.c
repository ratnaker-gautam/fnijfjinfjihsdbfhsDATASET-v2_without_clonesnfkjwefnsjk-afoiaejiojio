//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to read a file line by line
void readFile(char *filename) {
  FILE *file = fopen(filename, "r");
  char line[100];

  if (file == NULL) {
    printf("Error: Unable to open file %s\n", filename);
    return;
  }

  while (fgets(line, sizeof(line), file) != NULL) {
    printf("%s\n", line);
  }

  fclose(file);
}

// Function to write a file line by line
void writeFile(char *filename) {
  FILE *file = fopen(filename, "w");
  char line[100];

  if (file == NULL) {
    printf("Error: Unable to open file %s\n", filename);
    return;
  }

  printf("Enter lines to be written to file: ");
  while (fgets(line, sizeof(line), stdin) != NULL) {
    fputs(line, file);
    printf("Enter another line or press Enter to finish: ");
  }

  fclose(file);
}

int main() {
  char filename[50];

  // Read a file line by line
  readFile("example.txt");

  // Write a file line by line
  writeFile("new_file.txt");

  return 0;
}