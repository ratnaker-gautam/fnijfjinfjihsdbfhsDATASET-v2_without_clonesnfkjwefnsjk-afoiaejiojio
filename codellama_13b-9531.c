//Code Llama-13B DATASET v1.0 Category: File Synchronizer ; Style: Ken Thompson
// File Synchronizer in Ken Thompson style
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_BUF 1024

int main(int argc, char *argv[]) {
  if (argc != 3) {
    printf("Usage: %s <src_file> <dst_file>\n", argv[0]);
    return 1;
  }

  int src_fd, dst_fd;
  char src_buf[MAX_BUF], dst_buf[MAX_BUF];
  struct stat src_stat, dst_stat;

  if ((src_fd = open(argv[1], O_RDONLY)) == -1) {
    perror("open src file");
    return 1;
  }

  if ((dst_fd = open(argv[2], O_WRONLY | O_CREAT, 0644)) == -1) {
    perror("open dst file");
    return 1;
  }

  while (1) {
    if (read(src_fd, src_buf, MAX_BUF) == -1) {
      perror("read src file");
      return 1;
    }

    if (write(dst_fd, dst_buf, MAX_BUF) == -1) {
      perror("write dst file");
      return 1;
    }

    if (fstat(src_fd, &src_stat) == -1) {
      perror("fstat src file");
      return 1;
    }

    if (fstat(dst_fd, &dst_stat) == -1) {
      perror("fstat dst file");
      return 1;
    }

    if (src_stat.st_size == dst_stat.st_size) {
      break;
    }
  }

  close(src_fd);
  close(dst_fd);

  return 0;
}