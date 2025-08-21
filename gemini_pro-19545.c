//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 1024
#define MAX_SIZE 1024

typedef struct file {
  char name[32];
  int size;
  char data[MAX_SIZE];
} file;

typedef struct directory {
  char name[32];
  int num_files;
  file files[MAX_FILES];
} directory;

directory root;

void init_fs() {
  memset(&root, 0, sizeof(directory));
  strcpy(root.name, "/");
}

void create_file(char *name, int size) {
  file *file = &root.files[root.num_files++];
  strcpy(file->name, name);
  file->size = size;
}

void write_file(char *name, char *data, int size) {
  file *file = NULL;
  for (int i = 0; i < root.num_files; i++) {
    if (strcmp(root.files[i].name, name) == 0) {
      file = &root.files[i];
      break;
    }
  }
  if (file == NULL) {
    printf("File not found\n");
    return;
  }
  if (size > file->size) {
    printf("File too large\n");
    return;
  }
  memcpy(file->data, data, size);
}

void read_file(char *name) {
  file *file = NULL;
  for (int i = 0; i < root.num_files; i++) {
    if (strcmp(root.files[i].name, name) == 0) {
      file = &root.files[i];
      break;
    }
  }
  if (file == NULL) {
    printf("File not found\n");
    return;
  }
  printf("%s:\n%s\n", file->name, file->data);
}

void delete_file(char *name) {
  int index = -1;
  for (int i = 0; i < root.num_files; i++) {
    if (strcmp(root.files[i].name, name) == 0) {
      index = i;
      break;
    }
  }
  if (index == -1) {
    printf("File not found\n");
    return;
  }
  for (int i = index; i < root.num_files - 1; i++) {
    root.files[i] = root.files[i + 1];
  }
  root.num_files--;
}

void list_files() {
  for (int i = 0; i < root.num_files; i++) {
    printf("%s\n", root.files[i].name);
  }
}

int main() {
  init_fs();
  create_file("test.txt", 100);
  write_file("test.txt", "Hello, world!", 12);
  read_file("test.txt");
  delete_file("test.txt");
  list_files();
  return 0;
}