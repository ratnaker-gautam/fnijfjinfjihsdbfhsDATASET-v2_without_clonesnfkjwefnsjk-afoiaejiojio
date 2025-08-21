//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Custom error codes
#define ERR_INVALID_ARGS 1
#define ERR_FILE_OPEN_FAILED 2
#define ERR_FILE_WRITE_FAILED 3
#define ERR_MEMORY_ALLOCATION_FAILED 4

// Function to print an error message and exit the program
void print_error(int error_code) {
  switch (error_code) {
    case ERR_INVALID_ARGS:
      printf("Invalid arguments provided. Usage: backup <source file> <destination file>\n");
      break;
    case ERR_FILE_OPEN_FAILED:
      printf("Failed to open file.\n");
      break;
    case ERR_FILE_WRITE_FAILED:
      printf("Failed to write to file.\n");
      break;
    case ERR_MEMORY_ALLOCATION_FAILED:
      printf("Failed to allocate memory.\n");
      break;
    default:
      printf("Unknown error occurred.\n");
  }
  exit(error_code);
}

// Function to get the current time as a string
char* get_current_time() {
  time_t timer;
  struct tm* time_info;
  char* time_string = malloc(256);
  time(&timer);
  time_info = localtime(&timer);
  strftime(time_string, 256, "%Y-%m-%d %H:%M:%S", time_info);
  return time_string;
}

// Function to backup a file
int backup_file(char* source_file, char* destination_file) {
  // Open the source file for reading
  FILE* source = fopen(source_file, "rb");
  if (source == NULL) {
    return ERR_FILE_OPEN_FAILED;
  }

  // Create the destination file for writing
  FILE* destination = fopen(destination_file, "wb");
  if (destination == NULL) {
    fclose(source);
    return ERR_FILE_OPEN_FAILED;
  }

  // Get the current time
  char* time_string = get_current_time();
  if (time_string == NULL) {
    fclose(source);
    fclose(destination);
    return ERR_MEMORY_ALLOCATION_FAILED;
  }

  // Write the time string to the destination file
  fwrite(time_string, strlen(time_string), 1, destination);
  free(time_string);

  // Copy the contents of the source file to the destination file
  char buffer[1024];
  size_t bytes_read;
  while ((bytes_read = fread(buffer, 1, 1024, source)) > 0) {
    fwrite(buffer, 1, bytes_read, destination);
  }

  // Close the files
  fclose(source);
  fclose(destination);

  return 0;
}

int main(int argc, char** argv) {
  // Check if the required number of arguments are provided
  if (argc != 3) {
    print_error(ERR_INVALID_ARGS);
  }

  // Backup the file
  int status = backup_file(argv[1], argv[2]);
  if (status != 0) {
    print_error(status);
  }

  // Success!
  printf("File backed up successfully.\n");
  return 0;
}