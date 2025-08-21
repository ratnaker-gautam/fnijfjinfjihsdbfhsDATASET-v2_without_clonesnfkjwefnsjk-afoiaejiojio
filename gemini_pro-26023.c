//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_SIZE 512
#define NUM_BLOCKS 1024
#define NUM_INODES 128

struct inode {
  int size;
  int blocks[10];
};

struct directory_entry {
  char name[32];
  int inode;
};

struct block {
  char data[BLOCK_SIZE];
};

struct file_system {
  struct inode inodes[NUM_INODES];
  struct directory_entry directory[NUM_INODES];
  struct block blocks[NUM_BLOCKS];
};

struct file_system fs;

void init_file_system() {
  for (int i = 0; i < NUM_INODES; i++) {
    fs.inodes[i].size = 0;
    for (int j = 0; j < 10; j++) {
      fs.inodes[i].blocks[j] = -1;
    }
  }

  for (int i = 0; i < NUM_INODES; i++) {
    strcpy(fs.directory[i].name, "");
    fs.directory[i].inode = -1;
  }

  for (int i = 0; i < NUM_BLOCKS; i++) {
    for (int j = 0; j < BLOCK_SIZE; j++) {
      fs.blocks[i].data[j] = '\0';
    }
  }
}

int create_file(char *name) {
  for (int i = 0; i < NUM_INODES; i++) {
    if (strcmp(fs.directory[i].name, name) == 0) {
      return -1;
    }
  }

  for (int i = 0; i < NUM_INODES; i++) {
    if (fs.directory[i].inode == -1) {
      strcpy(fs.directory[i].name, name);
      fs.directory[i].inode = i;
      return i;
    }
  }

  return -1;
}

int open_file(char *name) {
  for (int i = 0; i < NUM_INODES; i++) {
    if (strcmp(fs.directory[i].name, name) == 0) {
      return i;
    }
  }

  return -1;
}

int write_file(int inode, char *data, int size) {
  int num_blocks = (size + BLOCK_SIZE - 1) / BLOCK_SIZE;

  for (int i = 0; i < num_blocks; i++) {
    int block_index = fs.inodes[inode].blocks[i];

    if (block_index == -1) {
      for (int j = 0; j < NUM_BLOCKS; j++) {
        if (fs.blocks[j].data[0] == '\0') {
          fs.blocks[j].data[0] = '1';
          fs.inodes[inode].blocks[i] = j;
          break;
        }
      }
    }

    if (fs.inodes[inode].blocks[i] == -1) {
      return -1;
    }

    memcpy(fs.blocks[fs.inodes[inode].blocks[i]].data, data + i * BLOCK_SIZE, BLOCK_SIZE);
  }

  fs.inodes[inode].size = size;

  return size;
}

int read_file(int inode, char *data, int size) {
  int num_blocks = (size + BLOCK_SIZE - 1) / BLOCK_SIZE;

  for (int i = 0; i < num_blocks; i++) {
    int block_index = fs.inodes[inode].blocks[i];

    if (block_index == -1) {
      return -1;
    }

    memcpy(data + i * BLOCK_SIZE, fs.blocks[block_index].data, BLOCK_SIZE);
  }

  return size;
}

int close_file(int inode) {
  for (int i = 0; i < 10; i++) {
    fs.inodes[inode].blocks[i] = -1;
  }

  fs.inodes[inode].size = 0;

  return 0;
}

int main() {
  init_file_system();

  int file1 = create_file("file1.txt");
  if (file1 == -1) {
    printf("Error creating file1.txt\n");
    return 1;
  }

  int size = write_file(file1, "Hello, world!", 13);
  if (size == -1) {
    printf("Error writing to file1.txt\n");
    return 1;
  }

  char data[13];
  size = read_file(file1, data, 13);
  if (size == -1) {
    printf("Error reading from file1.txt\n");
    return 1;
  }

  printf("Data read from file1.txt: %s\n", data);

  close_file(file1);

  return 0;
}