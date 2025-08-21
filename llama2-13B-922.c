//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

// Function to read a file and print its contents in reverse order
void reverse_file(const char *file_name) {
    int fd = open(file_name, O_RDONLY);
    char buffer[4096];
    size_t bytes_read;

    if (fd == -1) {
        perror("Error opening file");
        return;
    }

    while ((bytes_read = read(fd, buffer, sizeof(buffer))) > 0) {
        printf("%s", buffer + bytes_read - 1);
    }

    close(fd);
}

// Function to write a file and print its contents in reverse order
void write_reverse_file(const char *file_name) {
    int fd = open(file_name, O_WRONLY);
    char buffer[4096];
    size_t bytes_written;

    if (fd == -1) {
        perror("Error opening file");
        return;
    }

    while ((bytes_written = write(fd, buffer, sizeof(buffer))) > 0) {
        printf("%s", buffer + bytes_written - 1);
    }

    close(fd);
}

int main() {
    // Example usage of reverse_file and write_reverse_file functions
    char file_name[] = "example.txt";

    // Read the file in reverse order
    reverse_file(file_name);

    // Write the file in reverse order
    write_reverse_file(file_name);

    return 0;
}