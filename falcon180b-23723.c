//Falcon-180B DATASET v1.0 Category: File handling ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

void read_file(int fd) {
    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;

    while ((bytes_read = read(fd, buffer, BUFFER_SIZE)) > 0) {
        buffer[bytes_read] = '\0';
        printf("%s", buffer);
    }
}

void write_file(int fd) {
    char buffer[BUFFER_SIZE];
    ssize_t bytes_written;

    while (fgets(buffer, BUFFER_SIZE, stdin)!= NULL) {
        bytes_written = write(fd, buffer, strlen(buffer));
        if (bytes_written < 0) {
            perror("write");
            exit(1);
        }
    }
}

int main() {
    int fd;

    if ((fd = open("example.txt", O_RDWR)) < 0) {
        perror("open");
        exit(1);
    }

    printf("Enter text to write to file:\n");
    write_file(fd);

    printf("Press enter to read file:\n");
    getchar();

    read_file(fd);

    close(fd);

    return 0;
}