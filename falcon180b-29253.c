//Falcon-180B DATASET v1.0 Category: Error handling ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ERRORS 10
#define ERROR_MESSAGE_SIZE 100

typedef struct {
    char message[ERROR_MESSAGE_SIZE];
    int line_number;
    int column_number;
} Error;

int error_count = 0;
Error errors[MAX_ERRORS];

void add_error(int line_number, int column_number, char *message) {
    if (error_count >= MAX_ERRORS) {
        fprintf(stderr, "Error: Too many errors, stopping.\n");
        exit(1);
    }

    strncpy(errors[error_count].message, message, ERROR_MESSAGE_SIZE - 1);
    errors[error_count].line_number = line_number;
    errors[error_count].column_number = column_number;

    error_count++;
}

void print_errors() {
    if (error_count == 0) {
        printf("No errors found.\n");
        return;
    }

    printf("Found %d errors:\n", error_count);
    for (int i = 0; i < error_count; i++) {
        printf("%d:%d: %s\n", errors[i].line_number, errors[i].column_number, errors[i].message);
    }
}

int main() {
    char input[10000];
    FILE *file = fopen("example.c", "r");

    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file.\n");
        return 1;
    }

    int line_number = 1;
    int column_number = 1;

    while (fgets(input, sizeof(input), file)!= NULL) {
        char *token = strtok(input, " \t\n\r");

        while (token!= NULL) {
            if (strcmp(token, "error") == 0) {
                add_error(line_number, column_number, "Found an error");
            } else if (strcmp(token, "warning") == 0) {
                add_error(line_number, column_number, "Found a warning");
            }

            token = strtok(NULL, " \t\n\r");
            column_number += strlen(token) + 1;
        }

        line_number++;
        column_number = 1;
    }

    fclose(file);
    print_errors();

    return 0;
}