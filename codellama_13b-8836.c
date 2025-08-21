//Code Llama-13B DATASET v1.0 Category: File Synchronizer ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <source file> <target file>\n", argv[0]);
        return 1;
    }

    int src_fd = open(argv[1], O_RDONLY);
    if (src_fd == -1) {
        perror("open");
        return 1;
    }

    int dst_fd = open(argv[2], O_WRONLY | O_CREAT, 0666);
    if (dst_fd == -1) {
        perror("open");
        close(src_fd);
        return 1;
    }

    char buf[BUF_SIZE];
    int bytes_read;
    while ((bytes_read = read(src_fd, buf, BUF_SIZE)) > 0) {
        if (write(dst_fd, buf, bytes_read) != bytes_read) {
            perror("write");
            close(src_fd);
            close(dst_fd);
            return 1;
        }
    }

    if (bytes_read == -1) {
        perror("read");
        close(src_fd);
        close(dst_fd);
        return 1;
    }

    if (close(src_fd) == -1) {
        perror("close");
        close(dst_fd);
        return 1;
    }

    if (close(dst_fd) == -1) {
        perror("close");
        return 1;
    }

    return 0;
}