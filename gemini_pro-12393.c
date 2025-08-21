//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define an error code
enum error_code {
  ERR_SUCCESS = 0,
  ERR_INVALID_ARGUMENT = 1,
  ERR_MEMORY_ALLOCATION_FAILED = 2,
  ERR_FILE_OPEN_FAILED = 3,
  ERR_FILE_READ_FAILED = 4,
  ERR_FILE_WRITE_FAILED = 5,
  ERR_UNKNOWN = 99
};

// Define an error message
const char *error_messages[] = {
  "Success",
  "Invalid argument",
  "Memory allocation failed",
  "File open failed",
  "File read failed",
  "File write failed",
  "Unknown error"
};

// Function to print an error message
void print_error(enum error_code error) {
  if (error < 0 || error >= ERR_UNKNOWN) {
    printf("Invalid error code: %d\n", error);
  } else {
    printf("Error: %s\n", error_messages[error]);
  }
}

// Function to open a file
FILE *open_file(const char *filename, const char *mode) {
  FILE *file = fopen(filename, mode);
  if (file == NULL) {
    print_error(ERR_FILE_OPEN_FAILED);
    return NULL;
  }
  return file;
}

// Function to read a file
int read_file(FILE *file, char *buffer, size_t size) {
  if (fread(buffer, size, 1, file) != 1) {
    print_error(ERR_FILE_READ_FAILED);
    return -1;
  }
  return 0;
}

// Function to write a file
int write_file(FILE *file, const char *buffer, size_t size) {
  if (fwrite(buffer, size, 1, file) != 1) {
    print_error(ERR_FILE_WRITE_FAILED);
    return -1;
  }
  return 0;
}

// Function to close a file
int close_file(FILE *file) {
  if (fclose(file) != 0) {
    print_error(ERR_FILE_WRITE_FAILED);
    return -1;
  }
  return 0;
}

// Main function
int main() {
  // Open a file
  FILE *file = open_file("test.txt", "r");
  if (file == NULL) {
    return EXIT_FAILURE;
  }

  // Read the file
  char buffer[1024];
  if (read_file(file, buffer, sizeof(buffer)) != 0) {
    close_file(file);
    return EXIT_FAILURE;
  }

  // Write the file
  if (write_file(file, buffer, sizeof(buffer)) != 0) {
    close_file(file);
    return EXIT_FAILURE;
  }

  // Close the file
  if (close_file(file) != 0) {
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}