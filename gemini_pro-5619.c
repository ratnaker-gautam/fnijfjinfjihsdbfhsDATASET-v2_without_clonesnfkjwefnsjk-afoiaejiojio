//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of files and blocks
#define MAX_FILES 100
#define MAX_BLOCKS 1000

// Define the file system structure
typedef struct {
  char name[32]; // The name of the file
  int size; // The size of the file in blocks
  int blocks[MAX_BLOCKS]; // The blocks that the file is stored on
} file;

// Define the block structure
typedef struct {
  int used; // Whether the block is used or not
  int file_index; // The index of the file that is stored on the block
} block;

// Define the file system
file files[MAX_FILES];
block blocks[MAX_BLOCKS];

// Initialize the file system
void init_fs() {
  for (int i = 0; i < MAX_FILES; i++) {
    files[i].name[0] = '\0';
    files[i].size = 0;
    for (int j = 0; j < MAX_BLOCKS; j++) {
      files[i].blocks[j] = -1;
    }
  }

  for (int i = 0; i < MAX_BLOCKS; i++) {
    blocks[i].used = 0;
    blocks[i].file_index = -1;
  }
}

// Create a new file
void create_file(char *name, int size) {
  // Find an empty file slot
  int file_index = -1;
  for (int i = 0; i < MAX_FILES; i++) {
    if (files[i].name[0] == '\0') {
      file_index = i;
      break;
    }
  }

  // If there are no empty file slots, return an error
  if (file_index == -1) {
    printf("Error: No more file slots available\n");
    return;
  }

  // Copy the file name and size
  strcpy(files[file_index].name, name);
  files[file_index].size = size;

  // Allocate blocks for the file
  for (int i = 0; i < size; i++) {
    // Find an empty block
    int block_index = -1;
    for (int j = 0; j < MAX_BLOCKS; j++) {
      if (!blocks[j].used) {
        block_index = j;
        break;
      }
    }

    // If there are no empty blocks, return an error
    if (block_index == -1) {
      printf("Error: No more blocks available\n");
      return;
    }

    // Mark the block as used and store the file index
    blocks[block_index].used = 1;
    blocks[block_index].file_index = file_index;

    // Store the block index in the file
    files[file_index].blocks[i] = block_index;
  }

  // Print a success message
  printf("File %s created successfully\n", name);
}

// Delete a file
void delete_file(char *name) {
  // Find the file index
  int file_index = -1;
  for (int i = 0; i < MAX_FILES; i++) {
    if (strcmp(files[i].name, name) == 0) {
      file_index = i;
      break;
    }
  }

  // If the file does not exist, return an error
  if (file_index == -1) {
    printf("Error: File %s does not exist\n", name);
    return;
  }

  // Free the blocks that the file is stored on
  for (int i = 0; i < files[file_index].size; i++) {
    blocks[files[file_index].blocks[i]].used = 0;
    blocks[files[file_index].blocks[i]].file_index = -1;
  }

  // Clear the file entry
  files[file_index].name[0] = '\0';
  files[file_index].size = 0;
  for (int i = 0; i < MAX_BLOCKS; i++) {
    files[file_index].blocks[i] = -1;
  }

  // Print a success message
  printf("File %s deleted successfully\n", name);
}

// List the files in the file system
void list_files() {
  for (int i = 0; i < MAX_FILES; i++) {
    if (files[i].name[0] != '\0') {
      printf("%s (%d blocks)\n", files[i].name, files[i].size);
    }
  }
}

// Main function
int main() {
  // Initialize the file system
  init_fs();

  // Create some files
  create_file("file1.txt", 10);
  create_file("file2.txt", 20);
  create_file("file3.txt", 30);

  // List the files in the file system
  list_files();

  // Delete a file
  delete_file("file2.txt");

  // List the files in the file system
  list_files();

  return 0;
}