//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_SIZE 1024

char *files[MAX_FILES];
int file_sizes[MAX_FILES];
int num_files = 0;

void add_file(char *filename, int size) {
  if (num_files >= MAX_FILES) {
    printf("Error: too many files\n");
    return;
  }

  files[num_files] = filename;
  file_sizes[num_files] = size;
  num_files++;
}

void remove_file(char *filename) {
  int i;

  for (i = 0; i < num_files; i++) {
    if (strcmp(files[i], filename) == 0) {
      files[i] = files[num_files - 1];
      file_sizes[i] = file_sizes[num_files - 1];
      num_files--;
      return;
    }
  }

  printf("Error: file not found\n");
}

void print_files() {
  int i;

  for (i = 0; i < num_files; i++) {
    printf("%s (%d bytes)\n", files[i], file_sizes[i]);
  }
}

int main() {
  add_file("file1.txt", 100);
  add_file("file2.txt", 200);
  add_file("file3.txt", 300);

  print_files();

  remove_file("file2.txt");

  print_files();

  return 0;
}