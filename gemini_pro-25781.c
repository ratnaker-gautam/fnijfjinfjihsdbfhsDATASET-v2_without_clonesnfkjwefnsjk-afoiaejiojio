//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCKSIZE 1024
#define MAXBLOCKS 1024
#define MAXFILES 128

typedef struct {
  char name[32];
  int size;
  int blocks[MAXBLOCKS];
} File;

typedef struct {
  File files[MAXFILES];
  int numfiles;
  char data[MAXBLOCKS * BLOCKSIZE];
} Filesystem;

Filesystem fs;

void init_fs() {
  fs.numfiles = 0;
  for (int i = 0; i < MAXBLOCKS * BLOCKSIZE; i++) {
    fs.data[i] = 0;
  }
}

int create_file(char *name) {
  if (fs.numfiles >= MAXFILES) {
    return -1;
  }
  strcpy(fs.files[fs.numfiles].name, name);
  fs.files[fs.numfiles].size = 0;
  fs.files[fs.numfiles].blocks[0] = -1;
  fs.numfiles++;
  return 0;
}

int write_file(char *name, char *data, int size) {
  int file_index = -1;
  for (int i = 0; i < fs.numfiles; i++) {
    if (strcmp(fs.files[i].name, name) == 0) {
      file_index = i;
      break;
    }
  }
  if (file_index == -1) {
    return -1;
  }
  int block_index = fs.files[file_index].blocks[0];
  int block_offset = 0;
  while (block_index != -1) {
    memcpy(fs.data + block_index * BLOCKSIZE, data + block_offset, BLOCKSIZE);
    block_offset += BLOCKSIZE;
    block_index = fs.files[file_index].blocks[block_index];
  }
  fs.files[file_index].size += size;
  return 0;
}

int read_file(char *name, char *data, int size) {
  int file_index = -1;
  for (int i = 0; i < fs.numfiles; i++) {
    if (strcmp(fs.files[i].name, name) == 0) {
      file_index = i;
      break;
    }
  }
  if (file_index == -1) {
    return -1;
  }
  int block_index = fs.files[file_index].blocks[0];
  int block_offset = 0;
  while (block_index != -1) {
    memcpy(data + block_offset, fs.data + block_index * BLOCKSIZE, BLOCKSIZE);
    block_offset += BLOCKSIZE;
    block_index = fs.files[file_index].blocks[block_index];
  }
  return 0;
}

int delete_file(char *name) {
  int file_index = -1;
  for (int i = 0; i < fs.numfiles; i++) {
    if (strcmp(fs.files[i].name, name) == 0) {
      file_index = i;
      break;
    }
  }
  if (file_index == -1) {
    return -1;
  }
  int block_index = fs.files[file_index].blocks[0];
  while (block_index != -1) {
    int next_block_index = fs.files[file_index].blocks[block_index];
    fs.data[block_index] = 0;
    block_index = next_block_index;
  }
  fs.numfiles--;
  return 0;
}

int main() {
  int choice = 0;
  char name[32];
  char data[BLOCKSIZE];

  init_fs();

  while (choice != 5) {
    printf("1. Create file\n2. Write file\n3. Read file\n4. Delete file\n5. Quit\n");
    scanf("%d", &choice);

    switch (choice) {
      case 1:
        printf("Enter file name: ");
        scanf("%s", name);
        if (create_file(name) == 0) {
          printf("File created successfully.\n");
        } else {
          printf("Error creating file.\n");
        }
        break;
      case 2:
        printf("Enter file name: ");
        scanf("%s", name);
        printf("Enter data to write: ");
        fgets(data, BLOCKSIZE, stdin);
        if (write_file(name, data, strlen(data)) == 0) {
          printf("File written successfully.\n");
        } else {
          printf("Error writing file.\n");
        }
        break;
      case 3:
        printf("Enter file name: ");
        scanf("%s", name);
        if (read_file(name, data, BLOCKSIZE) == 0) {
          printf("File read successfully: %s\n", data);
        } else {
          printf("Error reading file.\n");
        }
        break;
      case 4:
        printf("Enter file name: ");
        scanf("%s", name);
        if (delete_file(name) == 0) {
          printf("File deleted successfully.\n");
        } else {
          printf("Error deleting file.\n");
        }
        break;
    }
  }

  return 0;
}