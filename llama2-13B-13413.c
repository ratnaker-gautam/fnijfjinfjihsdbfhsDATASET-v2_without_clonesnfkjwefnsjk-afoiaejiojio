//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

// Function to read a file and print its contents
void readFile(const char *filename) {
    int fd = open(filename, O_RDONLY);
    if (fd == -1) {
        perror("Error opening file");
        return;
    }

    char buffer[BUFFER_SIZE];
    size_t bytes_read = read(fd, buffer, BUFFER_SIZE);
    if (bytes_read == -1) {
        perror("Error reading file");
        close(fd);
        return;
    }

    printf("%s\n", buffer);

    // Handle the case where the file is too large to fit in memory
    if (bytes_read < BUFFER_SIZE) {
        // Read the remaining bytes in chunks
        do {
            bytes_read = read(fd, buffer, BUFFER_SIZE);
            printf("%s\n", buffer);
        } while (bytes_read > 0);
    }

    close(fd);
}

// Function to write a file and append its contents
void writeFile(const char *filename) {
    int fd = open(filename, O_RDWR | O_APPEND);
    if (fd == -1) {
        perror("Error opening file");
        return;
    }

    char buffer[BUFFER_SIZE];
    size_t bytes_written = 0;

    // Read input from the user
    printf("Enter text to append to file: ");
    fgets(buffer, BUFFER_SIZE, stdin);

    // Write the input to the file
    bytes_written = write(fd, buffer, strlen(buffer));
    if (bytes_written == -1) {
        perror("Error writing to file");
        close(fd);
        return;
    }

    // Check if the file is too large to fit in memory
    if (bytes_written + bytes_written > BUFFER_SIZE) {
        // Write the remaining bytes in chunks
        do {
            bytes_written = write(fd, buffer, BUFFER_SIZE);
            if (bytes_written > 0) {
                printf("%s\n", buffer);
            }
        } while (bytes_written > 0);
    }

    close(fd);
}

int main() {
    const char *filename = "example.txt";

    // Create the file if it doesn't exist
    if (access(filename, F_OK) == -1) {
        int fd = open(filename, O_RDWR | O_CREAT, 0644);
        if (fd == -1) {
            perror("Error creating file");
            return 1;
        }
        close(fd);
    }

    // Read the file and print its contents
    readFile(filename);

    // Append some text to the file
    writeFile(filename);

    return 0;
}