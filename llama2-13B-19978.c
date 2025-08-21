//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_NAME_LENGTH 256
#define MAX_BUFFER_SIZE 1024

// Structure to store file information
typedef struct {
    char name[MAX_NAME_LENGTH];
    size_t size;
    mode_t mode;
} file_info_t;

// Function to read a file and print its contents
void print_file_contents(const char *filename) {
    file_info_t file_info;
    int fd;
    char buffer[MAX_BUFFER_SIZE];

    // Open the file in read mode
    fd = open(filename, O_RDONLY, 0644);
    if (fd == -1) {
        perror("Error opening file");
        return;
    }

    // Read the file contents
    read(fd, buffer, MAX_BUFFER_SIZE);

    // Print the file contents
    printf("File contents: %s\n", buffer);

    // Close the file
    close(fd);
}

// Function to write a file and print its contents
void write_file_contents(const char *filename, const char *contents) {
    file_info_t file_info;
    int fd;

    // Open the file in write mode
    fd = open(filename, O_WRONLY | O_CREAT, 0644);
    if (fd == -1) {
        perror("Error opening file");
        return;
    }

    // Write the file contents
    write(fd, contents, strlen(contents));

    // Print the file contents
    printf("Wrote file contents: %s\n", contents);

    // Close the file
    close(fd);
}

int main() {
    // Example usage of file handling functions
    char filename[] = "example.txt";
    char contents[] = "This is a sample file contents";

    // Print the file contents
    print_file_contents(filename);

    // Write new contents to the file
    write_file_contents(filename, contents);

    return 0;
}