//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a custom error type
typedef enum {
    FILE_OPEN_ERROR,
    FILE_READ_ERROR,
    FILE_WRITE_ERROR,
    MEMORY_ALLOCATION_ERROR,
    INVALID_ARGUMENT_ERROR,
    NO_ERROR
} ErrorCode;

// Function to convert ErrorCode to a string
const char* error_to_string(ErrorCode err) {
    switch (err) {
        case FILE_OPEN_ERROR: return "Error opening file";
        case FILE_READ_ERROR: return "Error reading file";
        case FILE_WRITE_ERROR: return "Error writing file";
        case MEMORY_ALLOCATION_ERROR: return "Memory allocation error";
        case INVALID_ARGUMENT_ERROR: return "Invalid argument provided";
        case NO_ERROR: return "No error";
        default: return "Unknown error";
    }
}

// Function to safely read a file and handle errors
ErrorCode safe_read_file(const char* filename, char** buffer, size_t* size) {
    if (!filename || !buffer || !size) {
        return INVALID_ARGUMENT_ERROR;
    }

    FILE* file = fopen(filename, "rb");
    if (!file) {
        return FILE_OPEN_ERROR;
    }

    fseek(file, 0, SEEK_END);
    *size = ftell(file);
    fseek(file, 0, SEEK_SET);

    *buffer = (char*)malloc(*size);
    if (!*buffer) {
        fclose(file);
        return MEMORY_ALLOCATION_ERROR;
    }

    size_t bytes_read = fread(*buffer, 1, *size, file);
    if (bytes_read != *size) {
        free(*buffer);
        fclose(file);
        return FILE_READ_ERROR;
    }

    fclose(file);
    return NO_ERROR;
}

// Function to safely write to a file and handle errors
ErrorCode safe_write_file(const char* filename, const char* buffer, size_t size) {
    if (!filename || !buffer || size == 0) {
        return INVALID_ARGUMENT_ERROR;
    }

    FILE* file = fopen(filename, "wb");
    if (!file) {
        return FILE_OPEN_ERROR;
    }

    size_t bytes_written = fwrite(buffer, 1, size, file);
    if (bytes_written != size) {
        fclose(file);
        return FILE_WRITE_ERROR;
    }

    fclose(file);
    return NO_ERROR;
}

// Main function demonstrating error handling
int main(int argc, char* argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char* input_file = argv[1];
    const char* output_file = argv[2];
    char* buffer = NULL;
    size_t size = 0;

    // Attempt to read from the input file
    ErrorCode read_result = safe_read_file(input_file, &buffer, &size);
    if (read_result != NO_ERROR) {
        fprintf(stderr, "Error: %s\n", error_to_string(read_result));
        return EXIT_FAILURE;
    }

    // Print the contents read (for demonstration)
    printf("Read %zu bytes from %s\n", size, input_file);
    printf("Contents: %.*s\n", (int)size, buffer);

    // Attempt to write to the output file
    ErrorCode write_result = safe_write_file(output_file, buffer, size);
    if (write_result != NO_ERROR) {
        fprintf(stderr, "Error: %s\n", error_to_string(write_result));
        free(buffer);
        return EXIT_FAILURE;
    }

    printf("Successfully wrote %zu bytes to %s\n", size, output_file);

    // Clean up
    free(buffer);
    return EXIT_SUCCESS;
}