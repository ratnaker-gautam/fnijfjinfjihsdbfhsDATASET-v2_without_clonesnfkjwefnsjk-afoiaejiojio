//GEMINI-pro DATASET v1.0 Category: File Synchronizer ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

// Define the maximum size of the file buffer.
#define BUFFER_SIZE 1024

// Define the usage message.
#define USAGE "Usage: %s <source file> <destination file>\n"

// Main function.
int main(int argc, char *argv[]) {
  // Check the number of arguments.
  if (argc != 3) {
    fprintf(stderr, USAGE, argv[0]);
    return EXIT_FAILURE;
  }

  // Open the source file.
  int source_fd = open(argv[1], O_RDONLY);
  if (source_fd == -1) {
    perror("open");
    return EXIT_FAILURE;
  }

  // Open the destination file.
  int destination_fd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
  if (destination_fd == -1) {
    perror("open");
    return EXIT_FAILURE;
  }

  // Allocate a buffer for the file data.
  char *buffer = malloc(BUFFER_SIZE);
  if (buffer == NULL) {
    perror("malloc");
    return EXIT_FAILURE;
  }

  // Synchronize the files.
  int bytes_read;
  while ((bytes_read = read(source_fd, buffer, BUFFER_SIZE)) > 0) {
    if (write(destination_fd, buffer, bytes_read) != bytes_read) {
      perror("write");
      return EXIT_FAILURE;
    }
  }

  if (bytes_read == -1) {
    perror("read");
    return EXIT_FAILURE;
  }

  // Close the files.
  if (close(source_fd) == -1) {
    perror("close");
    return EXIT_FAILURE;
  }

  if (close(destination_fd) == -1) {
    perror("close");
    return EXIT_FAILURE;
  }

  // Free the buffer.
  free(buffer);

  return EXIT_SUCCESS;
}