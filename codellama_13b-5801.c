//Code Llama-13B DATASET v1.0 Category: File system simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LEN 256
#define MAX_FILE_SIZE 1000000000

typedef struct {
  char name[MAX_FILE_NAME_LEN];
  int size;
  char data[MAX_FILE_SIZE];
} File;

typedef struct {
  int num_files;
  File* files;
} FileSystem;

void initialize_file_system(FileSystem* fs) {
  fs->num_files = 0;
  fs->files = (File*)malloc(sizeof(File) * MAX_FILE_NAME_LEN);
}

void create_file(FileSystem* fs, const char* name, const char* data, int size) {
  if (fs->num_files >= MAX_FILE_NAME_LEN) {
    printf("File system is full.\n");
    return;
  }
  File* file = &fs->files[fs->num_files];
  strcpy(file->name, name);
  file->size = size;
  strcpy(file->data, data);
  fs->num_files++;
}

void delete_file(FileSystem* fs, const char* name) {
  for (int i = 0; i < fs->num_files; i++) {
    if (strcmp(fs->files[i].name, name) == 0) {
      fs->files[i] = fs->files[fs->num_files - 1];
      fs->num_files--;
      break;
    }
  }
}

void read_file(FileSystem* fs, const char* name, char* data) {
  for (int i = 0; i < fs->num_files; i++) {
    if (strcmp(fs->files[i].name, name) == 0) {
      strcpy(data, fs->files[i].data);
      break;
    }
  }
}

void write_file(FileSystem* fs, const char* name, const char* data) {
  for (int i = 0; i < fs->num_files; i++) {
    if (strcmp(fs->files[i].name, name) == 0) {
      strcpy(fs->files[i].data, data);
      break;
    }
  }
}

void list_files(FileSystem* fs) {
  for (int i = 0; i < fs->num_files; i++) {
    printf("%s\n", fs->files[i].name);
  }
}

int main() {
  FileSystem fs;
  initialize_file_system(&fs);

  create_file(&fs, "file1.txt", "Hello, world!", 13);
  create_file(&fs, "file2.txt", "Goodbye, world!", 14);
  delete_file(&fs, "file2.txt");

  char data[MAX_FILE_SIZE];
  read_file(&fs, "file1.txt", data);
  printf("Contents of file1.txt: %s\n", data);

  write_file(&fs, "file1.txt", "New contents!");
  read_file(&fs, "file1.txt", data);
  printf("Contents of file1.txt: %s\n", data);

  list_files(&fs);

  return 0;
}