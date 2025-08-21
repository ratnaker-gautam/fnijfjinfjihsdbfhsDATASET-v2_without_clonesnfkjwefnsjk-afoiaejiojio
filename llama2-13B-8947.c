//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

// Function to read a file line by line
void read_file(const char *filename) {
    int fd = open(filename, O_RDONLY);
    if (fd == -1) {
        perror("Error opening file");
        return;
    }

    char buffer[BUFFER_SIZE];
    size_t bytes_read;

    while ((bytes_read = read(fd, buffer, BUFFER_SIZE)) > 0) {
        // Process the read data
        printf("%s\n", buffer);
    }

    close(fd);
}

// Function to write a file line by line
void write_file(const char *filename) {
    int fd = open(filename, O_WRONLY | O_CREAT, 0644);
    if (fd == -1) {
        perror("Error creating file");
        return;
    }

    char buffer[BUFFER_SIZE];
    size_t bytes_written;

    while (1) {
        printf("Enter a line: ");
        fgets(buffer, BUFFER_SIZE, stdin);
        bytes_written = write(fd, buffer, strlen(buffer));
        if (bytes_written == -1) {
            perror("Error writing to file");
            break;
        }
    }

    close(fd);
}

int main() {
    char *filenames[] = {"example1.txt", "example2.txt", "example3.txt"};
    int i;

    for (i = 0; i < sizeof(filenames) / sizeof(char *); i++) {
        read_file(filenames[i]);
        write_file(filenames[i]);
    }

    return 0;
}