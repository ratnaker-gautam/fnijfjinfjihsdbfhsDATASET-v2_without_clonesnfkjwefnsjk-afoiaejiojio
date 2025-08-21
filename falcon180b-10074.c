//Falcon-180B DATASET v1.0 Category: Error handling ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ERRORS 10
#define ERROR_BUF_SIZE 1024

typedef struct {
    char *file;
    int line;
    char *message;
} Error;

static int error_count = 0;
static Error errors[MAX_ERRORS];

void add_error(const char *file, int line, const char *message) {
    if (error_count >= MAX_ERRORS) {
        fprintf(stderr, "Error: Too many errors, cannot add more\n");
        return;
    }

    Error *error = &errors[error_count++];
    error->file = strdup(file);
    error->line = line;
    error->message = strdup(message);
}

void print_errors() {
    if (error_count == 0) {
        printf("No errors found\n");
        return;
    }

    printf("Found %d errors:\n", error_count);
    for (int i = 0; i < error_count; i++) {
        printf("File: %s, Line: %d, Message: %s\n", errors[i].file, errors[i].line, errors[i].message);
    }
}

void clear_errors() {
    for (int i = 0; i < error_count; i++) {
        free(errors[i].file);
        free(errors[i].message);
    }
    error_count = 0;
}

void my_assert(int condition, const char *file, int line, const char *message) {
    if (!condition) {
        add_error(file, line, message);
    }
}

int main() {
    int x = 0;
    my_assert(x == 1, "test.c", __LINE__, "x should be 1");
    my_assert(x == 0, "test.c", __LINE__, "x should be 0");
    my_assert(x == 1, "test.c", __LINE__, "x should be 1");

    print_errors();
    clear_errors();

    return 0;
}