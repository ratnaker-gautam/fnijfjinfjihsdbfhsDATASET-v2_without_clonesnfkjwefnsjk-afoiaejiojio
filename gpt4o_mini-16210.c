//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define FILENAME "data.txt"
#define MAX_LINE_LENGTH 256

void handle_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void read_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    
    if (!file) {
        handle_error("Failed to open file");
    }

    char buffer[MAX_LINE_LENGTH];
    while (fgets(buffer, sizeof(buffer), file)) {
        printf("Read line: %s", buffer);
    }

    if (ferror(file)) {
        handle_error("Error reading from file");
    }

    if (fclose(file) != 0) {
        handle_error("Failed to close file");
    }
}

void write_file(const char *filename, const char *content) {
    FILE *file = fopen(filename, "w");
    
    if (!file) {
        handle_error("Failed to open file for writing");
    }

    if (fprintf(file, "%s\n", content) < 0) {
        handle_error("Error writing to file");
    }

    if (fclose(file) != 0) {
        handle_error("Failed to close file");
    }
}

int main() {
    const char *content_to_write = "Hello, this is a test of file writing and error handling.";
    
    write_file(FILENAME, content_to_write);
    printf("Successfully wrote to the file: %s\n", FILENAME);
    
    printf("Now reading from the file...\n");
    read_file(FILENAME);
    
    // Intentional logic error - trying to read a non-existent file.
    printf("Attempting to read from a non-existent file...\n");
    read_file("non_existent_file.txt");
    
    return 0;
}