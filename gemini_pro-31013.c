//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <time.h>

#define BUF_SIZE 4096

int main(int argc, char *argv[]) {
  if (argc < 3) {
    fprintf(stderr, "Usage: %s <source file> <destination file>\n", argv[0]);
    return 1;
  }

  char *source_file = argv[1];
  char *destination_file = argv[2];

  // Open the source file for reading.
  int source_fd = open(source_file, O_RDONLY);
  if (source_fd == -1) {
    perror("open");
    return 1;
  }

  // Open the destination file for writing.
  int destination_fd = open(destination_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
  if (destination_fd == -1) {
    perror("open");
    return 1;
  }

  // Allocate a buffer for reading and writing data.
  char buf[BUF_SIZE];

  // Read data from the source file and write it to the destination file.
  while (1) {
    ssize_t bytes_read = read(source_fd, buf, BUF_SIZE);
    if (bytes_read == -1) {
      perror("read");
      return 1;
    } else if (bytes_read == 0) {
      break;
    }

    ssize_t bytes_written = write(destination_fd, buf, bytes_read);
    if (bytes_written == -1) {
      perror("write");
      return 1;
    }
  }

  // Close the source and destination files.
  close(source_fd);
  close(destination_fd);

  return 0;
}