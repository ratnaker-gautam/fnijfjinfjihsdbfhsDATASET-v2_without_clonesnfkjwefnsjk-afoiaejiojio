//GEMINI-pro DATASET v1.0 Category: File Synchronizer ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

// Our beloved file synchronizer
int main(int argc, char **argv) {
    // Let's check if we have the right arguments
    if (argc != 4) {
        printf("Usage: %s <source> <destination> <compare>\n", argv[0]);
        return 1;
    }

    // Open the source file
    int fd_src = open(argv[1], O_RDONLY);
    if (fd_src == -1) {
        perror("open");
        return 1;
    }

    // Open the destination file
    int fd_dst = open(argv[2], O_WRONLY | O_CREAT, 0644);
    if (fd_dst == -1) {
        perror("open");
        return 1;
    }

    // Open the comparison file
    int fd_cmp = open(argv[3], O_RDONLY);
    if (fd_cmp == -1) {
        perror("open");
        return 1;
    }

    // Let's read the source and comparison files
    char buf_src[1024];
    char buf_cmp[1024];
    int nread_src;
    int nread_cmp;

    // Read the source file
    while ((nread_src = read(fd_src, buf_src, sizeof(buf_src))) > 0) {
        // Write to the destination file
        write(fd_dst, buf_src, nread_src);

        // Read the comparison file
        nread_cmp = read(fd_cmp, buf_cmp, sizeof(buf_cmp));

        // Compare the source and comparison files
        if (nread_cmp != nread_src || memcmp(buf_src, buf_cmp, nread_src) != 0) {
            printf("Files differ at byte %d\n", lseek(fd_src, 0, SEEK_CUR) - nread_src);
            return 1;
        }
    }

    // Close the files
    close(fd_src);
    close(fd_dst);
    close(fd_cmp);

    // Our love is eternal, our files are in sync
    printf("Files are in sync\n");
    return 0;
}