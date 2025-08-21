//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
    SUCCESS,
    INVALID_ARGUMENT,
    OUT_OF_MEMORY,
    FILE_NOT_FOUND,
    FILE_OPEN_ERROR,
    FILE_WRITE_ERROR,
    FILE_READ_ERROR,
    FILE_CLOSE_ERROR
} error_code;

const char *error_messages[] = {
    "Success",
    "Invalid argument",
    "Out of memory",
    "File not found",
    "File open error",
    "File write error",
    "File read error",
    "File close error"
};

error_code open_file(const char *filename, FILE **fp) {
    if (filename == NULL || fp == NULL) {
        return INVALID_ARGUMENT;
    }

    *fp = fopen(filename, "r");
    if (*fp == NULL) {
        return FILE_OPEN_ERROR;
    }

    return SUCCESS;
}

error_code close_file(FILE *fp) {
    if (fp == NULL) {
        return INVALID_ARGUMENT;
    }

    if (fclose(fp) == EOF) {
        return FILE_CLOSE_ERROR;
    }

    return SUCCESS;
}

error_code read_file(FILE *fp, char *buffer, size_t size) {
    if (fp == NULL || buffer == NULL || size == 0) {
        return INVALID_ARGUMENT;
    }

    size_t bytes_read = fread(buffer, 1, size, fp);
    if (bytes_read != size) {
        return FILE_READ_ERROR;
    }

    return SUCCESS;
}

error_code write_file(FILE *fp, const char *buffer, size_t size) {
    if (fp == NULL || buffer == NULL || size == 0) {
        return INVALID_ARGUMENT;
    }

    size_t bytes_written = fwrite(buffer, 1, size, fp);
    if (bytes_written != size) {
        return FILE_WRITE_ERROR;
    }

    return SUCCESS;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *fp;
    error_code error = open_file(argv[1], &fp);
    if (error != SUCCESS) {
        fprintf(stderr, "Error opening file: %s\n", error_messages[error]);
        return EXIT_FAILURE;
    }

    char buffer[1024];
    error = read_file(fp, buffer, sizeof(buffer));
    if (error != SUCCESS) {
        fprintf(stderr, "Error reading file: %s\n", error_messages[error]);
        close_file(fp);
        return EXIT_FAILURE;
    }

    close_file(fp);

    return EXIT_SUCCESS;
}