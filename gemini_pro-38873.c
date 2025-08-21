//GEMINI-pro DATASET v1.0 Category: File Synchronizer ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

#define BUF_SIZE 4096

// Function to copy a file from one location to another
int copy_file(char *src, char *dst) {
  int fd_src, fd_dst;
  char buf[BUF_SIZE];
  ssize_t nread, nwritten;

  // Open the source file for reading
  fd_src = open(src, O_RDONLY);
  if (fd_src == -1) {
    perror("open");
    return -1;
  }

  // Open the destination file for writing
  fd_dst = open(dst, O_WRONLY | O_CREAT | O_TRUNC, 0644);
  if (fd_dst == -1) {
    perror("open");
    close(fd_src);
    return -1;
  }

  // Copy the file data from source to destination
  while ((nread = read(fd_src, buf, BUF_SIZE)) > 0) {
    nwritten = write(fd_dst, buf, nread);
    if (nwritten != nread) {
      perror("write");
      close(fd_src);
      close(fd_dst);
      return -1;
    }
  }

  // Check for errors during reading
  if (nread == -1) {
    perror("read");
    close(fd_src);
    close(fd_dst);
    return -1;
  }

  // Close the source and destination files
  close(fd_src);
  close(fd_dst);

  return 0;
}

// Function to compare two files and return 1 if they are different, 0 if they are the same
int compare_files(char *file1, char *file2) {
  struct stat st1, st2;

  // Check if the files exist
  if (stat(file1, &st1) == -1) {
    perror("stat");
    return -1;
  }
  if (stat(file2, &st2) == -1) {
    perror("stat");
    return -1;
  }

  // Check if the file sizes are different
  if (st1.st_size != st2.st_size) {
    return 1;
  }

  // Check if the file contents are different
  int fd1, fd2;
  char buf1[BUF_SIZE], buf2[BUF_SIZE];
  ssize_t nread1, nread2;

  // Open the files for reading
  fd1 = open(file1, O_RDONLY);
  if (fd1 == -1) {
    perror("open");
    return -1;
  }
  fd2 = open(file2, O_RDONLY);
  if (fd2 == -1) {
    perror("open");
    close(fd1);
    return -1;
  }

  // Read the files into buffers
  nread1 = read(fd1, buf1, BUF_SIZE);
  nread2 = read(fd2, buf2, BUF_SIZE);

  // Check if the buffers are different
  while (nread1 > 0 && nread2 > 0) {
    if (memcmp(buf1, buf2, nread1) != 0) {
      close(fd1);
      close(fd2);
      return 1;
    }

    // Read the next blocks from the files
    nread1 = read(fd1, buf1, BUF_SIZE);
    nread2 = read(fd2, buf2, BUF_SIZE);
  }

  // Check for errors during reading
  if (nread1 == -1 || nread2 == -1) {
    perror("read");
    close(fd1);
    close(fd2);
    return -1;
  }

  // Close the files
  close(fd1);
  close(fd2);

  return 0;
}

// Function to synchronize two files
int sync_files(char *file1, char *file2) {
  int cmp_result;

  // Compare the files
  cmp_result = compare_files(file1, file2);
  if (cmp_result == -1) {
    return -1;
  }

  // If the files are different, copy the newer file over the older file
  if (cmp_result == 1) {
    struct stat st1, st2;

    // Get the file modification times
    stat(file1, &st1);
    stat(file2, &st2);

    // Copy the newer file over the older file
    if (st1.st_mtime > st2.st_mtime) {
      if (copy_file(file1, file2) == -1) {
        return -1;
      }
    } else {
      if (copy_file(file2, file1) == -1) {
        return -1;
      }
    }
  }

  return 0;
}

int main(int argc, char *argv[]) {
  if (argc != 3) {
    fprintf(stderr, "Usage: %s file1 file2\n", argv[0]);
    return EXIT_FAILURE;
  }

  // Synchronize the two files
  if (sync_files(argv[1], argv[2]) == -1) {
    perror("sync_files");
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}