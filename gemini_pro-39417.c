//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BLOCKS 1024
#define BLOCK_SIZE 1024

typedef struct {
  char name[64];
  int size;
  int blocks[MAX_BLOCKS];
} file;

typedef struct {
  file files[MAX_BLOCKS];
  int free_blocks[MAX_BLOCKS];
  int num_free_blocks;
} file_system;

file_system fs;

void init_file_system() {
  for (int i = 0; i < MAX_BLOCKS; i++) {
    fs.free_blocks[i] = i;
  }
  fs.num_free_blocks = MAX_BLOCKS;
}

int create_file(char *name, int size) {
  if (fs.num_free_blocks < size) {
    return -1;
  }

  file new_file;
  strcpy(new_file.name, name);
  new_file.size = size;

  for (int i = 0; i < size; i++) {
    new_file.blocks[i] = fs.free_blocks[i];
    fs.free_blocks[i] = -1;
  }

  fs.num_free_blocks -= size;

  for (int i = 0; i < MAX_BLOCKS; i++) {
    if (fs.files[i].name[0] == '\0') {
      fs.files[i] = new_file;
      return 0;
    }
  }

  return -1;
}

int delete_file(char *name) {
  for (int i = 0; i < MAX_BLOCKS; i++) {
    if (strcmp(fs.files[i].name, name) == 0) {
      for (int j = 0; j < fs.files[i].size; j++) {
        fs.free_blocks[j] = fs.files[i].blocks[j];
      }

      fs.num_free_blocks += fs.files[i].size;

      fs.files[i].name[0] = '\0';
      fs.files[i].size = 0;
      for (int j = 0; j < MAX_BLOCKS; j++) {
        fs.files[i].blocks[j] = -1;
      }

      return 0;
    }
  }

  return -1;
}

int read_file(char *name, char *buffer) {
  for (int i = 0; i < MAX_BLOCKS; i++) {
    if (strcmp(fs.files[i].name, name) == 0) {
      for (int j = 0; j < fs.files[i].size; j++) {
        buffer[j] = fs.files[i].blocks[j];
      }

      return 0;
    }
  }

  return -1;
}

int write_file(char *name, char *buffer) {
  for (int i = 0; i < MAX_BLOCKS; i++) {
    if (strcmp(fs.files[i].name, name) == 0) {
      for (int j = 0; j < fs.files[i].size; j++) {
        fs.files[i].blocks[j] = buffer[j];
      }

      return 0;
    }
  }

  return -1;
}

int main() {
  init_file_system();

  create_file("myfile.txt", 10);
  write_file("myfile.txt", "Hello, world!");

  char buffer[1024];
  read_file("myfile.txt", buffer);

  printf("%s\n", buffer);

  delete_file("myfile.txt");

  return 0;
}