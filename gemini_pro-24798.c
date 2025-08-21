//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FS_BLOCK_SIZE 512
#define FS_BLOCK_COUNT 1024
#define FS_FILE_NAME_LEN 32
#define FS_FILE_COUNT 100

typedef struct {
  char name[FS_FILE_NAME_LEN];
  int size;
  int blocks[FS_BLOCK_COUNT];
} fs_file_t;

typedef struct {
  fs_file_t files[FS_FILE_COUNT];
  unsigned char blocks[FS_BLOCK_COUNT][FS_BLOCK_SIZE];
} fs_t;

fs_t fs;

void fs_init() {
  memset(&fs, 0, sizeof(fs));
  for (int i = 0; i < FS_BLOCK_COUNT; i++) {
    fs.blocks[i][0] = i;
  }
}

int fs_create_file(char *name) {
  for (int i = 0; i < FS_FILE_COUNT; i++) {
    if (strlen(fs.files[i].name) == 0) {
      strcpy(fs.files[i].name, name);
      fs.files[i].size = 0;
      return i;
    }
  }
  return -1;
}

int fs_delete_file(char *name) {
  for (int i = 0; i < FS_FILE_COUNT; i++) {
    if (strcmp(fs.files[i].name, name) == 0) {
      memset(&fs.files[i], 0, sizeof(fs_file_t));
      return 0;
    }
  }
  return -1;
}

int fs_write_file(int file_index, void *data, int size) {
  if (file_index < 0 || file_index >= FS_FILE_COUNT) {
    return -1;
  }
  if (fs.files[file_index].size + size > FS_BLOCK_COUNT * FS_BLOCK_SIZE) {
    return -1;
  }
  int block_index = fs.files[file_index].size / FS_BLOCK_SIZE;
  int offset = fs.files[file_index].size % FS_BLOCK_SIZE;
  while (size > 0) {
    if (offset == FS_BLOCK_SIZE) {
      block_index++;
      offset = 0;
    }
    int bytes_to_write = FS_BLOCK_SIZE - offset;
    if (bytes_to_write > size) {
      bytes_to_write = size;
    }
    memcpy(&fs.blocks[block_index][offset], data, bytes_to_write);
    data += bytes_to_write;
    offset += bytes_to_write;
    size -= bytes_to_write;
    fs.files[file_index].blocks[block_index] = 1;
    fs.files[file_index].size += bytes_to_write;
  }
  return 0;
}

int fs_read_file(int file_index, void *data, int size) {
  if (file_index < 0 || file_index >= FS_FILE_COUNT) {
    return -1;
  }
  if (size > fs.files[file_index].size) {
    return -1;
  }
  int block_index = fs.files[file_index].size / FS_BLOCK_SIZE;
  int offset = fs.files[file_index].size % FS_BLOCK_SIZE;
  while (size > 0) {
    if (offset == FS_BLOCK_SIZE) {
      block_index++;
      offset = 0;
    }
    int bytes_to_read = FS_BLOCK_SIZE - offset;
    if (bytes_to_read > size) {
      bytes_to_read = size;
    }
    memcpy(data, &fs.blocks[block_index][offset], bytes_to_read);
    data += bytes_to_read;
    offset += bytes_to_read;
    size -= bytes_to_read;
  }
  return 0;
}

int main() {
  fs_init();
  int file_index = fs_create_file("file1.txt");
  if (file_index < 0) {
    printf("Error: Could not create file.\n");
    return 1;
  }
  char *data = "Hello, world!";
  fs_write_file(file_index, data, strlen(data));
  char buffer[FS_BLOCK_SIZE];
  fs_read_file(file_index, buffer, FS_BLOCK_SIZE);
  printf("File contents: %s\n", buffer);
  fs_delete_file("file1.txt");
  return 0;
}