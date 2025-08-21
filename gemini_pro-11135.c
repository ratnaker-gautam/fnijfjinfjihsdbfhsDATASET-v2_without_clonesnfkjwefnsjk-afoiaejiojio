//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

int main(int argc, char *argv[]) {
  // A custom error code
  enum custom_error_code {
    CUSTOM_ERROR_INVALID_ARGUMENT = 1,
    CUSTOM_ERROR_FILE_NOT_FOUND = 2,
    CUSTOM_ERROR_IO_ERROR = 3
  };

  // A custom error struct
  typedef struct {
    int code;
    char *message;
  } custom_error;

  // A function that creates a custom error
  custom_error create_custom_error(int code, char *message) {
    custom_error error;
    error.code = code;
    error.message = strdup(message);
    return error;
  }

  // A function that checks for a custom error and prints it if one occurs
  void check_custom_error(custom_error error) {
    if (error.code == CUSTOM_ERROR_INVALID_ARGUMENT) {
      fprintf(stderr, "Invalid argument: %s\n", error.message);
    } else if (error.code == CUSTOM_ERROR_FILE_NOT_FOUND) {
      fprintf(stderr, "File not found: %s\n", error.message);
    } else if (error.code == CUSTOM_ERROR_IO_ERROR) {
      fprintf(stderr, "IO error: %s\n", error.message);
    } else {
      fprintf(stderr, "Unknown error: %s\n", error.message);
    }
    free(error.message);
  }

  // A function that reads a file and returns its contents
  char *read_file(char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
      return NULL;
    }
    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    rewind(file);
    char *buffer = malloc(file_size + 1);
    if (buffer == NULL) {
      fclose(file);
      return NULL;
    }
    fread(buffer, file_size, 1, file);
    fclose(file);
    buffer[file_size] = '\0';
    return buffer;
  }

  // Main program logic
  if (argc != 2) {
    check_custom_error(create_custom_error(CUSTOM_ERROR_INVALID_ARGUMENT, "Usage: ./error_handling <filename>"));
    return EXIT_FAILURE;
  }

  char *filename = argv[1];
  char *file_contents = read_file(filename);
  if (file_contents == NULL) {
    check_custom_error(create_custom_error(CUSTOM_ERROR_FILE_NOT_FOUND, strerror(errno)));
    return EXIT_FAILURE;
  }

  // Do something with the file contents

  free(file_contents);

  return EXIT_SUCCESS;
}