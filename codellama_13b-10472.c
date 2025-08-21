//Code Llama-13B DATASET v1.0 Category: Metadata Extractor ; Style: grateful
/*
 * C Metadata Extractor Example Program
 *
 * Extracts metadata from a file and prints it to the console.
 *
 * Usage:
 *   ./metadata_extractor <file>
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
  if (argc != 2) {
    printf("Usage: ./metadata_extractor <file>\n");
    return 1;
  }

  char *file = argv[1];

  int fd = open(file, O_RDONLY);
  if (fd == -1) {
    perror("open");
    return 1;
  }

  struct stat st;
  if (fstat(fd, &st) == -1) {
    perror("fstat");
    close(fd);
    return 1;
  }

  char *buf = malloc(BUF_SIZE);
  if (buf == NULL) {
    perror("malloc");
    close(fd);
    return 1;
  }

  int bytes_read = read(fd, buf, BUF_SIZE);
  if (bytes_read == -1) {
    perror("read");
    free(buf);
    close(fd);
    return 1;
  }

  printf("Metadata for %s:\n", file);
  printf("  File size: %ld\n", st.st_size);
  printf("  File type: %s\n", st.st_mode & S_IFMT);
  printf("  Last modified: %s", ctime(&st.st_mtime));

  free(buf);
  close(fd);

  return 0;
}