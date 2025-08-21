//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define BUF_SIZE 4096

// Structure to store file metadata
struct file_metadata {
    char name[256];
    int size;
    int offset;
};

// Function to read a file from the disk
int read_file(const char *filename, char **buffer) {
    int fd, bytes_read;

    // Open the file
    fd = open(filename, O_RDONLY);
    if (fd == -1) {
        perror("open");
        return -1;
    }

    // Allocate memory for the buffer
    *buffer = malloc(BUF_SIZE);
    if (*buffer == NULL) {
        perror("malloc");
        close(fd);
        return -1;
    }

    // Read the file into the buffer
    bytes_read = read(fd, *buffer, BUF_SIZE);
    if (bytes_read == -1) {
        perror("read");
        close(fd);
        free(*buffer);
        return -1;
    }

    // Close the file
    close(fd);

    return bytes_read;
}

// Function to write a file to the disk
int write_file(const char *filename, char *buffer, int size) {
    int fd, bytes_written;

    // Open the file
    fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        perror("open");
        return -1;
    }

    // Write the buffer to the file
    bytes_written = write(fd, buffer, size);
    if (bytes_written == -1) {
        perror("write");
        close(fd);
        return -1;
    }

    // Close the file
    close(fd);

    return bytes_written;
}

// Function to search for a file in a buffer
int search_file(char *buffer, int size, const char *filename) {
    int i;

    // Loop through the buffer
    for (i = 0; i < size; i++) {
        // Compare the filename with the filename in the buffer
        if (strncmp(buffer + i, filename, strlen(filename)) == 0) {
            return i;
        }
    }

    return -1;
}

// Function to recover a file from a buffer
int recover_file(char *buffer, int size, const char *filename, const char *output_filename) {
    int offset, bytes_written;

    // Search for the file in the buffer
    offset = search_file(buffer, size, filename);
    if (offset == -1) {
        fprintf(stderr, "File not found: %s\n", filename);
        return -1;
    }

    // Skip the filename
    offset += strlen(filename) + 1;

    // Read the file size
    size = *(int *)(buffer + offset);
    offset += sizeof(int);

    // Allocate memory for the file data
    char *file_data = malloc(size);
    if (file_data == NULL) {
        perror("malloc");
        return -1;
    }

    // Copy the file data from the buffer
    memcpy(file_data, buffer + offset, size);

    // Write the file to the disk
    bytes_written = write_file(output_filename, file_data, size);
    if (bytes_written == -1) {
        fprintf(stderr, "Error writing file: %s\n", output_filename);
        free(file_data);
        return -1;
    }

    // Free the memory allocated for the file data
    free(file_data);

    return bytes_written;
}

int main(int argc, char **argv) {
    char *buffer;
    int bytes_read;

    // Check the command line arguments
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return -1;
    }

    // Read the input file into a buffer
    bytes_read = read_file(argv[1], &buffer);
    if (bytes_read == -1) {
        return -1;
    }

    // Recover the file from the buffer
    recover_file(buffer, bytes_read, argv[2], argv[3]);

    // Free the memory allocated for the buffer
    free(buffer);

    return 0;
}