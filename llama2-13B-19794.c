//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>

#define BUFFER_SIZE 4096

// Function to read a file into a buffer
void read_file(const char *filename, char *buffer) {
  int fd = open(filename, O_RDONLY);
  if (fd == -1) {
    perror("Error opening file");
    return;
  }

  off_t file_size = lseek(fd, 0, SEEK_END);
  if (file_size == -1) {
    perror("Error seeking to end of file");
    close(fd);
    return;
  }

  char *ptr = buffer;
  off_t remaining = file_size;

  while (remaining > 0) {
    off_t bytes_to_read = remaining > BUFFER_SIZE ? BUFFER_SIZE : remaining;
    read(fd, ptr, bytes_to_read);
    remaining -= bytes_to_read;
    ptr += bytes_to_read;
  }

  close(fd);
}

// Function to write a file from a buffer
void write_file(const char *filename, char *buffer) {
  int fd = open(filename, O_CREAT | O_RDWR, 0644);
  if (fd == -1) {
    perror("Error opening file");
    return;
  }

  off_t file_size = lseek(fd, 0, SEEK_END);
  if (file_size == -1) {
    perror("Error seeking to end of file");
    close(fd);
    return;
  }

  off_t remaining = file_size;
  char *ptr = buffer;

  while (remaining > 0) {
    off_t bytes_to_write = remaining > BUFFER_SIZE ? BUFFER_SIZE : remaining;
    write(fd, ptr, bytes_to_write);
    remaining -= bytes_to_write;
    ptr += bytes_to_write;
  }

  close(fd);
}

int main() {
  char buffer[BUFFER_SIZE];
  read_file("example.txt", buffer);
  write_file("output.txt", buffer);

  return 0;
}