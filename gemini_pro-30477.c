//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// File system simulation structures and functions
typedef struct {
  char name[20];
  int size;
  int startBlock;
} File;

typedef struct {
  int numBlocks;
  File files[10];
} Directory;

// Global variables
Directory root;
int currentBlock;

// Function to initialize the file system
void initFileSystem() {
  root.numBlocks = 100;
  for (int i = 0; i < 10; i++) {
    root.files[i].size = 0;
    root.files[i].startBlock = -1;
  }
  currentBlock = 0;
}

// Function to create a new file
void createFile(char *name, int size) {
  if (currentBlock + size > root.numBlocks) {
    printf("Not enough space to create file %s\n", name);
    return;
  }

  for (int i = 0; i < 10; i++) {
    if (root.files[i].size == 0) {
      strcpy(root.files[i].name, name);
      root.files[i].size = size;
      root.files[i].startBlock = currentBlock;
      currentBlock += size;
      break;
    }
  }
}

// Function to delete a file
void deleteFile(char *name) {
  for (int i = 0; i < 10; i++) {
    if (strcmp(root.files[i].name, name) == 0) {
      root.files[i].size = 0;
      root.files[i].startBlock = -1;
      break;
    }
  }
}

// Function to list all files in the directory
void listFiles() {
  printf("Files in the directory:\n");
  for (int i = 0; i < 10; i++) {
    if (root.files[i].size > 0) {
      printf("%s (%d bytes)\n", root.files[i].name, root.files[i].size);
    }
  }
}

// Main function
int main() {
  // Initialize the file system
  initFileSystem();

  // Create some files
  createFile("file1.txt", 10);
  createFile("file2.txt", 20);
  createFile("file3.txt", 30);

  // List all files in the directory
  listFiles();

  // Delete a file
  deleteFile("file2.txt");

  // List all files in the directory again
  listFiles();

  return 0;
}