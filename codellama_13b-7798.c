//Code Llama-13B DATASET v1.0 Category: File system simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BLOCK_SIZE 1024
#define MAX_FILES 100
#define MAX_PATH_LEN 256

typedef struct {
  char name[MAX_PATH_LEN];
  int size;
  int location;
} File;

typedef struct {
  File files[MAX_FILES];
  int num_files;
} FileSystem;

void init_file_system(FileSystem* fs) {
  fs->num_files = 0;
}

int add_file(FileSystem* fs, const char* name, int size) {
  if (fs->num_files == MAX_FILES) {
    return -1;
  }
  strcpy(fs->files[fs->num_files].name, name);
  fs->files[fs->num_files].size = size;
  fs->files[fs->num_files].location = -1;
  fs->num_files++;
  return 0;
}

int remove_file(FileSystem* fs, const char* name) {
  for (int i = 0; i < fs->num_files; i++) {
    if (strcmp(fs->files[i].name, name) == 0) {
      fs->files[i] = fs->files[fs->num_files - 1];
      fs->num_files--;
      return 0;
    }
  }
  return -1;
}

int allocate_blocks(FileSystem* fs, int num_blocks) {
  int start_location = fs->num_files;
  for (int i = 0; i < num_blocks; i++) {
    fs->files[fs->num_files].location = start_location + i;
    fs->num_files++;
  }
  return start_location;
}

void free_blocks(FileSystem* fs, int start_location, int num_blocks) {
  for (int i = 0; i < num_blocks; i++) {
    fs->files[start_location + i].location = -1;
  }
}

void print_file_system(FileSystem* fs) {
  printf("File System:\n");
  for (int i = 0; i < fs->num_files; i++) {
    printf("File %d: %s (%d bytes, location %d)\n", i, fs->files[i].name, fs->files[i].size, fs->files[i].location);
  }
}

int main() {
  FileSystem fs;
  init_file_system(&fs);

  add_file(&fs, "file1.txt", 1024);
  add_file(&fs, "file2.txt", 2048);
  add_file(&fs, "file3.txt", 512);

  int start_location = allocate_blocks(&fs, 5);
  printf("Allocated blocks at location %d\n", start_location);
  free_blocks(&fs, start_location, 5);

  print_file_system(&fs);

  return 0;
}