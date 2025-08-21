//MISTRAL-7B DATASET v1.0 Category: Error handling ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define MAX_BUF_SIZE 1024

int main(int argc, char *argv[]) {
  int fd;
  char buf[MAX_BUF_SIZE];
  char *filename;
  size_t len;

  if (argc < 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    exit(EXIT_FAILURE);
  }

  filename = argv[1];

  fd = open(filename, O_RDONLY);
  if (fd < 0) {
    perror("Error opening file");
    exit(EXIT_FAILURE);
  }

  len = read(fd, buf, MAX_BUF_SIZE - 1);
  if (len < 0) {
    perror("Error reading file");
    close(fd);
    exit(EXIT_FAILURE);
  }

  buf[len] = '\0';
  printf("File contents:\n%s\n", buf);

  close(fd);

  // Brave error handling - trying to write to a non-existent file
  fd = open("non-existent-file.txt", O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
  if (fd < 0) {
    fprintf(stderr, "Could not open file for writing: ");
    perror("");
    exit(EXIT_FAILURE);
  }

  printf("Writing to file...\n");
  len = write(fd, "Hello, World!", strlen("Hello, World!"));
  if (len < 0) {
    perror("Error writing to file");
    close(fd);
    exit(EXIT_FAILURE);
  }

  printf("Successfully wrote to file.\n");
  close(fd);

  return EXIT_SUCCESS;
}