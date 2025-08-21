//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Our very own FS!
typedef struct {
  char name[20];
  int size;
  int blocks;
} File;

// Our very own disk!
#define DISK_SIZE 1024
char disk[DISK_SIZE];

// Our very own file system!
File files[10];
int num_files = 0;

// Our very own OS!
void create_file(char *name, int size) {
  if (num_files >= 10) {
    printf("Disk full!\n");
    return;
  }

  strcpy(files[num_files].name, name);
  files[num_files].size = size;
  files[num_files].blocks = (size + DISK_SIZE - 1) / DISK_SIZE;

  if (files[num_files].blocks > DISK_SIZE) {
    printf("File too big!\n");
    return;
  }

  for (int i = 0; i < files[num_files].blocks; i++) {
    disk[i] = 'a' + num_files;
  }

  num_files++;
}

void delete_file(char *name) {
  for (int i = 0; i < num_files; i++) {
    if (strcmp(files[i].name, name) == 0) {
      for (int j = 0; j < files[i].blocks; j++) {
        disk[j] = 0;
      }

      num_files--;

      // Move the rest of the files down
      for (int j = i; j < num_files; j++) {
        files[j] = files[j + 1];
      }

      return;
    }
  }

  printf("File not found!\n");
}

void list_files() {
  for (int i = 0; i < num_files; i++) {
    printf("%s (%d bytes)\n", files[i].name, files[i].size);
  }
}

int main() {
  // Create some files
  create_file("file1", 100);
  create_file("file2", 200);
  create_file("file3", 300);

  // List the files
  list_files();

  // Delete a file
  delete_file("file2");

  // List the files again
  list_files();

  return 0;
}