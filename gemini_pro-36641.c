//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BLOCK_SIZE 1024
#define NUM_BLOCKS 1024
#define NUM_INODES 128

typedef struct {
  char name[32];
  int size;
  int num_blocks;
  int blocks[NUM_BLOCKS];
} inode;

typedef struct {
  char data[BLOCK_SIZE];
} block;

int main() {
  // Initialize the file system
  inode inodes[NUM_INODES];
  block blocks[NUM_BLOCKS];
  memset(inodes, 0, sizeof(inodes));
  memset(blocks, 0, sizeof(blocks));

  // Create a root directory
  strcpy(inodes[0].name, "root");
  inodes[0].size = 0;
  inodes[0].num_blocks = 0;

  // Mount the file system
  FILE *fp = fopen("filesystem.img", "wb");
  fwrite(inodes, sizeof(inode), NUM_INODES, fp);
  fwrite(blocks, sizeof(block), NUM_BLOCKS, fp);
  fclose(fp);

  // Create a file
  fp = fopen("filesystem.img", "rb+");
  fseek(fp, sizeof(inode), SEEK_SET);
  fwrite(inodes, sizeof(inode), NUM_INODES, fp);
  fseek(fp, sizeof(inode) + sizeof(block) * inodes[0].num_blocks, SEEK_SET);
  fwrite("Hello world!", 12, 1, fp);
  fclose(fp);

  // Read the file
  fp = fopen("filesystem.img", "rb");
  fseek(fp, sizeof(inode) + sizeof(block) * inodes[0].num_blocks, SEEK_SET);
  char buf[BLOCK_SIZE];
  fread(buf, 1, BLOCK_SIZE, fp);
  printf("%s\n", buf);
  fclose(fp);

  return 0;
}