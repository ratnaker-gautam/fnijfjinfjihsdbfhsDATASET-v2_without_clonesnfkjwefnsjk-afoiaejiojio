//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define an error code type
typedef enum {
  SUCCESS,
  ERR_INVALID_ARGUMENT,
  ERR_OUT_OF_MEMORY,
  ERR_FILE_NOT_FOUND,
  ERR_IO_ERROR,
  ERR_OTHER
} error_code;

// Define an error handling function
error_code handle_error(error_code err) {
  switch (err) {
    case SUCCESS:
      printf("No error occurred.\n");
      return SUCCESS;
    case ERR_INVALID_ARGUMENT:
      printf("Invalid argument passed to function.\n");
      return ERR_INVALID_ARGUMENT;
    case ERR_OUT_OF_MEMORY:
      printf("Out of memory.\n");
      return ERR_OUT_OF_MEMORY;
    case ERR_FILE_NOT_FOUND:
      printf("File not found.\n");
      return ERR_FILE_NOT_FOUND;
    case ERR_IO_ERROR:
      printf("I/O error occurred.\n");
      return ERR_IO_ERROR;
    case ERR_OTHER:
      printf("An unknown error occurred.\n");
      return ERR_OTHER;
  }

  return ERR_OTHER;
}

// Define a function that may generate an error
error_code generate_error(int x) {
  if (x == 0) {
    return ERR_INVALID_ARGUMENT;
  } else if (x < 0) {
    return ERR_OUT_OF_MEMORY;
  } else {
    return SUCCESS;
  }
}

int main() {
  // Generate an error and handle it
  error_code err = generate_error(-1);
  handle_error(err);

  return 0;
}