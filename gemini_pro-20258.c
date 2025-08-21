//GEMINI-pro DATASET v1.0 Category: System administration ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <dirent.h>
#include <string.h>

// Function to print a directory listing
void list_directory(const char *dir_name) {
  DIR *dir = opendir(dir_name);
  if (dir == NULL) {
    perror("opendir");
    return;
  }
  struct dirent *entry;
  while ((entry = readdir(dir)) != NULL) {
    printf("%s\n", entry->d_name);
  }
  closedir(dir);
}

// Function to create a new file
void create_file(const char *file_name) {
  FILE *file = fopen(file_name, "w");
  if (file == NULL) {
    perror("fopen");
    return;
  }
  fprintf(file, "Hello, world!\n");
  fclose(file);
}

// Function to delete a file
void delete_file(const char *file_name) {
  if (remove(file_name) != 0) {
    perror("remove");
    return;
  }
}

// Function to copy a file
void copy_file(const char *src_file_name, const char *dst_file_name) {
  FILE *src_file = fopen(src_file_name, "r");
  if (src_file == NULL) {
    perror("fopen");
    return;
  }
  FILE *dst_file = fopen(dst_file_name, "w");
  if (dst_file == NULL) {
    fclose(src_file);
    perror("fopen");
    return;
  }
  char buffer[1024];
  size_t bytes_read;
  while ((bytes_read = fread(buffer, 1, sizeof(buffer), src_file)) > 0) {
    fwrite(buffer, 1, bytes_read, dst_file);
  }
  fclose(src_file);
  fclose(dst_file);
}

// Main function
int main() {
  // List the current directory
  printf("Current directory:\n");
  list_directory(".");

  // Create a new file
  printf("Creating a new file named \"hello.txt\":\n");
  create_file("hello.txt");

  // Copy the new file to another file
  printf("Copying \"hello.txt\" to \"hello2.txt\":\n");
  copy_file("hello.txt", "hello2.txt");

  // Delete the original file
  printf("Deleting \"hello.txt\":\n");
  delete_file("hello.txt");

  // List the current directory again
  printf("Current directory:\n");
  list_directory(".");

  return 0;
}