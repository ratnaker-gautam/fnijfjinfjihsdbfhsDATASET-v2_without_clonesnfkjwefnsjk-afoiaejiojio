//MISTRAL-7B DATASET v1.0 Category: Educational ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

// Function to print a cheerful message
void print_cheerful_message(void) {
    printf("\n");
    printf("*********************************\n");
    printf("*           Hello, Friend!        *\n");
    printf("*             Welcome!            *\n");
    printf("*   I'm glad you're here to code!   *\n");
    printf("* Let's create something great!   *\n");
    printf("*********************************\n");
}

// Function to read a file and print its contents
void read_file_and_print(char *filename) {
    int file_fd;
    char *buffer;
    size_t buffer_size;
    ssize_t bytes_read;

    // Open the file with read permissions
    file_fd = open(filename, O_RDONLY);
    if (file_fd == -1) {
        perror("Error opening file");
        return;
    }

    // Determine the size of the file
    struct stat file_stat;
    if (fstat(file_fd, &file_stat) == -1) {
        perror("Error getting file size");
        close(file_fd);
        return;
    }

    // Allocate a buffer to hold the contents of the file
    buffer = (char *) malloc(file_stat.st_size);
    if (buffer == NULL) {
        perror("Error allocating memory");
        close(file_fd);
        return;
    }

    // Read the contents of the file into the buffer
    bytes_read = read(file_fd, buffer, file_stat.st_size);
    if (bytes_read == -1) {
        perror("Error reading file");
        free(buffer);
        close(file_fd);
        return;
    }

    // Print the contents of the file
    printf("\nFile Contents:\n");
    fwrite(buffer, 1, bytes_read, stdout);

    // Free the memory and close the file
    free(buffer);
    close(file_fd);
}

// Function to main
int main(int argc, char *argv[]) {
    int i;

    // Print a cheerful message
    print_cheerful_message();

    // Check if the correct number of arguments were provided
    if (argc != 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    // Read and print the contents of the file
    read_file_and_print(argv[1]);

    // Print a cheerful message before exiting
    printf("\nThat's it for now, dear friend!\n");
    printf("Keep coding and having fun!\n");

    return 0;
}