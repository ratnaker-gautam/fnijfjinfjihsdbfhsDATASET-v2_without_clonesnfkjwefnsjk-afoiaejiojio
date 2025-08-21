//GEMINI-pro DATASET v1.0 Category: System administration ; Style: artistic
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

int main() {
  // Open a file descriptor for reading and writing
  int fd = open("myfile.txt", O_RDWR);

  // Check if the file was opened successfully
  if (fd == -1) {
    perror("open");
    exit(1);
  }

  // Write some data to the file
  char *data = "Hello, world!\n";
  ssize_t bytes_written = write(fd, data, strlen(data));

  // Check if the data was written successfully
  if (bytes_written == -1) {
    perror("write");
    exit(1);
  }

  // Seek to the beginning of the file
  off_t offset = lseek(fd, 0, SEEK_SET);

  // Check if the seek was successful
  if (offset == -1) {
    perror("lseek");
    exit(1);
  }

  // Read some data from the file
  char buffer[1024];
  ssize_t bytes_read = read(fd, buffer, sizeof(buffer));

  // Check if the data was read successfully
  if (bytes_read == -1) {
    perror("read");
    exit(1);
  }

  // Print the data to the standard output
  printf("%s", buffer);

  // Close the file descriptor
  close(fd);

  return 0;
}