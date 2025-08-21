//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_FILE_NAME_LEN 256
#define MAX_LINE_LEN 1024

// Function to create a new file
void create_file(const char *filename) {
    int fd;
    char buffer[1024];

    // Create the file
    if ((fd = open(filename, O_RDWR | O_CREAT, 0644)) == -1) {
        perror("Error creating file");
        return;
    }

    // Write some data to the file
    strcpy(buffer, "Hello, world!");
    write(fd, buffer, strlen(buffer));

    // Close the file
    close(fd);
}

// Function to read from a file
void read_file(const char *filename) {
    int fd;
    char buffer[1024];

    // Open the file
    if ((fd = open(filename, O_RDONLY, 0)) == -1) {
        perror("Error opening file");
        return;
    }

    // Read from the file
    read(fd, buffer, 1024);

    // Print the contents of the file
    printf("%s", buffer);

    // Close the file
    close(fd);
}

// Function to append to a file
void append_file(const char *filename) {
    int fd;
    char buffer[1024];

    // Open the file in append mode
    if ((fd = open(filename, O_RDWR | O_APPEND, 0644)) == -1) {
        perror("Error opening file");
        return;
    }

    // Write some data to the file
    strcpy(buffer, "Hello, world!");
    write(fd, buffer, strlen(buffer));

    // Close the file
    close(fd);
}

// Function to delete a file
void delete_file(const char *filename) {
    if (remove(filename) == -1) {
        perror("Error deleting file");
    }
}

int main() {
    // Create a new file
    create_file("myfile.txt");

    // Read from the file
    read_file("myfile.txt");

    // Append to the file
    append_file("myfile.txt");

    // Delete the file
    delete_file("myfile.txt");

    return 0;
}