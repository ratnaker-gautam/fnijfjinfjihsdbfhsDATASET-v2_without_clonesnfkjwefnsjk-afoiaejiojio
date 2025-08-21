//GEMINI-pro DATASET v1.0 Category: File Synchronizer ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define BUF_SIZE 4096

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <source> <destination>\n", argv[0]);
        return 1;
    }

    int src_fd, dst_fd;
    char buf[BUF_SIZE];
    int nread;

    src_fd = open(argv[1], O_RDONLY);
    if (src_fd == -1) {
        perror("open");
        return 1;
    }

    dst_fd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (dst_fd == -1) {
        perror("open");
        return 1;
    }

    while ((nread = read(src_fd, buf, BUF_SIZE)) > 0) {
        if (write(dst_fd, buf, nread) != nread) {
            perror("write");
            return 1;
        }
    }

    if (nread == -1) {
        perror("read");
        return 1;
    }

    if (close(src_fd) == -1) {
        perror("close");
        return 1;
    }

    if (close(dst_fd) == -1) {
        perror("close");
        return 1;
    }

    return 0;
}