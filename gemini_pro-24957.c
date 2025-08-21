//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_SIZE 512
#define NUM_BLOCKS 1024

// Inode structure
typedef struct {
  int size;
  int blocks[10];
} inode;

// Directory entry structure
typedef struct {
  char name[32];
  int inode_num;
} dirent;

// File system structure
typedef struct {
  inode inodes[NUM_BLOCKS];
  dirent directory[NUM_BLOCKS];
  char data[NUM_BLOCKS * BLOCK_SIZE];
} fs;

// Initialize the file system
void init_fs(fs *fs) {
  memset(fs, 0, sizeof(fs));
  fs->inodes[0].size = sizeof(dirent) * NUM_BLOCKS;
  fs->inodes[0].blocks[0] = 0;
  for (int i = 0; i < NUM_BLOCKS; i++) {
    fs->directory[i].inode_num = -1;
  }
}

// Create a new file
int create_file(fs *fs, char *name) {
  // Find an empty inode
  int inode_num = -1;
  for (int i = 0; i < NUM_BLOCKS; i++) {
    if (fs->inodes[i].size == 0) {
      inode_num = i;
      break;
    }
  }

  // If no empty inode found, return error
  if (inode_num == -1) {
    return -1;
  }

  // Create a new directory entry
  int dir_entry_num = -1;
  for (int i = 0; i < NUM_BLOCKS; i++) {
    if (fs->directory[i].inode_num == -1) {
      dir_entry_num = i;
      break;
    }
  }

  // If no empty directory entry found, return error
  if (dir_entry_num == -1) {
    return -1;
  }

  // Set the directory entry
  strcpy(fs->directory[dir_entry_num].name, name);
  fs->directory[dir_entry_num].inode_num = inode_num;

  // Return the inode number of the new file
  return inode_num;
}

// Open a file
int open_file(fs *fs, char *name) {
  // Find the directory entry for the file
  int dir_entry_num = -1;
  for (int i = 0; i < NUM_BLOCKS; i++) {
    if (strcmp(fs->directory[i].name, name) == 0) {
      dir_entry_num = i;
      break;
    }
  }

  // If no directory entry found, return error
  if (dir_entry_num == -1) {
    return -1;
  }

  // Return the inode number of the file
  return fs->directory[dir_entry_num].inode_num;
}

// Read from a file
int read_file(fs *fs, int inode_num, char *buf, int offset, int len) {
  // Check if the offset is within the file size
  if (offset >= fs->inodes[inode_num].size) {
    return -1;
  }

  // Check if the length is within the file size
  if (offset + len > fs->inodes[inode_num].size) {
    len = fs->inodes[inode_num].size - offset;
  }

  // Read the data from the file
  memcpy(buf, fs->data + fs->inodes[inode_num].blocks[offset / BLOCK_SIZE] + offset % BLOCK_SIZE, len);

  // Return the number of bytes read
  return len;
}

// Write to a file
int write_file(fs *fs, int inode_num, char *buf, int offset, int len) {
  // Check if the offset is within the file size
  if (offset >= fs->inodes[inode_num].size) {
    return -1;
  }

  // Check if the length is within the file size
  if (offset + len > fs->inodes[inode_num].size) {
    len = fs->inodes[inode_num].size - offset;
  }

  // Write the data to the file
  memcpy(fs->data + fs->inodes[inode_num].blocks[offset / BLOCK_SIZE] + offset % BLOCK_SIZE, buf, len);

  // Update the file size
  if (offset + len > fs->inodes[inode_num].size) {
    fs->inodes[inode_num].size = offset + len;
  }

  // Return the number of bytes written
  return len;
}

// Close a file
int close_file(fs *fs, int inode_num) {
  // Do nothing

  // Return 0 to indicate success
  return 0;
}

// Delete a file
int delete_file(fs *fs, char *name) {
  // Find the directory entry for the file
  int dir_entry_num = -1;
  for (int i = 0; i < NUM_BLOCKS; i++) {
    if (strcmp(fs->directory[i].name, name) == 0) {
      dir_entry_num = i;
      break;
    }
  }

  // If no directory entry found, return error
  if (dir_entry_num == -1) {
    return -1;
  }

  // Free the inode
  fs->inodes[fs->directory[dir_entry_num].inode_num].size = 0;

  // Free the directory entry
  fs->directory[dir_entry_num].inode_num = -1;

  // Return 0 to indicate success
  return 0;
}

// Print the file system
void print_fs(fs *fs) {
  printf("Inodes:\n");
  for (int i = 0; i < NUM_BLOCKS; i++) {
    printf("%d: size = %d, blocks = [", i, fs->inodes[i].size);
    for (int j = 0; j < 10; j++) {
      printf("%d, ", fs->inodes[i].blocks[j]);
    }
    printf("]\n");
  }

  printf("\nDirectory:\n");
  for (int i = 0; i < NUM_BLOCKS; i++) {
    printf("%d: name = %s, inode_num = %d\n", i, fs->directory[i].name, fs->directory[i].inode_num);
  }

  printf("\nData:\n");
  for (int i = 0; i < NUM_BLOCKS * BLOCK_SIZE; i++) {
    printf("%c", fs->data[i]);
  }

  printf("\n");
}

int main() {
  // Create a new file system
  fs fs;
  init_fs(&fs);

  // Create a new file
  int inode_num = create_file(&fs, "file.txt");

  // Open the file
  inode_num = open_file(&fs, "file.txt");

  // Write to the file
  write_file(&fs, inode_num, "Hello, world!", 0, 13);

  // Read from the file
  char buf[1024];
  read_file(&fs, inode_num, buf, 0, 13);

  // Print the file contents
  printf("%s\n", buf);

  // Close the file
  close_file(&fs, inode_num);

  // Delete the file
  delete_file(&fs, "file.txt");

  // Print the file system
  print_fs(&fs);

  return 0;
}