//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_NAME_LEN 256
#define MAX_FILE_LEN 1024

// Function to read a file line by line
void readFile(char *filename) {
  int fd = open(filename, O_RDONLY);
  if (fd == -1) {
    perror("Error opening file");
    return;
  }

  char line[MAX_FILE_LEN];
  while (read(fd, line, MAX_FILE_LEN) > 0) {
    printf("%s\n", line);
  }

  close(fd);
}

// Function to write a file line by line
void writeFile(char *filename) {
  int fd = open(filename, O_WRONLY);
  if (fd == -1) {
    perror("Error opening file");
    return;
  }

  char line[MAX_FILE_LEN];
  while (scanf("%255s", line) == 1) {
    write(fd, line, strlen(line));
  }

  close(fd);
}

int main() {
  char filename[MAX_NAME_LEN];
  printf("Enter the name of the file: ");
  scanf("%255s", filename);

  // Read the file line by line
  readFile(filename);

  // Write a new file line by line
  writeFile(filename);

  return 0;
}