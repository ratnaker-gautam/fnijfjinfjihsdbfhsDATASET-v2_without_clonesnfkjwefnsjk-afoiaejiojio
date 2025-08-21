//Falcon-180B DATASET v1.0 Category: Error handling ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ERRORS 10

typedef struct {
    char *message;
    int line;
    int column;
} Error;

int error_count = 0;
Error errors[MAX_ERRORS];

void add_error(const char *message, int line, int column) {
    if (error_count >= MAX_ERRORS) {
        fprintf(stderr, "Error: Too many errors.\n");
        exit(1);
    }

    errors[error_count].message = strdup(message);
    errors[error_count].line = line;
    errors[error_count].column = column;

    error_count++;
}

void print_errors() {
    for (int i = 0; i < error_count; i++) {
        printf("Error %d (line %d, column %d): %s\n", i + 1, errors[i].line, errors[i].column, errors[i].message);
    }
}

int main() {
    // Example code with errors
    char *input = "Hello, world!";
    int length = strlen(input);

    char *substring = malloc(length + 1);
    strcpy(substring, input);

    char *token = strtok(substring, " ");
    while (token!= NULL) {
        printf("Token: %s\n", token);
        token = strtok(NULL, " ");
    }

    free(substring);

    return 0;
}