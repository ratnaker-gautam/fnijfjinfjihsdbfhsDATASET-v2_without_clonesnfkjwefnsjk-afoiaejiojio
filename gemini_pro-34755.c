//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_SIZE 512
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

int alloc_block() {
  if (fs.num_free_blocks == 0) {
    return -1;
  }
  int block = fs.free_blocks[--fs.num_free_blocks];
  return block;
}

void free_block(int block) {
  fs.free_blocks[fs.num_free_blocks++] = block;
}

int create_file(char *name, int size) {
  if (size <= 0 || size > MAX_BLOCKS) {
    return -1;
  }
  for (int i = 0; i < MAX_BLOCKS; i++) {
    if (strcmp(fs.files[i].name, name) == 0) {
      return -1;
    }
  }
  File file;
  strcpy(file.name, name);
  file.size = size;
  for (int i = 0; i < size; i++) {
    int block = alloc_block();
    if (block == -1) {
      return -1;
    }
    file.blocks[i] = block;
  }
  for (int i = 0; i < MAX_BLOCKS; i++) {
    if (fs.files[i].name[0] == '\0') {
      fs.files[i] = file;
      return 0;
    }
  }
  return -1;
}

int delete_file(char *name) {
  for (int i = 0; i < MAX_BLOCKS; i++) {
    if (strcmp(fs.files[i].name, name) == 0) {
      for (int j = 0; j < fs.files[i].size; j++) {
        free_block(fs.files[i].blocks[j]);
      }
      fs.files[i].name[0] = '\0';
      return 0;
    }
  }
  return -1;
}

int write_file(char *name, char *data, int offset, int size) {
  if (offset < 0 || offset >= MAX_BLOCKS || size <= 0 || size > MAX_BLOCKS) {
    return -1;
  }
  for (int i = 0; i < MAX_BLOCKS; i++) {
    if (strcmp(fs.files[i].name, name) == 0) {
      if (offset + size > fs.files[i].size) {
        return -1;
      }
      for (int j = offset; j < offset + size; j++) {
        int block = fs.files[i].blocks[j];
        FILE *fp = fopen(block, "w");
        fwrite(data, 1, size, fp);
        fclose(fp);
      }
      return 0;
    }
  }
  return -1;
}

int read_file(char *name, char *data, int offset, int size) {
  if (offset < 0 || offset >= MAX_BLOCKS || size <= 0 || size > MAX_BLOCKS) {
    return -1;
  }
  for (int i = 0; i < MAX_BLOCKS; i++) {
    if (strcmp(fs.files[i].name, name) == 0) {
      if (offset + size > fs.files[i].size) {
        return -1;
      }
      for (int j = offset; j < offset + size; j++) {
        int block = fs.files[i].blocks[j];
        FILE *fp = fopen(block, "r");
        fread(data, 1, size, fp);
        fclose(fp);
      }
      return 0;
    }
  }
  return -1;
}

int main() {
  init_fs();
  create_file("file1", 10);
  write_file("file1", "Hello world!", 0, 12);
  char data[12];
  read_file("file1", data, 0, 12);
  printf("%s\n", data);
  delete_file("file1");
  return 0;
}