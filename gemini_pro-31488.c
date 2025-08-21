//GEMINI-pro DATASET v1.0 Category: File Synchronizer ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 100

typedef struct {
  char name[MAX_FILE_NAME_LENGTH];
  int size;
  char *data;
} file_t;

file_t files[MAX_FILES];
int num_files = 0;

void add_file(char *name, int size, char *data) {
  if (num_files >= MAX_FILES) {
    printf("Error: Too many files!\n");
    return;
  }

  strcpy(files[num_files].name, name);
  files[num_files].size = size;
  files[num_files].data = data;

  num_files++;
}

void print_files() {
  for (int i = 0; i < num_files; i++) {
    printf("%s (%d bytes)\n", files[i].name, files[i].size);
  }
}

void sync_files() {
  for (int i = 0; i < num_files; i++) {
    for (int j = i + 1; j < num_files; j++) {
      if (strcmp(files[i].name, files[j].name) == 0) {
        if (files[i].size != files[j].size) {
          printf("Error: Files \"%s\" have different sizes!\n", files[i].name);
          return;
        }

        if (memcmp(files[i].data, files[j].data, files[i].size) != 0) {
          printf("Error: Files \"%s\" have different contents!\n", files[i].name);
          return;
        }
      }
    }
  }

  printf("All files are in sync!\n");
}

int main() {
  // Create some files
  add_file("file1.txt", 100, "This is file 1.");
  add_file("file2.txt", 200, "This is file 2.");
  add_file("file3.txt", 300, "This is file 3.");

  // Print the files
  print_files();

  // Sync the files
  sync_files();

  return 0;
}