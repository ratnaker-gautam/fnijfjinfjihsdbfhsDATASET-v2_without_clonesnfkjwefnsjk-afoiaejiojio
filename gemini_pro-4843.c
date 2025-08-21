//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int code;
    const char *message;
} Error;

#define ERROR(code, message) ((Error){code, message})
#define ERR_OK ERROR(0, "No error")
#define ERR_IO ERROR(1, "Input/output error")
#define ERR_MEM ERROR(2, "Memory allocation error")

const Error *handle_error(const Error *error) {
    if (error == NULL) {
        return &ERR_OK;
    }
    printf("Error: %s (code %d)\n", error->message, error->code);
    return error;
}

const Error *read_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return &ERR_IO;
    }
    fclose(file);
    return &ERR_OK;
}

const Error *process_data(const char *data) {
    int *array = malloc(sizeof(int) * 100);
    if (array == NULL) {
        return &ERR_MEM;
    }
    free(array);
    return &ERR_OK;
}

int main() {
    const Error *error = &ERR_OK;
    error = handle_error(error);
    if (error != &ERR_OK) {
        return error->code;
    }
    error = handle_error(read_file("data.txt"));
    if (error != &ERR_OK) {
        return error->code;
    }
    error = handle_error(process_data("data"));
    if (error != &ERR_OK) {
        return error->code;
    }
    return 0;
}