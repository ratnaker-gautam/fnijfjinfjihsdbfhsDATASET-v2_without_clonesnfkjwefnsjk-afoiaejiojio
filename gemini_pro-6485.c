//GEMINI-pro DATASET v1.0 Category: File Synchronizer ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILES 100
#define MAX_FILE_SIZE 1024

typedef struct {
  char name[256];
  char hash[256];
  time_t last_modified;
  int size;
} file_info;

file_info files[MAX_FILES];
int num_files = 0;

void add_file(char *name, char *hash, time_t last_modified, int size) {
  if (num_files >= MAX_FILES) {
    return;
  }

  strcpy(files[num_files].name, name);
  strcpy(files[num_files].hash, hash);
  files[num_files].last_modified = last_modified;
  files[num_files].size = size;

  num_files++;
}

int find_file(char *name) {
  for (int i = 0; i < num_files; i++) {
    if (strcmp(files[i].name, name) == 0) {
      return i;
    }
  }

  return -1;
}

void print_files() {
  for (int i = 0; i < num_files; i++) {
    printf("%s %s %ld %d\n", files[i].name, files[i].hash, files[i].last_modified, files[i].size);
  }
}

int main() {
  char *files[] = {"file1.txt", "file2.txt", "file3.txt"};
  char *hashes[] = {"hash1", "hash2", "hash3"};
  time_t last_modified[] = {1659679700, 1659679701, 1659679702};
  int sizes[] = {1024, 2048, 4096};

  for (int i = 0; i < 3; i++) {
    add_file(files[i], hashes[i], last_modified[i], sizes[i]);
  }

  print_files();

  return 0;
}