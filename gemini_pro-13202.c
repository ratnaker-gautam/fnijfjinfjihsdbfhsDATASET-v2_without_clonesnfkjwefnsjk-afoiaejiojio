//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: configurable
// File system simulation in C

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Constants
#define MAX_BLOCKS 100
#define BLOCK_SIZE 1024
#define MAX_FILES 100
#define FILE_NAME_SIZE 32

// Data structures
typedef struct {
  char name[FILE_NAME_SIZE];
  int size;
  int blocks[MAX_BLOCKS];
} file_t;

typedef struct {
  int used;
  char data[BLOCK_SIZE];
} block_t;

// Global variables
file_t files[MAX_FILES];
block_t blocks[MAX_BLOCKS];
int num_files = 0;
int num_blocks = 0;

// Function prototypes
void create_file(char *name, int size);
void delete_file(char *name);
void write_file(char *name, char *data, int size);
void read_file(char *name, char *data, int size);
void list_files();
void list_blocks();

// Main function
int main() {
  // Create a few files
  create_file("file1.txt", 1024);
  create_file("file2.txt", 2048);
  create_file("file3.txt", 4096);

  // Write some data to the files
  write_file("file1.txt", "This is file1.txt", 16);
  write_file("file2.txt", "This is file2.txt", 16);
  write_file("file3.txt", "This is file3.txt", 16);

  // Read some data from the files
  char data[1024];
  read_file("file1.txt", data, 16);
  printf("Data from file1.txt: %s\n", data);
  read_file("file2.txt", data, 16);
  printf("Data from file2.txt: %s\n", data);
  read_file("file3.txt", data, 16);
  printf("Data from file3.txt: %s\n", data);

  // List the files and blocks
  list_files();
  list_blocks();

  // Delete a file
  delete_file("file2.txt");

  // List the files and blocks again
  list_files();
  list_blocks();

  return 0;
}

// Function to create a file
void create_file(char *name, int size) {
  // Check if the file already exists
  for (int i = 0; i < num_files; i++) {
    if (strcmp(files[i].name, name) == 0) {
      printf("Error: File already exists\n");
      return;
    }
  }

  // Create the file
  strcpy(files[num_files].name, name);
  files[num_files].size = size;

  // Allocate blocks for the file
  for (int i = 0; i < size; i++) {
    files[num_files].blocks[i] = num_blocks++;
    blocks[num_blocks - 1].used = 1;
  }

  // Increment the number of files
  num_files++;
}

// Function to delete a file
void delete_file(char *name) {
  // Check if the file exists
  int index = -1;
  for (int i = 0; i < num_files; i++) {
    if (strcmp(files[i].name, name) == 0) {
      index = i;
      break;
    }
  }

  if (index == -1) {
    printf("Error: File not found\n");
    return;
  }

  // Free the blocks used by the file
  for (int i = 0; i < files[index].size; i++) {
    blocks[files[index].blocks[i]].used = 0;
  }

  // Remove the file from the list of files
  for (int i = index; i < num_files - 1; i++) {
    files[i] = files[i + 1];
  }

  // Decrement the number of files
  num_files--;
}

// Function to write data to a file
void write_file(char *name, char *data, int size) {
  // Check if the file exists
  int index = -1;
  for (int i = 0; i < num_files; i++) {
    if (strcmp(files[i].name, name) == 0) {
      index = i;
      break;
    }
  }

  if (index == -1) {
    printf("Error: File not found\n");
    return;
  }

  // Check if the file is large enough to hold the data
  if (files[index].size < size) {
    printf("Error: File is too small\n");
    return;
  }

  // Write the data to the file
  for (int i = 0; i < size; i++) {
    blocks[files[index].blocks[i]].data[i] = data[i];
  }
}

// Function to read data from a file
void read_file(char *name, char *data, int size) {
  // Check if the file exists
  int index = -1;
  for (int i = 0; i < num_files; i++) {
    if (strcmp(files[i].name, name) == 0) {
      index = i;
      break;
    }
  }

  if (index == -1) {
    printf("Error: File not found\n");
    return;
  }

  // Check if the file is large enough to hold the data
  if (files[index].size < size) {
    printf("Error: File is too small\n");
    return;
  }

  // Read the data from the file
  for (int i = 0; i < size; i++) {
    data[i] = blocks[files[index].blocks[i]].data[i];
  }
}

// Function to list the files
void list_files() {
  printf("Files:\n");
  for (int i = 0; i < num_files; i++) {
    printf("  %s (%d bytes)\n", files[i].name, files[i].size);
  }
}

// Function to list the blocks
void list_blocks() {
  printf("Blocks:\n");
  for (int i = 0; i < num_blocks; i++) {
    printf("  Block %d: %s\n", i, blocks[i].used ? "used" : "free");
  }
}