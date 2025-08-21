//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_BUFFER 256

enum ErrorType {
    SUCCESS = 0,
    FILE_OPEN_ERROR,
    FILE_READ_ERROR,
    MEMORY_ALLOCATION_ERROR,
    FILE_WRITE_ERROR,
    UNEXPECTED_ERROR
};

const char* error_messages[] = {
    "Success",
    "Error: Failed to open the file.",
    "Error: Failed to read from the file.",
    "Error: Memory allocation failed.",
    "Error: Failed to write to the file.",
    "Error: An unexpected error occurred."
};

void log_error(enum ErrorType err) {
    fprintf(stderr, "%s\n", error_messages[err]);
}

char* read_file_contents(const char* filename, enum ErrorType* err_code) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        *err_code = FILE_OPEN_ERROR;
        return NULL; 
    }

    char* buffer = (char*)malloc(MAX_BUFFER);
    if (!buffer) {
        fclose(file);
        *err_code = MEMORY_ALLOCATION_ERROR;
        return NULL;
    }

    if (fgets(buffer, MAX_BUFFER, file) == NULL) {
        free(buffer);
        fclose(file);
        *err_code = FILE_READ_ERROR;
        return NULL;
    }

    fclose(file);
    *err_code = SUCCESS;
    return buffer;
}

enum ErrorType write_output(const char* filename, const char* data) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        return FILE_WRITE_ERROR; 
    }

    if (fprintf(file, "%s", data) < 0) {
        fclose(file);
        return FILE_WRITE_ERROR;
    }

    fclose(file);
    return SUCCESS;
}

void cleanup(char* buffer) {
    if (buffer) {
        free(buffer);
        buffer = NULL;
    }
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    enum ErrorType err;

    char* content = read_file_contents(argv[1], &err);
    if (err != SUCCESS) {
        log_error(err);
        return err;
    }

    if (strlen(content) == 0) {
        fprintf(stderr, "Warning: File is empty.\n");
    }

    err = write_output(argv[2], content);
    if (err != SUCCESS) {
        log_error(err);
        cleanup(content);
        return err;
    }

    printf("Content successfully written to %s\n", argv[2]);
    cleanup(content);
    return SUCCESS;
}