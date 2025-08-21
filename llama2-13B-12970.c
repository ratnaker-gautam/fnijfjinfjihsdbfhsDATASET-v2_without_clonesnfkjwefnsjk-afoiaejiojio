//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define BUFFER_SIZE 4096

// Function to read a file line by line and print it to the console
void read_file(const char *filename) {
    int fd = open(filename, O_RDONLY);
    if (fd == -1) {
        perror("Error opening file");
        return;
    }

    char buffer[BUFFER_SIZE];
    size_t bytes_read;

    while ((bytes_read = read(fd, buffer, BUFFER_SIZE)) > 0) {
        printf("%s", buffer);
        if (bytes_read < BUFFER_SIZE) {
            break;
        }
    }

    close(fd);
}

// Function to write a file line by line and print it to the console
void write_file(const char *filename) {
    int fd = open(filename, O_CREAT | O_TRUNC | O_WRONLY, 0644);
    if (fd == -1) {
        perror("Error creating file");
        return;
    }

    char buffer[BUFFER_SIZE];
    size_t bytes_written;

    while (1) {
        printf("%s", buffer);
        bytes_written = write(fd, buffer, strlen(buffer));
        if (bytes_written < strlen(buffer)) {
            break;
        }
    }

    close(fd);
}

int main() {
    // Example usage of read_file and write_file functions
    read_file("example.txt");
    write_file("example2.txt");

    return 0;
}