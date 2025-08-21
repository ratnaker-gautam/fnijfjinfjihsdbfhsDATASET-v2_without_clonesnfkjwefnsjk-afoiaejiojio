//GEMINI-pro DATASET v1.0 Category: File handling ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to create a new file
FILE *create_file(char *filename) {
    FILE *fp;
    fp = fopen(filename, "w");
    if (fp == NULL) {
        perror("Error creating file");
        return NULL;
    }
    return fp;
}

// Function to write data to a file
int write_to_file(FILE *fp, char *data) {
    int bytes_written;
    bytes_written = fwrite(data, strlen(data), 1, fp);
    if (bytes_written != strlen(data)) {
        perror("Error writing to file");
        return -1;
    }
    return bytes_written;
}

// Function to read data from a file
int read_from_file(FILE *fp, char *buffer, int size) {
    int bytes_read;
    bytes_read = fread(buffer, 1, size, fp);
    if (bytes_read < 0) {
        perror("Error reading from file");
        return -1;
    }
    return bytes_read;
}

// Function to close a file
int close_file(FILE *fp) {
    int status;
    status = fclose(fp);
    if (status != 0) {
        perror("Error closing file");
        return -1;
    }
    return 0;
}

// Main function
int main() {
    FILE *fp;
    char *filename = "test.txt";
    char *data = "Hello world!";
    char buffer[100];

    // Create a new file
    fp = create_file(filename);
    if (fp == NULL) {
        return -1;
    }

    // Write data to the file
    write_to_file(fp, data);

    // Read data from the file
    read_from_file(fp, buffer, 100);

    // Close the file
    close_file(fp);

    // Print the data read from the file
    printf("%s", buffer);

    return 0;
}