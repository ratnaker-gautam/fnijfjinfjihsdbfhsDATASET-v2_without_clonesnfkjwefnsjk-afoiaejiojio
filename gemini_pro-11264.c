//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <time.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
  if (argc != 3) {
    fprintf(stderr, "Usage: %s <source file> <destination file>\n", argv[0]);
    return EXIT_FAILURE;
  }

  // Open the source file for reading
  int fd_source = open(argv[1], O_RDONLY);
  if (fd_source == -1) {
    perror("open");
    return EXIT_FAILURE;
  }

  // Open the destination file for writing
  int fd_destination = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
  if (fd_destination == -1) {
    perror("open");
    return EXIT_FAILURE;
  }

  // Create a buffer for reading and writing
  char buffer[BUFFER_SIZE];

  // Read data from the source file
  int bytes_read;
  while ((bytes_read = read(fd_source, buffer, BUFFER_SIZE)) > 0) {
    // Write data to the destination file
    if (write(fd_destination, buffer, bytes_read) == -1) {
      perror("write");
      return EXIT_FAILURE;
    }
  }

  // Close the files
  if (close(fd_source) == -1) {
    perror("close");
    return EXIT_FAILURE;
  }
  if (close(fd_destination) == -1) {
    perror("close");
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}