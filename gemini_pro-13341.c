//GEMINI-pro DATASET v1.0 Category: System administration ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

int main() {
  // Open the file "test.txt" in read-only mode.
  int fd = open("test.txt", O_RDONLY);
  if (fd == -1) {
    perror("open");
    return EXIT_FAILURE;
  }

  // Get the file size.
  struct stat statbuf;
  if (fstat(fd, &statbuf) == -1) {
    perror("fstat");
    close(fd);
    return EXIT_FAILURE;
  }

  // Allocate a buffer to hold the file contents.
  char *buffer = malloc(statbuf.st_size);
  if (buffer == NULL) {
    perror("malloc");
    close(fd);
    return EXIT_FAILURE;
  }

  // Read the file contents into the buffer.
  ssize_t bytes_read = read(fd, buffer, statbuf.st_size);
  if (bytes_read == -1) {
    perror("read");
    free(buffer);
    close(fd);
    return EXIT_FAILURE;
  }

  // Close the file.
  if (close(fd) == -1) {
    perror("close");
    free(buffer);
    return EXIT_FAILURE;
  }

  // Print the file contents to the standard output.
  printf("%s", buffer);

  // Free the buffer.
  free(buffer);

  return EXIT_SUCCESS;
}