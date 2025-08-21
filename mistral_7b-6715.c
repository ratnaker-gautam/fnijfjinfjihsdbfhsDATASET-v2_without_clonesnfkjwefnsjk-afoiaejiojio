//MISTRAL-7B DATASET v1.0 Category: File handling ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

// Custom error handling function
void my_error(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[]) {
    int fd, bytes_read;
    char buffer[256];
    char *filename;
    struct stat file_stat;

    // Check command line arguments
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    // Set filename variable
    filename = argv[1];

    // Open file with given filename
    fd = open(filename, O_RDONLY);
    if (fd == -1) {
        my_error("Error opening file");
    }

    // Get file size using stat function
    if (fstat(fd, &file_stat) == -1) {
        my_error("Error getting file size");
    }

    // Allocate memory for the entire file content
    char *file_content = (char *) malloc(file_stat.st_size);
    if (file_content == NULL) {
        my_error("Error allocating memory for file content");
    }

    // Read the entire file into memory
    bytes_read = read(fd, file_content, file_stat.st_size);
    if (bytes_read == -1) {
        my_error("Error reading file");
    }

    // Close file descriptor
    close(fd);

    // Print file content to the console
    printf("File content:\n%s\n", file_content);

    // Free memory allocated for file content
    free(file_content);

    return 0;
}