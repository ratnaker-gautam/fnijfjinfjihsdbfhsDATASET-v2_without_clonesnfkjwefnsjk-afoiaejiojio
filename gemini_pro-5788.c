//GEMINI-pro DATASET v1.0 Category: File handling ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of the file buffer
#define MAX_BUFFER_SIZE 1024

// Define the file name
#define FILE_NAME "test.txt"

// Define the function to read the file
int readFile(char *fileName) {
  // Open the file for reading
  FILE *file = fopen(fileName, "r");
  if (file == NULL) {
    // Print an error message and exit the program
    printf("Error opening file %s\n", fileName);
    exit(1);
  }

  // Read the file into a buffer
  char buffer[MAX_BUFFER_SIZE];
  while (fgets(buffer, MAX_BUFFER_SIZE, file) != NULL) {
    // Print the buffer to the console
    printf("%s", buffer);
  }

  // Close the file
  fclose(file);

  return 0;
}

// Define the function to write to the file
int writeFile(char *fileName) {
  // Open the file for writing
  FILE *file = fopen(fileName, "w");
  if (file == NULL) {
    // Print an error message and exit the program
    printf("Error opening file %s\n", fileName);
    exit(1);
  }

  // Write the buffer to the file
  char buffer[] = "stringTest";
  fputs(buffer, file);
  // Close the file
  fclose(file);

  return 0;
}

// Define the main function
int main() {
  // Read the file
  readFile(FILE_NAME);
  writeFile(FILE_NAME);
  return 0;
}