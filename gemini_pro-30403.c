//GEMINI-pro DATASET v1.0 Category: System administration ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

int main(int argc, char *argv[]) {
  // Check if the user has provided enough arguments.
  if (argc < 3) {
    fprintf(stderr, "Usage: %s <source file> <destination file>\n", argv[0]);
    return EXIT_FAILURE;
  }

  // Open the source file for reading.
  int fd_source = open(argv[1], O_RDONLY);
  if (fd_source < 0) {
    perror("open");
    return EXIT_FAILURE;
  }

  // Open the destination file for writing.
  int fd_destination = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
  if (fd_destination < 0) {
    perror("open");
    return EXIT_FAILURE;
  }

  // Copy the data from the source file to the destination file.
  char buffer[4096];
  ssize_t bytes_read;
  while ((bytes_read = read(fd_source, buffer, sizeof(buffer))) > 0) {
    if (write(fd_destination, buffer, bytes_read) < 0) {
      perror("write");
      return EXIT_FAILURE;
    }
  }

  // Check for errors.
  if (bytes_read < 0) {
    perror("read");
    return EXIT_FAILURE;
  }

  // Close the files.
  close(fd_source);
  close(fd_destination);

  return EXIT_SUCCESS;
}