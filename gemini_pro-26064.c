//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>

#define BLKSIZE 1024
#define NBLKS 1024
#define NFILES 100

struct file {
  char name[32];
  int size;
  int blocks[NBLKS];
};

struct inode {
  int size;
  int blocks[NBLKS];
  int nlinks;
  int refcount;
};

struct superblock {
  int nblocks;
  int ninodes;
  int nfiles;
  int freelist[NBLKS];
  int nfree;
};

struct fs {
  struct superblock sb;
  struct inode inodes[NBLKS];
  struct file files[NFILES];
  char data[NBLKS * BLKSIZE];
};

struct fs fs;

void init_fs() {
  fs.sb.nblocks = NBLKS;
  fs.sb.ninodes = NFILES;
  fs.sb.nfiles = NFILES;
  fs.sb.nfree = NBLKS - NFILES - 1;
  for (int i = 0; i < NBLKS; i++) {
    fs.sb.freelist[i] = i + 1;
  }
  fs.sb.freelist[NBLKS - 1] = -1;
}

int get_free_block() {
  if (fs.sb.nfree == 0) {
    return -1;
  }
  int block = fs.sb.freelist[0];
  fs.sb.freelist[0] = fs.sb.freelist[fs.sb.nfree - 1];
  fs.sb.nfree--;
  return block;
}

void free_block(int block) {
  fs.sb.freelist[fs.sb.nfree++] = block;
}

int get_inode(char *name) {
  for (int i = 0; i < fs.sb.ninodes; i++) {
    if (strcmp(fs.files[i].name, name) == 0) {
      return i;
    }
  }
  return -1;
}

int create_file(char *name) {
  int inode = get_inode(name);
  if (inode != -1) {
    return -1;
  }
  for (int i = 0; i < fs.sb.ninodes; i++) {
    if (fs.files[i].name[0] == '\0') {
      strcpy(fs.files[i].name, name);
      fs.files[i].size = 0;
      fs.files[i].blocks[0] = get_free_block();
      fs.inodes[i].size = 0;
      fs.inodes[i].blocks[0] = fs.files[i].blocks[0];
      fs.inodes[i].nlinks = 1;
      fs.inodes[i].refcount = 1;
      return i;
    }
  }
  return -1;
}

int write_file(char *name, char *data, int size) {
  int inode = get_inode(name);
  if (inode == -1) {
    return -1;
  }
  if (fs.inodes[inode].size + size > NBLKS * BLKSIZE) {
    return -1;
  }
  int blocks_needed = (fs.inodes[inode].size + size + BLKSIZE - 1) / BLKSIZE;
  for (int i = fs.inodes[inode].size / BLKSIZE; i < blocks_needed; i++) {
    fs.inodes[inode].blocks[i] = get_free_block();
  }
  fs.inodes[inode].size += size;
  memcpy(fs.data + fs.inodes[inode].blocks[fs.inodes[inode].size / BLKSIZE] * BLKSIZE + fs.inodes[inode].size % BLKSIZE, data, size);
  return size;
}

int read_file(char *name, char *data, int size) {
  int inode = get_inode(name);
  if (inode == -1) {
    return -1;
  }
  if (size > fs.inodes[inode].size) {
    size = fs.inodes[inode].size;
  }
  memcpy(data, fs.data + fs.inodes[inode].blocks[fs.inodes[inode].size / BLKSIZE] * BLKSIZE + fs.inodes[inode].size % BLKSIZE, size);
  return size;
}

int main() {
  init_fs();
  int fd = create_file("hello.txt");
  write_file("hello.txt", "Hello, world!\n", 13);
  char buf[1024];
  read_file("hello.txt", buf, 1024);
  printf("%s", buf);
  return 0;
}