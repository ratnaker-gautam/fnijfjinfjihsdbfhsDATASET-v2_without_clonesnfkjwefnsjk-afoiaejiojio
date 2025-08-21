//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of a file
#define MAX_FILE_SIZE 1024

// Define the maximum number of files
#define MAX_FILES 10

// Define the structure of a file
typedef struct file {
  char name[32];
  int size;
  char data[MAX_FILE_SIZE];
} file;

// Define the structure of a directory
typedef struct directory {
  char name[32];
  int num_files;
  file files[MAX_FILES];
} directory;

// Define the structure of the file system
typedef struct file_system {
  directory root;
} file_system;

// Create a new file system
file_system* create_file_system() {
  file_system* fs = (file_system*)malloc(sizeof(file_system));
  strcpy(fs->root.name, "/");
  fs->root.num_files = 0;
  return fs;
}

// Mount the file system
void mount_file_system(file_system* fs) {
  printf("File system mounted successfully!\n");
}

// Unmount the file system
void unmount_file_system(file_system* fs) {
  printf("File system unmounted successfully!\n");
}

// Create a new directory
directory* create_directory(file_system* fs, char* name) {
  if (fs->root.num_files >= MAX_FILES) {
    printf("Error: Maximum number of files reached!\n");
    return NULL;
  }

  directory* dir = &fs->root.files[fs->root.num_files++];
  strcpy(dir->name, name);
  dir->num_files = 0;
  return dir;
}

// Create a new file
file* create_file(directory* dir, char* name, int size) {
  if (dir->num_files >= MAX_FILES) {
    printf("Error: Maximum number of files reached!\n");
    return NULL;
  }

  file* f = &dir->files[dir->num_files++];
  strcpy(f->name, name);
  f->size = size;
  return f;
}

// Write data to a file
void write_file(file* f, char* data, int size) {
  if (f->size < size) {
    printf("Error: File size is too small!\n");
    return;
  }

  memcpy(f->data, data, size);
}

// Read data from a file
void read_file(file* f) {
  printf("%s\n", f->data);
}

// List the files in a directory
void list_files(directory* dir) {
  for (int i = 0; i < dir->num_files; i++) {
    printf("%s\n", dir->files[i].name);
  }
}

// Delete a file
void delete_file(directory* dir, char* name) {
  for (int i = 0; i < dir->num_files; i++) {
    if (strcmp(dir->files[i].name, name) == 0) {
      for (int j = i + 1; j < dir->num_files; j++) {
        dir->files[j - 1] = dir->files[j];
      }
      dir->num_files--;
      return;
    }
  }

  printf("Error: File not found!\n");
}

// Delete a directory
void delete_directory(file_system* fs, char* name) {
  for (int i = 0; i < fs->root.num_files; i++) {
    if (strcmp(fs->root.files[i].name, name) == 0) {
      for (int j = i + 1; j < fs->root.num_files; j++) {
        fs->root.files[j - 1] = fs->root.files[j];
      }
      fs->root.num_files--;
      return;
    }
  }

  printf("Error: Directory not found!\n");
}

// Main function
int main() {
  // Create a new file system
  file_system* fs = create_file_system();

  // Mount the file system
  mount_file_system(fs);

  // Create a new directory
  directory* dir = create_directory(fs, "Documents");

  // Create a new file
  file* f = create_file(dir, "file1.txt", 1024);

  // Write data to the file
  write_file(f, "Hello, world!", 12);

  // Read data from the file
  read_file(f);

  // List the files in the directory
  list_files(dir);

  // Delete the file
  delete_file(dir, "file1.txt");

  // Delete the directory
  delete_directory(fs, "Documents");

  // Unmount the file system
  unmount_file_system(fs);

  return 0;
}