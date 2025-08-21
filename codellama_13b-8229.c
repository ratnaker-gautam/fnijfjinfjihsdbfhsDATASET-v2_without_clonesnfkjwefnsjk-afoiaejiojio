//Code Llama-13B DATASET v1.0 Category: File system simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define MAX_FILENAME_LEN 256

typedef struct {
  char name[MAX_FILENAME_LEN];
  char data[BUFFER_SIZE];
  int size;
} File;

typedef struct {
  File* files[MAX_FILENAME_LEN];
  int num_files;
} FileSystem;

void init_file_system(FileSystem* fs) {
  fs->num_files = 0;
  for (int i = 0; i < MAX_FILENAME_LEN; i++) {
    fs->files[i] = NULL;
  }
}

void add_file(FileSystem* fs, char* name, char* data, int size) {
  File* file = malloc(sizeof(File));
  strcpy(file->name, name);
  strcpy(file->data, data);
  file->size = size;
  fs->files[fs->num_files] = file;
  fs->num_files++;
}

void delete_file(FileSystem* fs, char* name) {
  for (int i = 0; i < fs->num_files; i++) {
    if (strcmp(fs->files[i]->name, name) == 0) {
      free(fs->files[i]);
      fs->files[i] = NULL;
      fs->num_files--;
      return;
    }
  }
}

void print_files(FileSystem* fs) {
  for (int i = 0; i < fs->num_files; i++) {
    printf("File: %s\n", fs->files[i]->name);
    printf("Size: %d\n", fs->files[i]->size);
    printf("Data: %s\n", fs->files[i]->data);
  }
}

int main() {
  FileSystem fs;
  init_file_system(&fs);

  add_file(&fs, "file1.txt", "Hello, World!", 13);
  add_file(&fs, "file2.txt", "This is a test.", 16);
  add_file(&fs, "file3.txt", "This is another test.", 21);

  delete_file(&fs, "file1.txt");

  print_files(&fs);

  return 0;
}