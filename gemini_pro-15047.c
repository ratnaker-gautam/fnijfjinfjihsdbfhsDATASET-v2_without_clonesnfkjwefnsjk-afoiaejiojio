//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <string.h>

#define BUF_SIZE 4096

void copy_file(char *src, char *dst) {
  int src_fd, dst_fd;
  char buf[BUF_SIZE];
  ssize_t nread;

  src_fd = open(src, O_RDONLY);
  if (src_fd == -1) {
    perror("open source file");
    exit(EXIT_FAILURE);
  }

  dst_fd = open(dst, O_WRONLY | O_CREAT | O_TRUNC, 0644);
  if (dst_fd == -1) {
    perror("open destination file");
    exit(EXIT_FAILURE);
  }

  while ((nread = read(src_fd, buf, BUF_SIZE)) > 0) {
    if (write(dst_fd, buf, nread) == -1) {
      perror("write destination file");
      exit(EXIT_FAILURE);
    }
  }

  if (nread == -1) {
    perror("read source file");
    exit(EXIT_FAILURE);
  }

  if (close(src_fd) == -1) {
    perror("close source file");
    exit(EXIT_FAILURE);
  }

  if (close(dst_fd) == -1) {
    perror("close destination file");
    exit(EXIT_FAILURE);
  }
}

void backup_file(char *src, char *dst) {
  struct stat st;
  char backup_file[1024];

  if (stat(src, &st) == -1) {
    perror("stat source file");
    exit(EXIT_FAILURE);
  }

  snprintf(backup_file, 1024, "%s.%ld", dst, st.st_mtime);

  copy_file(src, backup_file);
}

int main(int argc, char *argv[]) {
  if (argc != 3) {
    fprintf(stderr, "Usage: %s <source file> <destination file>\n", argv[0]);
    exit(EXIT_FAILURE);
  }

  backup_file(argv[1], argv[2]);

  return EXIT_SUCCESS;
}