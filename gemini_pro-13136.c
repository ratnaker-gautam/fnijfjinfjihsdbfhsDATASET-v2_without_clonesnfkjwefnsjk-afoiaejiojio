//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_DIR_ENTRIES 10
#define MAX_FILE_SIZE 1024
#define MAX_NUM_FILES 10

typedef struct {
  char name[32];
  int size;
  int start;
  int end;
} File;

typedef struct {
  char name[32];
  int num_files;
  File files[MAX_NUM_FILES];
} Directory;

typedef struct {
  Directory directories[MAX_DIR_ENTRIES];
  int num_directories;
  File files[MAX_NUM_FILES];
  int num_files;
  int free_space;
  int total_space;
} FileSystem;

FileSystem file_system;

void initialize_file_system() {
  file_system.num_directories = 0;
  file_system.num_files = 0;
  file_system.free_space = 0;
  file_system.total_space = 0;
}

int create_directory(char *name) {
  if (file_system.num_directories >= MAX_DIR_ENTRIES) {
    return -1;
  }

  strcpy(file_system.directories[file_system.num_directories].name, name);
  file_system.directories[file_system.num_directories].num_files = 0;
  file_system.num_directories++;

  return 0;
}

int create_file(char *name, int size) {
  if (file_system.num_files >= MAX_NUM_FILES) {
    return -1;
  }

  if (size > file_system.free_space) {
    return -1;
  }

  strcpy(file_system.files[file_system.num_files].name, name);
  file_system.files[file_system.num_files].size = size;
  file_system.files[file_system.num_files].start = file_system.free_space;
  file_system.files[file_system.num_files].end = file_system.free_space + size - 1;
  file_system.free_space += size;
  file_system.num_files++;

  return 0;
}

int delete_directory(char *name) {
  int i;

  for (i = 0; i < file_system.num_directories; i++) {
    if (strcmp(file_system.directories[i].name, name) == 0) {
      break;
    }
  }

  if (i == file_system.num_directories) {
    return -1;
  }

  for (i = 0; i < file_system.directories[i].num_files; i++) {
    delete_file(file_system.directories[i].files[i].name);
  }

  for (i = i + 1; i < file_system.num_directories; i++) {
    file_system.directories[i - 1] = file_system.directories[i];
  }

  file_system.num_directories--;

  return 0;
}

int delete_file(char *name) {
  int i;

  for (i = 0; i < file_system.num_files; i++) {
    if (strcmp(file_system.files[i].name, name) == 0) {
      break;
    }
  }

  if (i == file_system.num_files) {
    return -1;
  }

  file_system.free_space -= file_system.files[i].size;

  for (i = i + 1; i < file_system.num_files; i++) {
    file_system.files[i - 1] = file_system.files[i];
  }

  file_system.num_files--;

  return 0;
}

int main() {
  initialize_file_system();

  create_directory("home");
  create_directory("bin");
  create_directory("tmp");

  create_file("file1.txt", 100);
  create_file("file2.txt", 200);
  create_file("file3.txt", 300);

  printf("File system:\n");
  for (int i = 0; i < file_system.num_directories; i++) {
    printf("Directory: %s\n", file_system.directories[i].name);
    for (int j = 0; j < file_system.directories[i].num_files; j++) {
      printf("File: %s\n", file_system.directories[i].files[j].name);
    }
  }

  for (int i = 0; i < file_system.num_files; i++) {
    printf("File: %s\n", file_system.files[i].name);
  }

  return 0;
}