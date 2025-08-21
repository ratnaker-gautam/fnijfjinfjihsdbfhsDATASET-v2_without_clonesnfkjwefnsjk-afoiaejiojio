//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 1024

int main(int argc, char** argv) {
    // Check if the user provided a filename
    if (argc < 2) {
        fprintf(stderr, "Error: No filename provided\n");
        return EXIT_FAILURE;
    }

    // Open the file
    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file '%s'\n", argv[1]);
        return EXIT_FAILURE;
    }

    // Read the file contents into a buffer
    char buffer[MAX_INPUT_SIZE];
    size_t bytes_read = fread(buffer, 1, MAX_INPUT_SIZE, file);
    if (bytes_read == 0) {
        fprintf(stderr, "Error: Could not read from file '%s'\n", argv[1]);
        fclose(file);
        return EXIT_FAILURE;
    }

    // Close the file
    fclose(file);

    // Check if the buffer contains any non-digit characters
    for (size_t i = 0; i < bytes_read; i++) {
        if (!isdigit(buffer[i])) {
            fprintf(stderr, "Error: Invalid input '%s'\n", buffer);
            return EXIT_FAILURE;
        }
    }

    // Convert the buffer to an integer
    int number = atoi(buffer);

    // Check if the number is valid
    if (number == 0) {
        fprintf(stderr, "Error: Invalid number '%s'\n", buffer);
        return EXIT_FAILURE;
    }

    // Print the number to the console
    printf("Number: %d\n", number);

    return EXIT_SUCCESS;
}