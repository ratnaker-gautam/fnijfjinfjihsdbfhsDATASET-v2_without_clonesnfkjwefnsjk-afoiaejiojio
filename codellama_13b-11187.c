//Code Llama-13B DATASET v1.0 Category: File handling ; Style: synchronous
/*
 * File Handling Example Program in a Synchronous Style
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

#define BUFSIZE 1024

int main() {
    // Define file path and name
    char filepath[100] = "file.txt";

    // Open file in write mode
    int fd = open(filepath, O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    // Write to file
    char buf[BUFSIZE];
    snprintf(buf, BUFSIZE, "Hello, world!\n");
    write(fd, buf, strlen(buf));

    // Close file
    close(fd);

    // Open file in read mode
    fd = open(filepath, O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    // Read from file
    char read_buf[BUFSIZE];
    read(fd, read_buf, BUFSIZE);
    printf("Read from file: %s\n", read_buf);

    // Close file
    close(fd);

    // Unlink file
    unlink(filepath);

    return 0;
}