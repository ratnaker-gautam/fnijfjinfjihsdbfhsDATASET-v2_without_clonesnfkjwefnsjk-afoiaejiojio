//GEMINI-pro DATASET v1.0 Category: File handling ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/mman.h>

#define BUF_SIZE 4096

int main(int argc, char** argv) {
  if (argc < 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    return EXIT_FAILURE;
  }

  // Open the file for reading and writing
  int fd = open(argv[1], O_RDWR);
  if (fd == -1) {
    perror("open");
    return EXIT_FAILURE;
  }

  // Get the file size
  struct stat st;
  if (fstat(fd, &st) == -1) {
    perror("fstat");
    close(fd);
    return EXIT_FAILURE;
  }

  // Map the file into memory
  void* addr = mmap(NULL, st.st_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
  if (addr == MAP_FAILED) {
    perror("mmap");
    close(fd);
    return EXIT_FAILURE;
  }

  // Read the file contents into a buffer
  char* buf = malloc(BUF_SIZE);
  if (buf == NULL) {
    perror("malloc");
    munmap(addr, st.st_size);
    close(fd);
    return EXIT_FAILURE;
  }

  int bytes_read;
  while ((bytes_read = read(fd, buf, BUF_SIZE)) > 0) {
    // Write the buffer to the file
    if (write(fd, buf, bytes_read) == -1) {
      perror("write");
      munmap(addr, st.st_size);
      close(fd);
      return EXIT_FAILURE;
    }
  }

  if (bytes_read == -1) {
    perror("read");
    munmap(addr, st.st_size);
    close(fd);
    return EXIT_FAILURE;
  }

  // Unmap the file from memory
  if (munmap(addr, st.st_size) == -1) {
    perror("munmap");
    close(fd);
    return EXIT_FAILURE;
  }

  // Close the file
  if (close(fd) == -1) {
    perror("close");
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}