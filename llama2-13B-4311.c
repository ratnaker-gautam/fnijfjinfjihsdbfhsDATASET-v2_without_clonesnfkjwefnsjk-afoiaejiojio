//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Function to read data from a file
void readData(const char* filePath) {
  // Open the file in read-only mode
  FILE* file = fopen(filePath, "r");
  if (!file) {
    printf("Error: Unable to open file %s\n", filePath);
    return;
  }

  // Read the contents of the file into a string
  char line[1024];
  int numLines = 0;
  while (fgets(line, sizeof(line), file)) {
    numLines++;
  }

  // Print the number of lines read
  printf("File contains %d lines\n", numLines);

  // Close the file
  fclose(file);
}

// Function to write data to a file
void writeData(const char* filePath, const char* data) {
  // Open the file in write-only mode
  FILE* file = fopen(filePath, "w");
  if (!file) {
    printf("Error: Unable to open file %s\n", filePath);
    return;
  }

  // Write the data to the file
  fputs(data, file);

  // Close the file
  fclose(file);
}

int main() {
  // Example usage of file handling functions
  const char* filePath = "example.dat";

  // Read data from the file
  readData(filePath);

  // Write data to the file
  char data[] = "This is some sample data";
  writeData(filePath, data);

  return 0;
}