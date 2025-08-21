//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>
#include <fcntl.h>
#include <utime.h>

#define MAX_FILE_SIZE 1024 * 1024 * 10
#define MAX_BUFFER_SIZE 1024

void create_file(const char *filename) {
    int fd;
    char buffer[MAX_BUFFER_SIZE];
    struct utimbuf ut;

    if ((fd = open(filename, O_CREAT | O_RDWR | O_TRUNC, 0666)) == -1) {
        perror("Error opening file");
        return;
    }

    strcpy(buffer, "Hello, world!");
    write(fd, buffer, strlen(buffer));

    ut.actime = ut.modtime = time(NULL);
    ut.modtime = (ut.modtime + 1) % 2; // set the modification time to 1 second ago
    utime(filename, &ut);

    close(fd);
}

void read_file(const char *filename) {
    int fd;
    char buffer[MAX_BUFFER_SIZE];
    struct stat stat_info;

    if ((fd = open(filename, O_RDONLY, 0666)) == -1) {
        perror("Error opening file");
        return;
    }

    if (fstat(fd, &stat_info) == -1) {
        perror("Error getting file status");
        return;
    }

    if (stat_info.st_size > MAX_FILE_SIZE) {
        fprintf(stderr, "File %s is too large to read\n", filename);
        close(fd);
        return;
    }

    read(fd, buffer, stat_info.st_size);
    printf("File contents: %s\n", buffer);

    close(fd);
}

void append_file(const char *filename) {
    int fd;
    char buffer[MAX_BUFFER_SIZE];
    struct utimbuf ut;

    if ((fd = open(filename, O_APPEND | O_RDWR, 0666)) == -1) {
        perror("Error opening file");
        return;
    }

    strcpy(buffer, "Hello, world again!");
    write(fd, buffer, strlen(buffer));

    ut.actime = ut.modtime = time(NULL);
    ut.modtime = (ut.modtime + 1) % 2; // set the modification time to 1 second ago
    utime(filename, &ut);

    close(fd);
}

int main() {
    const char *filenames[] = {"example1.txt", "example2.txt", "example3.txt"};
    int i;

    for (i = 0; i < sizeof(filenames) / sizeof(filenames[0]); i++) {
        create_file(filenames[i]);
        read_file(filenames[i]);
        append_file(filenames[i]);
    }

    return 0;
}