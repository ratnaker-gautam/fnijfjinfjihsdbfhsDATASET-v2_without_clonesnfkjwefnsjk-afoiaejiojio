//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

#define BUF_SIZE 1024

void sync_file(int fd1, int fd2) {
    char buf[BUF_SIZE];
    int nread, nwrite;

    while ((nread = read(fd1, buf, BUF_SIZE)) > 0) {
        if (lseek(fd2, 0, SEEK_END)!= lseek(fd1, 0, SEEK_END)) {
            write(fd2, buf, nread);
        }
    }

    if (nread == -1) {
        fprintf(stderr, "Error reading file 1\n");
        exit(1);
    }

    if (lseek(fd1, 0, SEEK_SET)!= lseek(fd2, 0, SEEK_SET)) {
        fprintf(stderr, "Files are not synchronized\n");
        exit(1);
    }
}

int main(int argc, char *argv[]) {
    int fd1, fd2;

    if (argc!= 3) {
        fprintf(stderr, "Usage: %s file1 file2\n", argv[0]);
        exit(1);
    }

    fd1 = open(argv[1], O_RDONLY);
    if (fd1 == -1) {
        fprintf(stderr, "Error opening file 1\n");
        exit(1);
    }

    fd2 = open(argv[2], O_RDWR);
    if (fd2 == -1) {
        fprintf(stderr, "Error opening file 2\n");
        exit(1);
    }

    sync_file(fd1, fd2);

    close(fd1);
    close(fd2);

    return 0;
}