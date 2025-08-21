//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_FILE_SIZE 1024 * 1024 * 10
#define MAX_BUFFER_SIZE 1024 * 1024 * 5

// Function to read a file line by line and print it to the console
void read_file(const char *filename) {
  FILE *file = fopen(filename, "r");
  char buffer[MAX_BUFFER_SIZE];
  int bytes_read;

  while ((bytes_read = fread(buffer, 1, MAX_BUFFER_SIZE, file)) > 0) {
    printf("%s", buffer);
  }

  fclose(file);
}

// Function to write a file line by line and print it to the console
void write_file(const char *filename) {
  FILE *file = fopen(filename, "w");
  char buffer[MAX_BUFFER_SIZE];
  int bytes_written;

  while (1) {
    printf("Enter a line: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);
    bytes_written = fwrite(buffer, 1, strlen(buffer), file);

    if (bytes_written < strlen(buffer)) {
      break;
    }
  }

  fclose(file);
}

int main() {
  // Open a file for reading and printing to the console
  read_file("example.txt");

  // Open a file for writing and printing to the console
  write_file("new_example.txt");

  // Create a new file and write some data to it
  char *data = "This is some sample data\n";
  int fd = open("new_example2.txt", O_CREAT | O_RDWR, 0644);
  write(fd, data, strlen(data));
  close(fd);

  // Read the data from the file and print it to the console
  read_file("new_example2.txt");

  return 0;
}