//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER 256
#define FILE_PATH "testfile.txt"

// Function to handle file operations securely
FILE *secure_open_file(const char *filename, const char *mode) {
    FILE *file = fopen(filename, mode);
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file %s. Check if the file exists and permissions are correct.\n", filename);
        exit(EXIT_FAILURE);
    }
    return file;
}

// Function to read from a file safely
void secure_read_file(FILE *file) {
    char buffer[MAX_BUFFER];
    while (fgets(buffer, MAX_BUFFER, file) != NULL) {
        // Process the buffer safely
        // Here we just print it
        printf("%s", buffer);
    }
    if (ferror(file)) {
        fprintf(stderr, "Error: Problem reading from file.\n");
        exit(EXIT_FAILURE);
    }
}

// Function to write data to a file securely
void secure_write_file(FILE *file, const char *data) {
    if (fputs(data, file) == EOF) {
        fprintf(stderr, "Error: Problem writing to file.\n");
        exit(EXIT_FAILURE);
    }
}

// Function to ensure memory allocation succeeds
void *secure_malloc(size_t size) {
    void *ptr = malloc(size);
    if (!ptr) {
        fprintf(stderr, "Error: Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }
    return ptr;
}

// Function to free allocated memory safely
void secure_free(void *ptr) {
    if (ptr != NULL) {
        free(ptr);
        ptr = NULL; // Avoid dangling pointers
    }
}

// Main function demonstrating error handling
int main() {
    // Allocate buffer for writing
    char *data_buffer = (char *)secure_malloc(MAX_BUFFER * sizeof(char));
    strncpy(data_buffer, "This is a test string to be written to the file.\n", MAX_BUFFER);

    // Open a file for writing
    FILE *write_file = secure_open_file(FILE_PATH, "w");
    secure_write_file(write_file, data_buffer);
    fclose(write_file);

    // Clear memory before reading
    secure_free(data_buffer);

    // Now open the same file for reading
    FILE *read_file = secure_open_file(FILE_PATH, "r");
    secure_read_file(read_file);
    fclose(read_file);

    // Cleanup and exit
    printf("File operations completed successfully.\n");
    return EXIT_SUCCESS;
}