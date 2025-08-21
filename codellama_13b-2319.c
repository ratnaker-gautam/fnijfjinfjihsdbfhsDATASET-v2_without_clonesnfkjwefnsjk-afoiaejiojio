//Code Llama-13B DATASET v1.0 Category: File Synchronizer ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define BUFFER_SIZE 4096

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <source> <destination>\n", argv[0]);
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

    char buffer[BUFFER_SIZE];
    ssize_t nread;

    while ((nread = read(src_fd, buffer, BUFFER_SIZE)) > 0) {
        if (write(dst_fd, buffer, nread) != nread) {
            perror("write");
            close(src_fd);
            close(dst_fd);
            return 1;
        }
    }

    if (nread == -1) {
        perror("read");
        close(src_fd);
        close(dst_fd);
        return 1;
    }

    close(src_fd);
    close(dst_fd);

    return 0;
}