//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLKSIZE 1024
#define NBLKS 1024
#define NFILES 32

typedef struct {
  char name[16];
  int size;
  int blocks[NBLKS];
} file;

typedef struct {
  file files[NFILES];
  char data[NBLKS][BLKSIZE];
} disk;

disk disk1;

void init_disk() {
  memset(&disk1, 0, sizeof(disk));
}

int find_file(char *name) {
  for (int i = 0; i < NFILES; i++) {
    if (strcmp(disk1.files[i].name, name) == 0) {
      return i;
    }
  }
  return -1;
}

int create_file(char *name) {
  int i;
  for (i = 0; i < NFILES; i++) {
    if (disk1.files[i].size == 0) {
      break;
    }
  }
  if (i == NFILES) {
    return -1;
  }
  strcpy(disk1.files[i].name, name);
  disk1.files[i].size = 0;
  return i;
}

int write_file(char *name, char *data, int size) {
  int i, j;
  int file_index = find_file(name);
  if (file_index == -1) {
    return -1;
  }
  if (disk1.files[file_index].size + size > NBLKS * BLKSIZE) {
    return -1;
  }
  for (i = 0, j = 0; i < size; i += BLKSIZE, j++) {
    memcpy(disk1.data[disk1.files[file_index].blocks[j]], data + i, BLKSIZE);
  }
  disk1.files[file_index].size += size;
  return 0;
}

int read_file(char *name, char *data, int size) {
  int i, j;
  int file_index = find_file(name);
  if (file_index == -1) {
    return -1;
  }
  if (size > disk1.files[file_index].size) {
    return -1;
  }
  for (i = 0, j = 0; i < size; i += BLKSIZE, j++) {
    memcpy(data + i, disk1.data[disk1.files[file_index].blocks[j]], BLKSIZE);
  }
  return 0;
}

int main() {
  init_disk();

  int file_index = create_file("myfile");
  if (file_index == -1) {
    printf("Error creating file.\n");
    return 1;
  }

  char data[] = "Hello, world!";
  int size = strlen(data);
  if (write_file("myfile", data, size) == -1) {
    printf("Error writing to file.\n");
    return 1;
  }

  char data2[size];
  if (read_file("myfile", data2, size) == -1) {
    printf("Error reading from file.\n");
    return 1;
  }

  printf("Read data: %s\n", data2);

  return 0;
}