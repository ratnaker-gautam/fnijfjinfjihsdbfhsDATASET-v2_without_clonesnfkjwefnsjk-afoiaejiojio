//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of a file name
#define MAX_FILE_NAME_SIZE 256

// Define the maximum number of files that can be stored in the file system
#define MAX_FILES 10

// Define the maximum size of a file
#define MAX_FILE_SIZE 1024

// Define the type of a file
typedef struct file {
  char name[MAX_FILE_NAME_SIZE];
  char data[MAX_FILE_SIZE];
  int size;
} file;

// Define the type of the file system
typedef struct file_system {
  file files[MAX_FILES];
  int num_files;
} file_system;

// Create a new file system
file_system* create_file_system() {
  file_system* fs = malloc(sizeof(file_system));
  fs->num_files = 0;
  return fs;
}

// Destroy a file system
void destroy_file_system(file_system* fs) {
  free(fs);
}

// Add a file to the file system
int add_file(file_system* fs, char* name, char* data, int size) {
  if (fs->num_files == MAX_FILES) {
    return -1;
  }

  strcpy(fs->files[fs->num_files].name, name);
  strcpy(fs->files[fs->num_files].data, data);
  fs->files[fs->num_files].size = size;
  fs->num_files++;

  return 0;
}

// Get a file from the file system
file* get_file(file_system* fs, char* name) {
  for (int i = 0; i < fs->num_files; i++) {
    if (strcmp(fs->files[i].name, name) == 0) {
      return &fs->files[i];
    }
  }

  return NULL;
}

// Delete a file from the file system
int delete_file(file_system* fs, char* name) {
  for (int i = 0; i < fs->num_files; i++) {
    if (strcmp(fs->files[i].name, name) == 0) {
      for (int j = i; j < fs->num_files - 1; j++) {
        fs->files[j] = fs->files[j + 1];
      }
      fs->num_files--;
      return 0;
    }
  }

  return -1;
}

// Print the contents of the file system
void print_file_system(file_system* fs) {
  for (int i = 0; i < fs->num_files; i++) {
    printf("%s (%d bytes)\n", fs->files[i].name, fs->files[i].size);
  }
}

// Main function
int main() {
  // Create a new file system
  file_system* fs = create_file_system();

  // Add some files to the file system
  add_file(fs, "file1.txt", "This is the first file.", 22);
  add_file(fs, "file2.txt", "This is the second file.", 23);
  add_file(fs, "file3.txt", "This is the third file.", 24);

  // Print the contents of the file system
  print_file_system(fs);

  // Get a file from the file system
  file* file = get_file(fs, "file2.txt");

  // Print the contents of the file
  printf("Contents of file2.txt:\n%s\n", file->data);

  // Delete a file from the file system
  delete_file(fs, "file3.txt");

  // Print the contents of the file system
  print_file_system(fs);

  // Destroy the file system
  destroy_file_system(fs);

  return 0;
}