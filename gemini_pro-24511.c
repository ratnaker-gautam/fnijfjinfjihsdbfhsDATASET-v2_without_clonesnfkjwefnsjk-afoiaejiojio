//GEMINI-pro DATASET v1.0 Category: System administration ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

int main() {
    int fd;

    // Create a new file with read/write permissions for the owner only.
    fd = open("myfile.txt", O_CREAT | O_RDWR, S_IRUSR | S_IWUSR);
    if (fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    // Write some data to the file.
    const char *data = "Hello, world!\n";
    ssize_t bytes_written = write(fd, data, strlen(data));
    if (bytes_written == -1) {
        perror("write");
        exit(EXIT_FAILURE);
    }

    // Close the file.
    if (close(fd) == -1) {
        perror("close");
        exit(EXIT_FAILURE);
    }

    // Change the file's owner to the current user.
    if (chown("myfile.txt", getuid(), getgid()) == -1) {
        perror("chown");
        exit(EXIT_FAILURE);
    }

    // Change the file's permissions to read-only for all users.
    if (chmod("myfile.txt", S_IRUSR | S_IRGRP | S_IROTH) == -1) {
        perror("chmod");
        exit(EXIT_FAILURE);
    }

    // Print the file's contents.
    fd = open("myfile.txt", O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    char buffer[1024];
    ssize_t bytes_read;
    while ((bytes_read = read(fd, buffer, sizeof(buffer))) > 0) {
        fwrite(buffer, bytes_read, 1, stdout);
    }
    if (bytes_read == -1) {
        perror("read");
        exit(EXIT_FAILURE);
    }

    // Close the file.
    if (close(fd) == -1) {
        perror("close");
        exit(EXIT_FAILURE);
    }

    return EXIT_SUCCESS;
}