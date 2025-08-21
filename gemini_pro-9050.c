//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_SIZE 1024
#define MAX_BLOCKS 1024

typedef struct {
  char name[32];
  int size;
  int blocks[MAX_BLOCKS];
} File;

typedef struct {
  File files[MAX_BLOCKS];
  int free_blocks[MAX_BLOCKS];
  int num_free_blocks;
} FileSystem;

FileSystem fs;

void init_fs() {
  for (int i = 0; i < MAX_BLOCKS; i++) {
    fs.free_blocks[i] = i;
  }
  fs.num_free_blocks = MAX_BLOCKS;
}

int create_file(char *name, int size) {
  if (size > MAX_BLOCKS) {
    return -1;
  }

  // Find enough free blocks
  int blocks[MAX_BLOCKS];
  for (int i = 0; i < size; i++) {
    if (fs.num_free_blocks == 0) {
      return -1;
    }

    int block_index = fs.free_blocks[fs.num_free_blocks - 1];
    blocks[i] = block_index;
    fs.free_blocks[fs.num_free_blocks - 1] = fs.free_blocks[fs.num_free_blocks - 2];
    fs.num_free_blocks--;
  }

  // Create the file
  strcpy(fs.files[blocks[0]].name, name);
  fs.files[blocks[0]].size = size;
  for (int i = 0; i < size; i++) {
    fs.files[blocks[0]].blocks[i] = blocks[i];
  }

  return 0;
}

int read_file(char *name, char *buffer) {
  // Find the file
  int file_index = -1;
  for (int i = 0; i < MAX_BLOCKS; i++) {
    if (strcmp(fs.files[i].name, name) == 0) {
      file_index = i;
      break;
    }
  }

  // Read the file
  if (file_index == -1) {
    return -1;
  }

  for (int i = 0; i < fs.files[file_index].size; i++) {
    int block_index = fs.files[file_index].blocks[i];
    if (block_index < 0 || block_index >= MAX_BLOCKS) {
      return -1;
    }
    buffer[i] = 'a' + (block_index % 26);
  }

  return 0;
}

int write_file(char *name, char *buffer) {
  // Find the file
  int file_index = -1;
  for (int i = 0; i < MAX_BLOCKS; i++) {
    if (strcmp(fs.files[i].name, name) == 0) {
      file_index = i;
      break;
    }
  }

  // Write the file
  if (file_index == -1) {
    return -1;
  }

  for (int i = 0; i < fs.files[file_index].size; i++) {
    int block_index = fs.files[file_index].blocks[i];
    if (block_index < 0 || block_index >= MAX_BLOCKS) {
      return -1;
    }
    buffer[i] = 'a' + (block_index % 26);
  }

  return 0;
}

int delete_file(char *name) {
  // Find the file
  int file_index = -1;
  for (int i = 0; i < MAX_BLOCKS; i++) {
    if (strcmp(fs.files[i].name, name) == 0) {
      file_index = i;
      break;
    }
  }

  // Delete the file
  if (file_index == -1) {
    return -1;
  }

  for (int i = 0; i < fs.files[file_index].size; i++) {
    int block_index = fs.files[file_index].blocks[i];
    fs.free_blocks[fs.num_free_blocks] = block_index;
    fs.num_free_blocks++;
  }

  return 0;
}

int main() {
  init_fs();

  create_file("file1", 10);
  create_file("file2", 20);
  create_file("file3", 30);

  char buffer[100];
  read_file("file1", buffer);
  printf("%s\n", buffer);

  write_file("file2", buffer);
  read_file("file2", buffer);
  printf("%s\n", buffer);

  delete_file("file3");

  return 0;
}