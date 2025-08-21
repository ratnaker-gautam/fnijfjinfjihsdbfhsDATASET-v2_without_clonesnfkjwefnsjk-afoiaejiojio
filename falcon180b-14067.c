//Falcon-180B DATASET v1.0 Category: Error handling ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

typedef struct {
    char *message;
    int code;
} Error;

void error_set(Error *error, int code, const char *message) {
    error->message = strdup(message);
    error->code = code;
}

void error_print(const Error *error) {
    fprintf(stderr, "Error: %s (%d)\n", error->message, error->code);
}

void error_free(Error *error) {
    free(error->message);
    memset(error, 0, sizeof(Error));
}

int main() {
    FILE *file;
    char *filename = "nonexistent_file.txt";
    char buffer[1024];
    size_t bytes_read;

    file = fopen(filename, "r");
    if (file == NULL) {
        Error error;
        error_set(&error, EACCES, "Failed to open file");
        error_print(&error);
        error_free(&error);
        return 1;
    }

    bytes_read = fread(buffer, sizeof(char), sizeof(buffer), file);
    if (bytes_read <= 0) {
        Error error;
        error_set(&error, EIO, "Failed to read from file");
        error_print(&error);
        error_free(&error);
        fclose(file);
        return 1;
    }

    fclose(file);

    printf("Read %zu bytes from file:\n%s\n", bytes_read, buffer);

    return 0;
}