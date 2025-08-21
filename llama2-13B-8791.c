//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_FILE_SIZE 100000
#define MAX_BUFFER_SIZE 1024

// Function to read a file and print its contents
void read_file(char *file_name) {
  int fd = open(file_name, O_RDONLY);
  char buffer[MAX_BUFFER_SIZE];
  size_t bytes_read;

  // Check if the file exists and is readable
  if (fd == -1 || access(file_name, F_OK) != 0) {
    perror("Error: File not found or not readable");
    return;
  }

  // Read the file contents
  while ((bytes_read = read(fd, buffer, MAX_BUFFER_SIZE)) > 0) {
    printf("%s", buffer);
    // Check if the buffer is full and print a new line if it is
    if (bytes_read == MAX_BUFFER_SIZE) {
      printf("\n");
    }
  }

  // Check if there was an error reading the file
  if (bytes_read == -1) {
    perror("Error: Unable to read file");
  }

  // Close the file descriptor
  close(fd);
}

// Function to write a file and print its contents
void write_file(char *file_name) {
  int fd = open(file_name, O_CREAT | O_TRUNC | O_WRONLY, 0644);
  char buffer[MAX_BUFFER_SIZE];
  size_t bytes_written;

  // Check if the file exists and is writable
  if (fd == -1 || access(file_name, F_OK) != 0) {
    perror("Error: File not found or not writable");
    return;
  }

  // Write the file contents
  printf("Writing file %s... ", file_name);
  while (1) {
    // Read a line of input from the user
    printf("Enter a line: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Check if the user entered a null string
    if (buffer[0] == '\0') {
      break;
    }

    // Write the line to the file
    bytes_written = write(fd, buffer, strlen(buffer));

    // Check if there was an error writing to the file
    if (bytes_written == -1) {
      perror("Error: Unable to write to file");
      break;
    }

    // Print the number of bytes written
    printf("Wrote %ld bytes\n", bytes_written);
  }

  // Close the file descriptor
  close(fd);
}

int main() {
  // Create a list of files to operate on
  char *files[] = {"example1.txt", "example2.txt", "example3.txt"};
  int i;

  // Loop through the list of files and perform operations
  for (i = 0; i < sizeof(files) / sizeof(files[0]); i++) {
    if (access(files[i], F_OK) == 0) {
      // Read the file
      read_file(files[i]);
    } else {
      // Write to the file
      write_file(files[i]);
    }
  }

  return 0;
}