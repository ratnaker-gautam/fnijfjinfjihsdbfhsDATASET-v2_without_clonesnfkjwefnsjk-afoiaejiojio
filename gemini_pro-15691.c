//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_BLOCKS 1024
#define BLOCK_SIZE 1024

typedef struct {
  char name[20];
  int size;
  int blocks[MAX_BLOCKS];
} file;

typedef struct {
  file files[MAX_FILES];
  int num_files;
  int free_blocks[MAX_BLOCKS];
  int num_free_blocks;
} filesystem;

filesystem fs;

void init_filesystem() {
  fs.num_files = 0;
  fs.num_free_blocks = MAX_BLOCKS;
  for (int i = 0; i < MAX_BLOCKS; i++) {
    fs.free_blocks[i] = i;
  }
}

int create_file(char *name, int size) {
  if (fs.num_files >= MAX_FILES) {
    return -1;
  }

  int i;
  for (i = 0; i < fs.num_files; i++) {
    if (strcmp(fs.files[i].name, name) == 0) {
      return -1;
    }
  }

  int blocks_needed = (size + BLOCK_SIZE - 1) / BLOCK_SIZE;
  if (blocks_needed > fs.num_free_blocks) {
    return -1;
  }

  int block_index = fs.free_blocks[fs.num_free_blocks - 1];
  fs.num_free_blocks--;

  file *f = &fs.files[fs.num_files++];
  strcpy(f->name, name);
  f->size = size;
  f->blocks[0] = block_index;
  for (i = 1; i < blocks_needed; i++) {
    block_index = fs.free_blocks[fs.num_free_blocks - 1];
    fs.num_free_blocks--;
    f->blocks[i] = block_index;
  }

  return 0;
}

int delete_file(char *name) {
  int i;
  for (i = 0; i < fs.num_files; i++) {
    if (strcmp(fs.files[i].name, name) == 0) {
      break;
    }
  }

  if (i == fs.num_files) {
    return -1;
  }

  file *f = &fs.files[i];
  for (int j = 0; j < f->size / BLOCK_SIZE; j++) {
    fs.free_blocks[fs.num_free_blocks++] = f->blocks[j];
  }

  for (int j = i + 1; j < fs.num_files; j++) {
    fs.files[j - 1] = fs.files[j];
  }

  fs.num_files--;

  return 0;
}

int write_file(char *name, void *data, int size) {
  int i;
  for (i = 0; i < fs.num_files; i++) {
    if (strcmp(fs.files[i].name, name) == 0) {
      break;
    }
  }

  if (i == fs.num_files) {
    return -1;
  }

  file *f = &fs.files[i];
  int blocks_needed = (size + BLOCK_SIZE - 1) / BLOCK_SIZE;
  if (blocks_needed > fs.num_free_blocks) {
    return -1;
  }

  int block_index = fs.free_blocks[fs.num_free_blocks - 1];
  fs.num_free_blocks--;

  for (int j = f->size / BLOCK_SIZE; j < blocks_needed; j++) {
    f->blocks[j] = block_index;
    block_index = fs.free_blocks[fs.num_free_blocks - 1];
    fs.num_free_blocks--;
  }

  f->size = size;
  memcpy(f->blocks[0], data, size);

  return 0;
}

int read_file(char *name, void *data, int size) {
  int i;
  for (i = 0; i < fs.num_files; i++) {
    if (strcmp(fs.files[i].name, name) == 0) {
      break;
    }
  }

  if (i == fs.num_files) {
    return -1;
  }

  file *f = &fs.files[i];
  if (size > f->size) {
    return -1;
  }

  memcpy(data, f->blocks[0], size);

  return 0;
}

int main() {
  init_filesystem();

  create_file("f1", 1024);
  create_file("f2", 2048);
  create_file("f3", 3072);

  write_file("f1", "Hello, world!", 13);
  write_file("f2", "This is a test.", 14);
  write_file("f3", "Lorem ipsum dolor sit amet.", 29);

  char buf[1024];
  read_file("f1", buf, 13);
  printf("%s\n", buf);
  read_file("f2", buf, 14);
  printf("%s\n", buf);
  read_file("f3", buf, 1024);
  printf("%s\n", buf);

  delete_file("f2");
  delete_file("f3");

  return 0;
}