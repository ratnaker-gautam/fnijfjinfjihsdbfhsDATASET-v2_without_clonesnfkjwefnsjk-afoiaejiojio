//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_FILE_SIZE 1024 * 1024 * 10

// Function to read a file line by line and print it to the console
void read_file(const char *filename) {
    int fd = open(filename, O_RDONLY);
    if (fd == -1) {
        perror("Error opening file");
        return;
    }

    char buffer[4096];
    size_t read_size;

    while ((read_size = read(fd, buffer, sizeof(buffer))) > 0) {
        printf("%s", buffer);
    }

    close(fd);
}

// Function to write a file line by line and append to the end of the file
void write_file(const char *filename) {
    int fd = open(filename, O_RDWR | O_APPEND);
    if (fd == -1) {
        perror("Error opening file");
        return;
    }

    char buffer[4096];
    size_t write_size;

    while (1) {
        printf("Enter a line: ");
        fgets(buffer, sizeof(buffer), stdin);
        write_size = write(fd, buffer, strlen(buffer));
        if (write_size < 0) {
            perror("Error writing to file");
            break;
        }
    }

    close(fd);
}

int main() {
    // Example 1: Reading a file line by line and printing it to the console
    const char *filename = "example1.txt";
    read_file(filename);

    // Example 2: Writing a file line by line and appending to the end of the file
    filename = "example2.txt";
    write_file(filename);

    return 0;
}