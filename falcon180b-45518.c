//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_LINE 1024

typedef struct {
    int fd;
    char *filename;
} file_t;

void sync_files(file_t *file1, file_t *file2) {
    char buffer1[MAX_LINE];
    char buffer2[MAX_LINE];
    int bytes_read1, bytes_read2;
    off_t file_size1, file_size2;

    file_size1 = lseek(file1->fd, 0, SEEK_END);
    file_size2 = lseek(file2->fd, 0, SEEK_END);

    if (file_size1!= file_size2) {
        printf("Files are not the same size.\n");
        exit(1);
    }

    lseek(file1->fd, 0, SEEK_SET);
    lseek(file2->fd, 0, SEEK_SET);

    while ((bytes_read1 = read(file1->fd, buffer1, MAX_LINE)) > 0 &&
           (bytes_read2 = read(file2->fd, buffer2, MAX_LINE)) > 0) {
        if (strcmp(buffer1, buffer2)!= 0) {
            printf("Files are different.\n");
            exit(1);
        }
    }

    if (bytes_read1!= bytes_read2) {
        printf("Files are not the same size.\n");
        exit(1);
    }
}

int main(int argc, char *argv[]) {
    file_t file1, file2;

    if (argc!= 3) {
        printf("Usage: %s file1 file2\n", argv[0]);
        exit(1);
    }

    file1.fd = open(argv[1], O_RDONLY);
    if (file1.fd == -1) {
        perror("open");
        exit(1);
    }

    file2.fd = open(argv[2], O_RDONLY);
    if (file2.fd == -1) {
        perror("open");
        exit(1);
    }

    sync_files(&file1, &file2);

    close(file1.fd);
    close(file2.fd);

    return 0;
}