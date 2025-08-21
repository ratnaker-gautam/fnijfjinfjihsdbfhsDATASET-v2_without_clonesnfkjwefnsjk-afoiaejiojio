//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_NAME_LENGTH 256
#define MAX_FILES 10

// Function to read a file line by line and print it to the console
void read_file(const char *filename) {
  int fd = open(filename, O_RDONLY);
  if (fd == -1) {
    perror("Error opening file");
    return;
  }

  char line[1024];
  while (read(fd, line, sizeof(line)) > 0) {
    printf("%s\n", line);
  }

  close(fd);
}

// Function to write a file line by line and print it to the console
void write_file(const char *filename) {
  int fd = open(filename, O_WRONLY | O_CREAT, 0666);
  if (fd == -1) {
    perror("Error creating file");
    return;
  }

  char line[1024];
  while (1) {
    printf("Enter a line: ");
    fgets(line, sizeof(line), stdin);
    if (line[0] == '\n') {
      break;
    }
    write(fd, line, strlen(line));
  }

  close(fd);
}

int main() {
  // Example 1: Reading a file line by line
  read_file("example1.txt");

  // Example 2: Writing a file line by line
  write_file("example2.txt");

  // Example 3: Reading and Writing a file line by line
  read_file("example3.txt");
  write_file("example3.txt");

  return 0;
}