//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define BUF_SIZE 1024

void log_error(const char *msg) {
    fprintf(stderr, "Error: %s\n", msg);
    exit(1);
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        fprintf(stderr, "Usage: %s <source_file> <destination_file>\n", argv[0]);
        exit(1);
    }

    int src_fd = open(argv[1], O_RDONLY);
    if (src_fd == -1) {
        log_error("Failed to open source file");
    }

    int dst_fd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (dst_fd == -1) {
        log_error("Failed to open destination file");
    }

    char buf[BUF_SIZE];
    while (1) {
        int bytes_read = read(src_fd, buf, BUF_SIZE);
        if (bytes_read == 0) {
            break;
        }
        if (bytes_read == -1) {
            if (errno == EINTR) {
                continue;
            } else {
                log_error("Failed to read from source file");
            }
        }
        int bytes_written = write(dst_fd, buf, bytes_read);
        if (bytes_written!= bytes_read) {
            log_error("Failed to write to destination file");
        }
    }

    close(src_fd);
    close(dst_fd);
    return 0;
}