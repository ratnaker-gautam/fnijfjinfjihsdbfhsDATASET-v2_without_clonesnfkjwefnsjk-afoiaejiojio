//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to read a file into a string
char* readFile(const char* filename) {
  // Create a buffer to store the file contents
  char buffer[1024];

  // Open the file in read-only mode
  FILE* file = fopen(filename, "r");

  // Check if the file opened successfully
  if (file == NULL) {
    // Oh no! The file couldn't be opened! 😱
    printf("Error: Could not open file %s\n", filename);
    return NULL;
  }

  // Read the file contents into the buffer
  fread(buffer, 1, 1024, file);

  // Close the file
  fclose(file);

  // Return the buffer contents as a string
  return buffer;
}

// Function to write a string to a file
void writeFile(const char* filename, const char* contents) {
  // Open the file in write-only mode
  FILE* file = fopen(filename, "w");

  // Check if the file opened successfully
  if (file == NULL) {
    // Oh no! The file couldn't be opened! 😱
    printf("Error: Could not open file %s\n", filename);
    return;
  }

  // Write the contents to the file
  fwrite(contents, 1, strlen(contents), file);

  // Close the file
  fclose(file);
}

int main() {
  // Read a file into a string
  char* contents = readFile("example.txt");

  // Print the contents of the file
  printf("The contents of example.txt are:\n%s\n", contents);

  // Write a new string to the file
  char newContents[] = "This is a new contents! 😱";
  writeFile("example.txt", newContents);

  // Print a message to the user
  printf("The file example.txt has been updated! 🎉\n");

  return 0;
}