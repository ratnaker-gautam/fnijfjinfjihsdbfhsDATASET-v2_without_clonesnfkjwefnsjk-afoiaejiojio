//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum {
    SUCCESS = 0,
    ERROR_INVALID_ARGUMENT = 1,
    ERROR_OUT_OF_MEMORY = 2,
    ERROR_FILE_NOT_FOUND = 3,
    ERROR_IO_ERROR = 4,
    ERROR_OTHER = 5
};

struct error_s {
    int code;
    const char *message;
};

static const struct error_s ERRORS[] = {
    {SUCCESS, "Success"},
    {ERROR_INVALID_ARGUMENT, "Invalid argument"},
    {ERROR_OUT_OF_MEMORY, "Out of memory"},
    {ERROR_FILE_NOT_FOUND, "File not found"},
    {ERROR_IO_ERROR, "IO error"},
    {ERROR_OTHER, "An error occurred"}
};

const char *get_error_message(int error_code) {
    for (size_t i = 0; i < sizeof(ERRORS) / sizeof(ERRORS[0]); ++i) {
        if (error_code == ERRORS[i].code) {
            return ERRORS[i].message;
        }
    }

    return "Unknown error";
}

int main() {
    FILE *file = fopen("file.txt", "r");

    if (file == NULL) {
        perror("File opening error");
        return ERROR_FILE_NOT_FOUND;
    }

    char *buffer = malloc(BUFSIZ);

    if (buffer == NULL) {
        perror("Memory allocation error");
        fclose(file);
        return ERROR_OUT_OF_MEMORY;
    }

    size_t bytes_read = fread(buffer, 1, BUFSIZ, file);

    if (bytes_read < 0) {
        perror("File reading error");
        free(buffer);
        fclose(file);
        return ERROR_IO_ERROR;
    }

    printf("Successfully read %zu bytes from file\n", bytes_read);

    free(buffer);
    fclose(file);
    return SUCCESS;
}