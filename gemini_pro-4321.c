//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define BLOCKSIZE 512

int main(int argc, char *argv[]) {
  if (argc != 3) {
    fprintf(stderr, "usage: %s <input file> <output file>\n", argv[0]);
    exit(EXIT_FAILURE);
  }

  // Open the input file
  int fd_in = open(argv[1], O_RDONLY);
  if (fd_in < 0) {
    perror("open");
    exit(EXIT_FAILURE);
  }

  // Open the output file
  int fd_out = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
  if (fd_out < 0) {
    perror("open");
    exit(EXIT_FAILURE);
  }

  // Read the input file in blocks
  char buffer[BLOCKSIZE];
  while (read(fd_in, buffer, BLOCKSIZE) > 0) {
    // Write the buffer to the output file
    if (write(fd_out, buffer, BLOCKSIZE) < 0) {
      perror("write");
      exit(EXIT_FAILURE);
    }
  }

  // Close the input file
  if (close(fd_in) < 0) {
    perror("close");
    exit(EXIT_FAILURE);
  }

  // Close the output file
  if (close(fd_out) < 0) {
    perror("close");
    exit(EXIT_FAILURE);
  }

  return EXIT_SUCCESS;
}