//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define BUFFER_SIZE 4096

int main() {
  // Create a file with a unique name
  char *filename = "/tmp/synchronous-file-example";
  int fd = open(filename, O_RDWR | O_CREAT, 0644);
  if (fd == -1) {
    perror("Error opening file");
    return 1;
  }

  // Write some data to the file
  char buffer[BUFFER_SIZE];
  memset(buffer, 'A', BUFFER_SIZE);
  write(fd, buffer, BUFFER_SIZE);

  // Sleep for a bit to simulate I/O waiting
  sleep(1);

  // Read the data back from the file
  read(fd, buffer, BUFFER_SIZE);

  // Check if the data is the same as what we wrote
  if (strncmp(buffer, "AAAAAAAA", BUFFER_SIZE) != 0) {
    perror("Data read from file does not match what was written");
    return 2;
  }

  // Unlink the file
  unlink(filename);

  // Close the file descriptor
  close(fd);

  // Create a new file with the same name and contents
  fd = open(filename, O_RDWR | O_CREAT, 0644);
  if (fd == -1) {
    perror("Error opening file");
    return 3;
  }

  // Write the data to the file again
  write(fd, buffer, BUFFER_SIZE);

  // Sleep for another bit to simulate I/O waiting
  sleep(1);

  // Check if the file still exists
  if (access(filename, F_OK) == -1) {
    perror("File no longer exists");
    return 4;
  }

  // Close the file descriptor
  close(fd);

  // Remove the file
  unlink(filename);

  return 0;
}