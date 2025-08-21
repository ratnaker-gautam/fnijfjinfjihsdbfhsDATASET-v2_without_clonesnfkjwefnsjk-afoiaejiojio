//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME 256
#define MAX_LINE_LENGTH 1024

// Function to read a file line by line and print it to the console
void readFile(const char *file_name) {
  FILE *file = fopen(file_name, "r");
  char line[MAX_LINE_LENGTH];

  if (file == NULL) {
    printf("Error: unable to open file %s\n", file_name);
    return;
  }

  while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
    printf("%s\n", line);
  }

  fclose(file);
}

// Function to write a file line by line
void writeFile(const char *file_name) {
  FILE *file = fopen(file_name, "w");
  char line[MAX_LINE_LENGTH];

  if (file == NULL) {
    printf("Error: unable to open file %s\n", file_name);
    return;
  }

  printf("Enter lines to be written to the file:\n");

  while (fgets(line, MAX_LINE_LENGTH, stdin) != NULL) {
    fputs(line, file);
    printf("Line written successfully\n");
  }

  fclose(file);
}

int main() {
  // Example usage of readFile and writeFile functions
  char file_name[] = "gratitude.txt";

  // Read the file line by line and print it to the console
  readFile(file_name);

  // Write a new file line by line
  writeFile(file_name);

  return 0;
}