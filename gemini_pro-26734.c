//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

// Define a custom error type
typedef enum {
  NO_ERROR,
  FILE_NOT_FOUND,
  INVALID_ARGUMENT,
  MEMORY_ALLOCATION_FAILED
} ErrorType;

// Define a custom error structure
typedef struct {
  ErrorType type;
  const char *message;
} Error;

// Create a function to handle errors
void handle_error(Error error) {
  switch (error.type) {
    case NO_ERROR:
      // No error occurred
      break;
    case FILE_NOT_FOUND:
      // The specified file could not be found
      fprintf(stderr, "Error: File not found\n");
      break;
    case INVALID_ARGUMENT:
      // An invalid argument was passed to a function
      fprintf(stderr, "Error: Invalid argument\n");
      break;
    case MEMORY_ALLOCATION_FAILED:
      // Memory allocation failed
      fprintf(stderr, "Error: Memory allocation failed\n");
      break;
    default:
      // An unknown error occurred
      fprintf(stderr, "Error: Unknown error occurred\n");
  }
}

// Create a function to open a file
Error open_file(const char *filename) {
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    return (Error){FILE_NOT_FOUND, "File not found"};
  }
  fclose(file);
  return (Error){NO_ERROR, NULL};
}

// Create a function to do something that might fail
Error do_something(int value) {
  if (value == 0) {
    return (Error){INVALID_ARGUMENT, "Invalid argument"};
  }
  // ...
  return (Error){NO_ERROR, NULL};
}

int main() {
  // Open a file
  Error error = open_file("myfile.txt");
  if (error.type != NO_ERROR) {
    handle_error(error);
    return 1;
  }

  // Do something that might fail
  error = do_something(0);
  if (error.type != NO_ERROR) {
    handle_error(error);
    return 1;
  }

  // ...

  return 0;
}