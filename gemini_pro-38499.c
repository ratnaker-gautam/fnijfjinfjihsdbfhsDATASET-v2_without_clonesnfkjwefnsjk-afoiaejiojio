//GEMINI-pro DATASET v1.0 Category: System administration ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

int main(int argc, char *argv[])
{
  // Check if the user has provided enough arguments
  if (argc < 2) {
    printf("Usage: %s <file_name>\n", argv[0]);
    exit(EXIT_FAILURE);
  }

  // Open the file specified by the user
  int fd = open(argv[1], O_RDWR | O_CREAT, S_IRUSR | S_IWUSR);
  if (fd == -1) {
    perror("open");
    exit(EXIT_FAILURE);
  }

  // Get the current file size
  struct stat file_stat;
  if (fstat(fd, &file_stat) == -1) {
    perror("fstat");
    exit(EXIT_FAILURE);
  }

  // Write some data to the file
  const char *data = "Hello, world!\n";
  if (write(fd, data, strlen(data)) == -1) {
    perror("write");
    exit(EXIT_FAILURE);
  }

  // Truncate the file to the current file size
  if (ftruncate(fd, file_stat.st_size) == -1) {
    perror("ftruncate");
    exit(EXIT_FAILURE);
  }

  // Close the file
  if (close(fd) == -1) {
    perror("close");
    exit(EXIT_FAILURE);
  }

  return EXIT_SUCCESS;
}