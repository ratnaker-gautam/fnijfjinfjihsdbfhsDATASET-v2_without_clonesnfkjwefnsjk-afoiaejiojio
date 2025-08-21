//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_FILE_SIZE 1024*1024
#define MAX_LINE_LENGTH 256

// Function to read a file line by line and print it to the console
void read_file(const char* file_path) {
  int fd = open(file_path, O_RDONLY);
  if (fd == -1) {
    perror("Error opening file");
    return;
  }

  char line[MAX_LINE_LENGTH];
  while (read(fd, line, MAX_LINE_LENGTH) > 0) {
    printf("%s\n", line);
  }

  close(fd);
}

// Function to write a string to a file
void write_string_to_file(const char* file_path, const char* str) {
  int fd = open(file_path, O_WRONLY | O_TRUNC | O_CREAT, 0644);
  if (fd == -1) {
    perror("Error opening file");
    return;
  }

  write(fd, str, strlen(str));
  close(fd);
}

int main() {
  // Example usage of read_file and write_string_to_file functions
  char file_path[] = "example.txt";
  char str[] = "This is a test string";

  // Read the contents of the file
  read_file(file_path);

  // Write the string to the file
  write_string_to_file(file_path, str);

  return 0;
}