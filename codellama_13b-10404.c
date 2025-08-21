//Code Llama-13B DATASET v1.0 Category: File system simulation ; Style: curious
// File system simulation program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 32
#define MAX_FILE_SIZE 1024

typedef struct {
  char name[MAX_FILE_NAME_LENGTH];
  char data[MAX_FILE_SIZE];
  int size;
} file_t;

file_t files[MAX_FILES];
int num_files = 0;

void create_file(char *name) {
  if (num_files >= MAX_FILES) {
    printf("Cannot create file: file system is full\n");
    return;
  }

  file_t *file = &files[num_files++];
  strcpy(file->name, name);
  file->size = 0;
}

void delete_file(char *name) {
  int i;
  for (i = 0; i < num_files; i++) {
    if (strcmp(files[i].name, name) == 0) {
      files[i] = files[num_files - 1];
      num_files--;
      return;
    }
  }

  printf("File not found: %s\n", name);
}

void write_file(char *name, char *data, int size) {
  int i;
  for (i = 0; i < num_files; i++) {
    if (strcmp(files[i].name, name) == 0) {
      files[i].size = size;
      strcpy(files[i].data, data);
      return;
    }
  }

  printf("File not found: %s\n", name);
}

void read_file(char *name) {
  int i;
  for (i = 0; i < num_files; i++) {
    if (strcmp(files[i].name, name) == 0) {
      printf("%s: %s\n", files[i].name, files[i].data);
      return;
    }
  }

  printf("File not found: %s\n", name);
}

int main() {
  srand(time(NULL));

  create_file("file1.txt");
  create_file("file2.txt");
  create_file("file3.txt");

  write_file("file1.txt", "Hello, world!", 12);
  write_file("file2.txt", "Goodbye, world!", 13);
  write_file("file3.txt", "This is a test.", 14);

  read_file("file1.txt");
  read_file("file2.txt");
  read_file("file3.txt");

  delete_file("file2.txt");

  read_file("file1.txt");
  read_file("file2.txt");
  read_file("file3.txt");

  return 0;
}