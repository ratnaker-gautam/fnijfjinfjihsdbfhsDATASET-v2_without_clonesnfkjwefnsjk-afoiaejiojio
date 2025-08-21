//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define BUFSIZE 1024

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <source file> <backup file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the source file
    int fd_src = open(argv[1], O_RDONLY);
    if (fd_src == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    // Get the size of the source file
    struct stat statbuf;
    if (fstat(fd_src, &statbuf) == -1) {
        perror("fstat");
        close(fd_src);
        return EXIT_FAILURE;
    }

    // Open the backup file
    int fd_dst = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, statbuf.st_mode);
    if (fd_dst == -1) {
        perror("open");
        close(fd_src);
        return EXIT_FAILURE;
    }

    // Create a buffer
    char buf[BUFSIZE];

    // Read from the source file and write to the backup file
    while (1) {
        int bytes_read = read(fd_src, buf, BUFSIZE);
        if (bytes_read == -1) {
            perror("read");
            close(fd_src);
            close(fd_dst);
            return EXIT_FAILURE;
        } else if (bytes_read == 0) {
            break;
        }

        if (write(fd_dst, buf, bytes_read) == -1) {
            perror("write");
            close(fd_src);
            close(fd_dst);
            return EXIT_FAILURE;
        }
    }

    // Close the files
    close(fd_src);
    close(fd_dst);

    return EXIT_SUCCESS;
}