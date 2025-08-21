//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER 256
#define FILE_PATH "data.txt"

// Function to read input from the user
int read_input(char *buffer, size_t buffer_size) {
    printf("Enter some text (max %zu characters): ", buffer_size - 1);
    if (fgets(buffer, buffer_size, stdin) == NULL) {
        fprintf(stderr, "Error reading input\n");
        return -1; // Error occurred
    }
    size_t length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0'; // Remove newline character
    }
    return 0; // Success
}

// Function to write data to a file
int write_to_file(const char *filename, const char *data) {
    FILE *file = fopen(filename, "a"); // Open file in append mode
    if (file == NULL) {
        fprintf(stderr, "Error opening file for writing: %s\n", filename);
        return -1; // Error occurred
    }
    if (fprintf(file, "%s\n", data) < 0) {
        fprintf(stderr, "Error writing to file: %s\n", filename);
        fclose(file);
        return -1; // Error occurred
    }
    if (fclose(file) != 0) {
        fprintf(stderr, "Error closing file: %s\n", filename);
        return -1; // Error occurred
    }
    return 0; // Success
}

// Function to read data from a file
int read_from_file(const char *filename) {
    FILE *file = fopen(filename, "r"); // Open file for reading
    if (file == NULL) {
        fprintf(stderr, "Error opening file for reading: %s\n", filename);
        return -1; // Error occurred
    }
    char buffer[MAX_BUFFER];
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        printf("%s", buffer); // Print each line
    }
    if (ferror(file)) {
        fprintf(stderr, "Error reading from file: %s\n", filename);
        fclose(file);
        return -1; // Error occurred
    }
    if (fclose(file) != 0) {
        fprintf(stderr, "Error closing file: %s\n", filename);
        return -1; // Error occurred
    }
    return 0; // Success
}

// Main function
int main() {
    char input[MAX_BUFFER];

    // Step 1: Read user input
    if (read_input(input, sizeof(input)) != 0) {
        return EXIT_FAILURE; // Exit on error
    }

    // Step 2: Write user input to a file
    if (write_to_file(FILE_PATH, input) != 0) {
        return EXIT_FAILURE; // Exit on error
    }

    // Step 3: Read data from the file and print it
    printf("Contents of the file (%s):\n", FILE_PATH);
    if (read_from_file(FILE_PATH) != 0) {
        return EXIT_FAILURE; // Exit on error
    }

    return EXIT_SUCCESS; // Program executed successfully
}