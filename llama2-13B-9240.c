//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_NAME_LEN 256
#define MAX_LINE_LEN 1024

// Function to read a file and print its contents
void print_file_contents(const char *filename) {
  int fd;
  char buffer[MAX_LINE_LEN];
  size_t len;

  // Open the file in read mode
  fd = open(filename, O_RDONLY);
  if (fd == -1) {
    perror("Error opening file");
    return;
  }

  // Read the file line by line
  while ((len = read(fd, buffer, MAX_LINE_LEN)) > 0) {
    printf("%s\n", buffer);
  }

  // Check for EOF
  if (len == 0) {
    printf("End of file reached\n");
  }

  // Close the file
  close(fd);
}

// Function to write a file and print its contents
void print_file_modified(const char *filename) {
  int fd;
  char buffer[MAX_LINE_LEN];
  size_t len;

  // Open the file in write mode
  fd = open(filename, O_RDWR);
  if (fd == -1) {
    perror("Error opening file");
    return;
  }

  // Read the file line by line
  while ((len = read(fd, buffer, MAX_LINE_LEN)) > 0) {
    printf("%s\n", buffer);
    // Modify the contents of the file
    buffer[len - 1] = buffer[len - 1] + 1;
    write(fd, buffer, len);
  }

  // Check for EOF
  if (len == 0) {
    printf("End of file reached\n");
  }

  // Close the file
  close(fd);
}

int main() {
  // Example 1: Reading a file and printing its contents
  print_file_contents("example1.txt");

  // Example 2: Writing to a file and printing its modified contents
  print_file_modified("example2.txt");

  return 0;
}