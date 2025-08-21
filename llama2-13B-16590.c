//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum file size (in bytes) to be handled
#define MAX_FILE_SIZE 100000

// Define the file name to be used for testing
#define TEST_FILE_NAME "test.txt"

// Function to read a file line by line
void readFile(const char* filePath) {
  // Open the file in read-only mode
  FILE* file = fopen(filePath, "r");

  // Check if the file was opened successfully
  if (file == NULL) {
    printf("Error: Unable to open file %s\n", filePath);
    return;
  }

  // Read the file line by line
  char line[1024];
  while (fgets(line, 1024, file) != NULL) {
    // Print the line to the console
    printf("%s\n", line);
  }

  // Close the file
  fclose(file);
}

// Function to write a file line by line
void writeFile(const char* filePath) {
  // Open the file in write-only mode
  FILE* file = fopen(filePath, "w");

  // Check if the file was opened successfully
  if (file == NULL) {
    printf("Error: Unable to open file %s\n", filePath);
    return;
  }

  // Write the file line by line
  char line[1024];
  while (fgets(line, 1024, stdin) != NULL) {
    // Print the line to the file
    fputs(line, file);
  }

  // Close the file
  fclose(file);
}

// Function to append a line to a file
void appendFile(const char* filePath) {
  // Open the file in append-only mode
  FILE* file = fopen(filePath, "a");

  // Check if the file was opened successfully
  if (file == NULL) {
    printf("Error: Unable to open file %s\n", filePath);
    return;
  }

  // Read a line from the console
  char line[1024];
  if (fgets(line, 1024, stdin) != NULL) {
    // Print the line to the file
    fputs(line, file);
  }

  // Close the file
  fclose(file);
}

int main() {
  // Test the file reading function
  readFile(TEST_FILE_NAME);

  // Test the file writing function
  writeFile(TEST_FILE_NAME);

  // Test the file appending function
  appendFile(TEST_FILE_NAME);

  return 0;
}