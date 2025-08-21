//Code Llama-13B DATASET v1.0 Category: File Synchronizer ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <source> <dest>\n", argv[0]);
        return 1;
    }

    char *src = argv[1];
    char *dest = argv[2];

    int src_fd = open(src, O_RDONLY);
    if (src_fd == -1) {
        perror("open");
        return 1;
    }

    int dest_fd = open(dest, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (dest_fd == -1) {
        perror("open");
        close(src_fd);
        return 1;
    }

    char buf[BUF_SIZE];
    ssize_t n;
    while ((n = read(src_fd, buf, BUF_SIZE)) > 0) {
        if (write(dest_fd, buf, n) != n) {
            perror("write");
            close(src_fd);
            close(dest_fd);
            return 1;
        }
    }

    if (n == -1) {
        perror("read");
        close(src_fd);
        close(dest_fd);
        return 1;
    }

    close(src_fd);
    close(dest_fd);

    return 0;
}