//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_SIZE 1024
#define MAX_BLOCKS 100

typedef struct {
  char name[32];
  int size;
  int start;
} File;

typedef struct {
  int free_blocks[MAX_BLOCKS];
  int free_count;
  File files[100];
  int file_count;
} FileSystem;

FileSystem fs;

void init_fs() {
  for (int i = 0; i < MAX_BLOCKS; i++) {
    fs.free_blocks[i] = i;
  }
  fs.free_count = MAX_BLOCKS;
  fs.file_count = 0;
}

int allocate_blocks(int size) {
  int start = -1;
  int end = -1;
  for (int i = 0; i < fs.free_count; i++) {
    if (fs.free_blocks[i] != -1) {
      if (start == -1) {
        start = fs.free_blocks[i];
      }
      end = fs.free_blocks[i];
    }
  }
  if (start == -1) {
    return -1;
  }
  for (int i = start; i <= end; i++) {
    fs.free_blocks[i] = -1;
  }
  fs.free_count -= (end - start + 1);
  return start;
}

void deallocate_blocks(int start, int size) {
  for (int i = start; i < start + size; i++) {
    fs.free_blocks[i] = i;
  }
  fs.free_count += size;
}

int create_file(char *name, int size) {
  if (fs.file_count >= 100) {
    return -1;
  }
  int start = allocate_blocks(size);
  if (start == -1) {
    return -1;
  }
  File file = {name, size, start};
  fs.files[fs.file_count++] = file;
  return 0;
}

int delete_file(char *name) {
  for (int i = 0; i < fs.file_count; i++) {
    if (strcmp(fs.files[i].name, name) == 0) {
      deallocate_blocks(fs.files[i].start, fs.files[i].size);
      for (int j = i; j < fs.file_count - 1; j++) {
        fs.files[j] = fs.files[j + 1];
      }
      fs.file_count--;
      return 0;
    }
  }
  return -1;
}

int main() {
  init_fs();

  create_file("file1.txt", 10);
  create_file("file2.txt", 20);
  create_file("file3.txt", 30);

  delete_file("file2.txt");

  for (int i = 0; i < fs.file_count; i++) {
    printf("%s %d %d\n", fs.files[i].name, fs.files[i].size, fs.files[i].start);
  }

  return 0;
}