//Falcon2-11B DATASET v1.0 Category: File system simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

int createFile(const char* filename, int mode) {
    int fd = open(filename, O_CREAT | O_WRONLY, mode);
    if (fd < 0) {
        perror("Error creating file");
        return -1;
    }
    return fd;
}

int openFile(const char* filename) {
    int fd = open(filename, O_RDWR);
    if (fd < 0) {
        perror("Error opening file");
        return -1;
    }
    return fd;
}

int writeFile(int fd, const char* data) {
    return write(fd, data, strlen(data));
}

int closeFile(int fd) {
    return close(fd);
}

int main() {
    const char* filename = "myfile.txt";
    const int mode = S_IRUSR | S_IWUSR;
    int fd = createFile(filename, mode);
    if (fd < 0) {
        perror("Error creating file");
        return 1;
    }

    const char* data = "Hello, World!";
    writeFile(fd, data);

    closeFile(fd);
    return 0;
}