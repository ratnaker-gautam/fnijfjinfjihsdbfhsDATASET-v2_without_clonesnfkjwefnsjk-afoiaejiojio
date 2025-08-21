//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to read a file and print its contents
void read_file(const char* file_name) {
  // Open the file in read mode
  FILE* file = fopen(file_name, "r");

  // Check if the file was opened successfully
  if (file == NULL) {
    printf("Error: File not found! 😢\n");
    return;
  }

  // Read the file contents into a string
  char buffer[1024];
  fgets(buffer, 1024, file);

  // Print the file contents
  printf("File contents: %s\n", buffer);

  // Close the file
  fclose(file);
}

// Function to write a file and print its contents
void write_file(const char* file_name) {
  // Open the file in write mode
  FILE* file = fopen(file_name, "w");

  // Check if the file was opened successfully
  if (file == NULL) {
    printf("Error: File not found! 😢\n");
    return;
  }

  // Write some fun content to the file
  fprintf(file, "Hello, world! 🌎\n");

  // Print a success message
  printf("File created successfully! 🎉\n");

  // Close the file
  fclose(file);
}

int main() {
  // Call the read_file function to read a file
  read_file("example.txt");

  // Call the write_file function to write to a file
  write_file("new_file.txt");

  return 0;
}