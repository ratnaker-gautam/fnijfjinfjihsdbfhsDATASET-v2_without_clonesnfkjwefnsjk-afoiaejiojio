//GEMINI-pro DATASET v1.0 Category: File Synchronizer ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>

#define BUF_SIZE 4096

int main(int argc, char **argv) {
  // Check for correct number of arguments
  if (argc != 3) {
    fprintf(stderr, "Usage: %s <source> <destination>\n", argv[0]);
    return EXIT_FAILURE;
  }

  // Open source file
  int src_fd = open(argv[1], O_RDONLY);
  if (src_fd == -1) {
    perror("open(source)");
    return EXIT_FAILURE;
  }

  // Open destination file
  int dst_fd = open(argv[2], O_WRONLY | O_CREAT, 0666);
  if (dst_fd == -1) {
    perror("open(destination)");
    close(src_fd);
    return EXIT_FAILURE;
  }

  // Compare file sizes
  struct stat src_stat;
  struct stat dst_stat;
  if (fstat(src_fd, &src_stat) == -1) {
    perror("fstat(source)");
    close(src_fd);
    close(dst_fd);
    return EXIT_FAILURE;
  }
  if (fstat(dst_fd, &dst_stat) == -1) {
    perror("fstat(destination)");
    close(src_fd);
    close(dst_fd);
    return EXIT_FAILURE;
  }
  if (src_stat.st_size != dst_stat.st_size) {
    // Truncate destination file to match source file size
    if (ftruncate(dst_fd, src_stat.st_size) == -1) {
      perror("ftruncate");
      close(src_fd);
      close(dst_fd);
      return EXIT_FAILURE;
    }
  }

  // Copy data from source to destination
  char buf[BUF_SIZE];
  ssize_t nread;
  while ((nread = read(src_fd, buf, BUF_SIZE)) > 0) {
    if (write(dst_fd, buf, nread) != nread) {
      perror("write");
      close(src_fd);
      close(dst_fd);
      return EXIT_FAILURE;
    }
  }
  if (nread == -1) {
    perror("read");
    close(src_fd);
    close(dst_fd);
    return EXIT_FAILURE;
  }

  // Close files
  close(src_fd);
  close(dst_fd);

  return EXIT_SUCCESS;
}