//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: minimalist
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 10
#define MAX_BLOCKS 100
#define BLOCK_SIZE 1024

typedef struct {
  char name[256];
  int size;
  int blocks[MAX_BLOCKS];
} file;

typedef struct {
  int free_blocks[MAX_BLOCKS];
  int num_free_blocks;
} disk;

disk my_disk;
file my_files[MAX_FILES];
int num_files = 0;

void init_disk() {
  for (int i = 0; i < MAX_BLOCKS; i++) {
    my_disk.free_blocks[i] = i;
  }
  my_disk.num_free_blocks = MAX_BLOCKS;
}

int allocate_blocks(int num_blocks) {
  if (num_blocks > my_disk.num_free_blocks) {
    return -ENOSPC;
  }

  int blocks[num_blocks];
  for (int i = 0; i < num_blocks; i++) {
    blocks[i] = my_disk.free_blocks[i];
    my_disk.free_blocks[i] = -1;
  }

  my_disk.num_free_blocks -= num_blocks;

  return 0;
}

void deallocate_blocks(int *blocks, int num_blocks) {
  for (int i = 0; i < num_blocks; i++) {
    my_disk.free_blocks[my_disk.num_free_blocks++] = blocks[i];
  }
}

int create_file(char *name, int size) {
  if (num_files >= MAX_FILES) {
    return -EMFILE;
  }

  int num_blocks = (size + BLOCK_SIZE - 1) / BLOCK_SIZE;
  int err = allocate_blocks(num_blocks);
  if (err) {
    return err;
  }

  strcpy(my_files[num_files].name, name);
  my_files[num_files].size = size;
  for (int i = 0; i < num_blocks; i++) {
    my_files[num_files].blocks[i] = my_disk.free_blocks[i];
  }

  num_files++;

  return 0;
}

int delete_file(char *name) {
  for (int i = 0; i < num_files; i++) {
    if (strcmp(my_files[i].name, name) == 0) {
      deallocate_blocks(my_files[i].blocks, (my_files[i].size + BLOCK_SIZE - 1) / BLOCK_SIZE);
      for (int j = i + 1; j < num_files; j++) {
        my_files[j - 1] = my_files[j];
      }
      num_files--;
      return 0;
    }
  }

  return -ENOENT;
}

int write_file(char *name, char *buf, int size) {
  for (int i = 0; i < num_files; i++) {
    if (strcmp(my_files[i].name, name) == 0) {
      if (size > my_files[i].size) {
        return -ENOSPC;
      }

      int start_block = my_files[i].blocks[0];
      for (int j = 0; j < (size + BLOCK_SIZE - 1) / BLOCK_SIZE; j++) {
        memcpy(&my_disk.free_blocks[start_block + j], &buf[j * BLOCK_SIZE], BLOCK_SIZE);
      }

      my_files[i].size = size;
      return 0;
    }
  }

  return -ENOENT;
}

int read_file(char *name, char *buf, int size) {
  for (int i = 0; i < num_files; i++) {
    if (strcmp(my_files[i].name, name) == 0) {
      if (size > my_files[i].size) {
        return -ENOSPC;
      }

      int start_block = my_files[i].blocks[0];
      for (int j = 0; j < (size + BLOCK_SIZE - 1) / BLOCK_SIZE; j++) {
        memcpy(&buf[j * BLOCK_SIZE], &my_disk.free_blocks[start_block + j], BLOCK_SIZE);
      }

      return 0;
    }
  }

  return -ENOENT;
}

int main() {
  init_disk();

  create_file("file1", 1024);
  write_file("file1", "Hello, world!", 12);
  char buf[1024];
  read_file("file1", buf, 1024);
  printf("%s\n", buf);

  delete_file("file1");

  return 0;
}