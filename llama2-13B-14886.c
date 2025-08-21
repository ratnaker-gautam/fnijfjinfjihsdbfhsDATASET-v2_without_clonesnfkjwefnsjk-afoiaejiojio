//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_PATH 256
#define MAX_BUFFER 1024

// Function to read a file and print its contents
void read_file(const char *filename) {
  int fd = open(filename, O_RDONLY);
  if (fd == -1) {
    perror("Error opening file");
    return;
  }

  // Check if the file is a regular file
  struct stat filestat;
  if (fstat(fd, &filestat) == -1) {
    perror("Error statting file");
    close(fd);
    return;
  }

  // If the file is a regular file, read its contents
  if (S_ISREG(filestat.st_mode)) {
    char buffer[MAX_BUFFER];
    size_t bytes_read = read(fd, buffer, MAX_BUFFER);
    if (bytes_read == -1) {
      perror("Error reading file");
      close(fd);
      return;
    }

    // Print the contents of the file
    printf("Contents of %s:\n", filename);
    for (size_t i = 0; i < bytes_read; i++) {
      putchar(buffer[i]);
    }
  } else {
    // If the file is not a regular file, print an error message
    perror("File is not a regular file");
  }

  close(fd);
}

int main() {
  // Example usage of the read_file function
  read_file("example.txt");

  return 0;
}