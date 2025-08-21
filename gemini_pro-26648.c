//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of a file name
#define MAX_FILE_NAME_SIZE 256

// Define the maximum number of files in a directory
#define MAX_FILES_PER_DIRECTORY 10

// Define the maximum size of a file
#define MAX_FILE_SIZE 1024

// Define the file system structure
typedef struct {
  char name[MAX_FILE_NAME_SIZE];
  int size;
  char data[MAX_FILE_SIZE];
} File;

// Define the directory structure
typedef struct {
  char name[MAX_FILE_NAME_SIZE];
  File files[MAX_FILES_PER_DIRECTORY];
  int num_files;
} Directory;

// Define the file system
Directory file_system[10];
int num_directories;

// Initialize the file system
void init_file_system() {
  // Create the root directory
  strcpy(file_system[0].name, "/");
  file_system[0].num_files = 0;

  // Set the number of directories to 1
  num_directories = 1;
}

// Create a new directory
int create_directory(char *name) {
  // Check if the directory already exists
  for (int i = 0; i < num_directories; i++) {
    if (strcmp(file_system[i].name, name) == 0) {
      return -1;
    }
  }

  // Create the new directory
  strcpy(file_system[num_directories].name, name);
  file_system[num_directories].num_files = 0;

  // Increment the number of directories
  num_directories++;

  return 0;
}

// Delete a directory
int delete_directory(char *name) {
  // Check if the directory exists
  int index = -1;
  for (int i = 0; i < num_directories; i++) {
    if (strcmp(file_system[i].name, name) == 0) {
      index = i;
      break;
    }
  }

  if (index == -1) {
    return -1;
  }

  // Delete the directory
  for (int i = index; i < num_directories - 1; i++) {
    file_system[i] = file_system[i + 1];
  }

  // Decrement the number of directories
  num_directories--;

  return 0;
}

// Create a new file
int create_file(char *name, char *data, int size) {
  // Check if the file already exists
  for (int i = 0; i < file_system[0].num_files; i++) {
    if (strcmp(file_system[0].files[i].name, name) == 0) {
      return -1;
    }
  }

  // Create the new file
  strcpy(file_system[0].files[file_system[0].num_files].name, name);
  file_system[0].files[file_system[0].num_files].size = size;
  strcpy(file_system[0].files[file_system[0].num_files].data, data);

  // Increment the number of files
  file_system[0].num_files++;

  return 0;
}

// Delete a file
int delete_file(char *name) {
  // Check if the file exists
  int index = -1;
  for (int i = 0; i < file_system[0].num_files; i++) {
    if (strcmp(file_system[0].files[i].name, name) == 0) {
      index = i;
      break;
    }
  }

  if (index == -1) {
    return -1;
  }

  // Delete the file
  for (int i = index; i < file_system[0].num_files - 1; i++) {
    file_system[0].files[i] = file_system[0].files[i + 1];
  }

  // Decrement the number of files
  file_system[0].num_files--;

  return 0;
}

// List the files in a directory
void list_files(char *name) {
  // Check if the directory exists
  int index = -1;
  for (int i = 0; i < num_directories; i++) {
    if (strcmp(file_system[i].name, name) == 0) {
      index = i;
      break;
    }
  }

  if (index == -1) {
    printf("Directory not found.\n");
    return;
  }

  // List the files in the directory
  printf("Files in directory %s:\n", file_system[index].name);
  for (int i = 0; i < file_system[index].num_files; i++) {
    printf("%s\n", file_system[index].files[i].name);
  }
}

// Print the contents of a file
void cat(char *name) {
  // Check if the file exists
  int index = -1;
  for (int i = 0; i < file_system[0].num_files; i++) {
    if (strcmp(file_system[0].files[i].name, name) == 0) {
      index = i;
      break;
    }
  }

  if (index == -1) {
    printf("File not found.\n");
    return;
  }

  // Print the contents of the file
  printf("Contents of file %s:\n%s\n", file_system[0].files[index].name, file_system[0].files[index].data);
}

// Main function
int main() {
  // Initialize the file system
  init_file_system();

  // Create some directories and files
  create_directory("bin");
  create_directory("home");
  create_file("hello.txt", "Hello, world!", 13);
  create_file("README.md", "This is a readme file.", 22);

  // List the files in the root directory
  list_files("/");

  // Print the contents of the hello.txt file
  cat("hello.txt");

  return 0;
}