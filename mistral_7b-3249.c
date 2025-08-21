//MISTRAL-7B DATASET v1.0 Category: File handling ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

#define BUF_SIZE 1024
#define FILE_NAME "example.txt"

int main() {
    int fd, ret;
    char buf[BUF_SIZE];
    struct stat st;

    fd = open(FILE_NAME, O_RDWR | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (fd < 0) {
        perror("Error opening file");
        return 1;
    }

    if (fstat(fd, &st) < 0) {
        perror("Error fstat");
        close(fd);
        return 1;
    }

    printf("File size before writing: %ld bytes\n", (long)st.st_size);

    ret = write(fd, "Hello, World!", strlen("Hello, World!"));
    if (ret < 0) {
        perror("Error writing to file");
        close(fd);
        return 1;
    }

    lseek(fd, 0, SEEK_SET);
    ret = read(fd, buf, BUF_SIZE);
    if (ret < 0) {
        perror("Error reading from file");
        close(fd);
        return 1;
    }

    printf("Data read from file: %s\n", buf);

    if (fstat(fd, &st) < 0) {
        perror("Error fstat");
        close(fd);
        return 1;
    }

    printf("File size after writing: %ld bytes\n", (long)st.st_size);

    close(fd);

    return 0;
}