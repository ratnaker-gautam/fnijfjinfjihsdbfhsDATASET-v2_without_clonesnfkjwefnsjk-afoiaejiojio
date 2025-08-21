//GEMINI-pro DATASET v1.0 Category: File Synchronizer ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdbool.h>

void sync_files(const char *src, const char *dst) {
  int src_fd = open(src, O_RDONLY);
  if (src_fd == -1) {
    perror("open(src)");
    return;
  }

  int dst_fd = open(dst, O_WRONLY | O_CREAT | O_TRUNC, 0644);
  if (dst_fd == -1) {
    perror("open(dst)");
    close(src_fd);
    return;
  }

  char buf[4096];
  ssize_t bytes_read;
  while ((bytes_read = read(src_fd, buf, sizeof(buf))) > 0) {
    if (write(dst_fd, buf, bytes_read) != bytes_read) {
      perror("write(dst)");
      close(src_fd);
      close(dst_fd);
      return;
    }
  }

  if (bytes_read == -1) {
    perror("read(src)");
    close(src_fd);
    close(dst_fd);
    return;
  }

  close(src_fd);
  close(dst_fd);
}

int main(int argc, char **argv) {
  if (argc != 3) {
    fprintf(stderr, "Usage: %s <src> <dst>\n", argv[0]);
    return EXIT_FAILURE;
  }

  sync_files(argv[1], argv[2]);

  return EXIT_SUCCESS;
}