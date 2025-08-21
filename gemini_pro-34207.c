//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: enthusiastic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// File System operations
int fs_create(char *filename) {
  // Simulate creating a new file
  printf("Creating file: %s\n", filename);
  return 1;  // Success
}

int fs_delete(char *filename) {
  // Simulate deleting a file
  printf("Deleting file: %s\n", filename);
  return 1;  // Success
}

int fs_write(char *filename, char *data, int size) {
  // Simulate writing data to a file
  printf("Writing %d bytes to file: %s\n", size, filename);
  return size;  // Number of bytes written
}

int fs_read(char *filename, char *buffer, int size) {
  // Simulate reading data from a file
  printf("Reading %d bytes from file: %s\n", size, filename);
  strcpy(buffer, "Hello, world!");  // Sample data
  return strlen(buffer);  // Number of bytes read
}

// File System API
int main() {
  // Create a new file
  int success = fs_create("file1.txt");
  if (success) {
    printf("File created successfully!\n");
  }

  // Write data to the file
  success = fs_write("file1.txt", "This is some data", 16);
  if (success) {
    printf("Data written successfully!\n");
  }

  // Read data from the file
  char buffer[100];
  success = fs_read("file1.txt", buffer, 100);
  if (success > 0) {
    printf("Data read successfully: %s\n", buffer);
  }

  // Delete the file
  success = fs_delete("file1.txt");
  if (success) {
    printf("File deleted successfully!\n");
  }

  return 0;
}