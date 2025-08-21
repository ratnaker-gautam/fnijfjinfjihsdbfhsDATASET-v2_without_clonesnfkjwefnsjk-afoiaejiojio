//Code Llama-13B DATASET v1.0 Category: System administration ; Style: secure
/*
 * C Program to Demonstrate Secure System Administration
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

// Function to check if a file exists
int file_exists(const char *filename) {
    struct stat buffer;
    return (stat (filename, &buffer) == 0);
}

// Function to create a new file
int create_file(const char *filename) {
    int fd = open(filename, O_CREAT | O_WRONLY, 0600);
    if (fd == -1) {
        perror("Error creating file");
        return -1;
    }
    close(fd);
    return 0;
}

// Function to delete a file
int delete_file(const char *filename) {
    int result = unlink(filename);
    if (result == -1) {
        perror("Error deleting file");
        return -1;
    }
    return 0;
}

// Function to read a file
int read_file(const char *filename) {
    int fd = open(filename, O_RDONLY);
    if (fd == -1) {
        perror("Error reading file");
        return -1;
    }
    // Read file contents
    char buffer[BUFSIZ];
    ssize_t bytes_read = read(fd, buffer, BUFSIZ);
    if (bytes_read == -1) {
        perror("Error reading file");
        return -1;
    }
    close(fd);
    return 0;
}

// Function to write to a file
int write_file(const char *filename, const char *data) {
    int fd = open(filename, O_WRONLY);
    if (fd == -1) {
        perror("Error writing file");
        return -1;
    }
    // Write data to file
    ssize_t bytes_written = write(fd, data, strlen(data));
    if (bytes_written == -1) {
        perror("Error writing file");
        return -1;
    }
    close(fd);
    return 0;
}

int main() {
    // Create a new file
    create_file("test.txt");

    // Read file contents
    read_file("test.txt");

    // Write data to file
    write_file("test.txt", "Hello, World!");

    // Delete file
    delete_file("test.txt");

    return 0;
}