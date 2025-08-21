//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 16
#define MAX_FILE_SIZE 1024

char *fs[MAX_FILES];
int fs_size[MAX_FILES];
int num_files = 0;

int main() {
  // Create a new file
  char *filename = "file1.txt";
  int filesize = 100;
  int fd = create_file(filename, filesize);
  if (fd == -1) {
    perror("create_file");
    return EXIT_FAILURE;
  }

  // Write data to the file
  char *data = "Hello, world!";
  int bytes_written = write_file(fd, data, strlen(data));
  if (bytes_written == -1) {
    perror("write_file");
    return EXIT_FAILURE;
  }

  // Read data from the file
  char buffer[100];
  int bytes_read = read_file(fd, buffer, 100);
  if (bytes_read == -1) {
    perror("read_file");
    return EXIT_FAILURE;
  }

  // Close the file
  if (close_file(fd) == -1) {
    perror("close_file");
    return EXIT_FAILURE;
  }

  // Print the data that was read from the file
  printf("%s", buffer);

  return EXIT_SUCCESS;
}

int create_file(char *filename, int filesize) {
  if (num_files >= MAX_FILES) {
    return -1;
  }

  fs[num_files] = malloc(filesize);
  if (fs[num_files] == NULL) {
    return -1;
  }

  fs_size[num_files] = filesize;
  num_files++;

  return num_files - 1;
}

int write_file(int fd, char *data, int length) {
  if (fd < 0 || fd >= num_files) {
    return -1;
  }

  if (length > fs_size[fd]) {
    return -1;
  }

  memcpy(fs[fd], data, length);
  return length;
}

int read_file(int fd, char *buffer, int length) {
  if (fd < 0 || fd >= num_files) {
    return -1;
  }

  if (length > fs_size[fd]) {
    length = fs_size[fd];
  }

  memcpy(buffer, fs[fd], length);
  return length;
}

int close_file(int fd) {
  if (fd < 0 || fd >= num_files) {
    return -1;
  }

  free(fs[fd]);
  fs[fd] = NULL;
  fs_size[fd] = 0;
  num_files--;

  return 0;
}