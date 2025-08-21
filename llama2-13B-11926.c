//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_FILE_SIZE 1024 * 1024 * 10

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

// Function to write a string to a file
void write_string_to_file(const char *filename, const char *string) {
  int fd = open(filename, O_WRONLY | O_CREAT, 0644);
  if (fd == -1) {
    perror("Error creating file");
    return;
  }

  size_t len = strlen(string);
  write(fd, string, len);
  close(fd);
}

// Function to append a string to a file
void append_string_to_file(const char *filename, const char *string) {
  int fd = open(filename, O_WRONLY | O_APPEND, 0644);
  if (fd == -1) {
    perror("Error opening file");
    return;
  }

  size_t len = strlen(string);
  write(fd, string, len);
  close(fd);
}

int main() {
  // Example 1: Reading a file line by line and printing it to the console
  read_file("example.txt");

  // Example 2: Writing a string to a file
  char *string = "This is a test string";
  write_string_to_file("example2.txt", string);

  // Example 3: Appending a string to a file
  char *append_string = "This is an append string";
  append_string_to_file("example3.txt", append_string);

  return 0;
}