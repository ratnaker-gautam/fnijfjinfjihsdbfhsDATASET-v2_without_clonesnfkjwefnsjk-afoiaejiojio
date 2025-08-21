//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of a file
#define MAX_FILE_SIZE 1024

// Define the maximum number of files
#define MAX_FILES 10

// Define the structure of a file
typedef struct file {
  char name[256];
  int size;
  char data[MAX_FILE_SIZE];
} file_t;

// Define the structure of a directory
typedef struct directory {
  char name[256];
  file_t files[MAX_FILES];
  int num_files;
} directory_t;

// Define the structure of a file system
typedef struct file_system {
  directory_t directories[MAX_FILES];
  int num_directories;
} file_system_t;

// Create a new file system
file_system_t* create_file_system() {
  file_system_t* fs = malloc(sizeof(file_system_t));
  fs->num_directories = 0;
  return fs;
}

// Create a new directory
directory_t* create_directory(file_system_t* fs, char* name) {
  if (fs->num_directories >= MAX_FILES) {
    return NULL;
  }
  directory_t* dir = malloc(sizeof(directory_t));
  strcpy(dir->name, name);
  dir->num_files = 0;
  fs->directories[fs->num_directories++] = *dir;
  return dir;
}

// Create a new file
file_t* create_file(directory_t* dir, char* name, int size) {
  if (dir->num_files >= MAX_FILES) {
    return NULL;
  }
  file_t* file = malloc(sizeof(file_t));
  strcpy(file->name, name);
  file->size = size;
  dir->files[dir->num_files++] = *file;
  return file;
}

// Read a file
int read_file(file_t* file, char* buffer) {
  memcpy(buffer, file->data, file->size);
  return file->size;
}

// Write a file
int write_file(file_t* file, char* buffer, int size) {
  if (size > MAX_FILE_SIZE) {
    return -1;
  }
  memcpy(file->data, buffer, size);
  file->size = size;
  return size;
}

// Delete a file
int delete_file(directory_t* dir, char* name) {
  for (int i = 0; i < dir->num_files; i++) {
    if (strcmp(dir->files[i].name, name) == 0) {
      dir->files[i] = dir->files[dir->num_files - 1];
      dir->num_files--;
      return 0;
    }
  }
  return -1;
}

// Delete a directory
int delete_directory(file_system_t* fs, char* name) {
  for (int i = 0; i < fs->num_directories; i++) {
    if (strcmp(fs->directories[i].name, name) == 0) {
      fs->directories[i] = fs->directories[fs->num_directories - 1];
      fs->num_directories--;
      return 0;
    }
  }
  return -1;
}

// Print the file system
void print_file_system(file_system_t* fs) {
  for (int i = 0; i < fs->num_directories; i++) {
    printf("Directory: %s\n", fs->directories[i].name);
    for (int j = 0; j < fs->directories[i].num_files; j++) {
      printf("  File: %s, Size: %d\n", fs->directories[i].files[j].name, fs->directories[i].files[j].size);
    }
  }
}

// Main function
int main() {
  // Create a new file system
  file_system_t* fs = create_file_system();

  // Create a new directory
  directory_t* dir1 = create_directory(fs, "dir1");

  // Create a new file
  file_t* file1 = create_file(dir1, "file1.txt", 1024);

  // Write to the file
  char* buffer = "Hello, world!";
  write_file(file1, buffer, strlen(buffer));

  // Read from the file
  char* buffer2 = malloc(1024);
  read_file(file1, buffer2);

  // Print the buffer
  printf("%s\n", buffer2);

  // Delete the file
  delete_file(dir1, "file1.txt");

  // Delete the directory
  delete_directory(fs, "dir1");

  // Print the file system
  print_file_system(fs);

  return 0;
}