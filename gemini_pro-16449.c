//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

enum error_code {
    SUCCESS = 0,
    INVALID_ARGUMENT,
    OUT_OF_MEMORY,
    FILE_NOT_FOUND,
    IO_ERROR,
    UNKNOWN_ERROR
};

const char *error_messages[] = {
    [SUCCESS] = "Success",
    [INVALID_ARGUMENT] = "Invalid argument",
    [OUT_OF_MEMORY] = "Out of memory",
    [FILE_NOT_FOUND] = "File not found",
    [IO_ERROR] = "IO error",
    [UNKNOWN_ERROR] = "Unknown error"
};

#define CHECK_ERROR(code) do { \
    if ((code) != SUCCESS) { \
        fprintf(stderr, "Error: %s\n", error_messages[(code)]); \
        exit(EXIT_FAILURE); \
    } \
} while (0)

int main(int argc, char **argv) {
    // Parse arguments
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Open file
    FILE *fp = fopen(argv[1], "r");
    CHECK_ERROR(fp != NULL ? SUCCESS : FILE_NOT_FOUND);

    // Read file
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        // Process buffer
        printf("%s", buffer);
    }
    CHECK_ERROR(ferror(fp) ? IO_ERROR : SUCCESS);

    // Close file
    fclose(fp);

    return EXIT_SUCCESS;
}