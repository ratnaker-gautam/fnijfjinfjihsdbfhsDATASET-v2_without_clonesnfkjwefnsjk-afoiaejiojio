//Falcon-180B DATASET v1.0 Category: Error handling ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

#define MAX_ERRORS 10
#define MAX_ERROR_MESSAGE_LENGTH 100

typedef struct {
    int error_code;
    char error_message[MAX_ERROR_MESSAGE_LENGTH];
} Error;

int error_count = 0;
Error errors[MAX_ERRORS];

void add_error(int error_code, const char* error_message) {
    if (error_count >= MAX_ERRORS) {
        printf("Error: Maximum number of errors reached. Aborting.\n");
        exit(1);
    }
    errors[error_count].error_code = error_code;
    strcpy(errors[error_count].error_message, error_message);
    error_count++;
}

void print_errors() {
    if (error_count == 0) {
        printf("No errors.\n");
    } else {
        printf("Errors:\n");
        for (int i = 0; i < error_count; i++) {
            printf("Code: %d, Message: %s\n", errors[i].error_code, errors[i].error_message);
        }
    }
}

int main() {
    FILE* file;
    char filename[100] = "example.txt";
    file = fopen(filename, "r");
    if (file == NULL) {
        add_error(1, "Failed to open file");
        return 1;
    }
    char buffer[100];
    if (fgets(buffer, sizeof(buffer), file) == NULL) {
        add_error(2, "Failed to read from file");
        return 1;
    }
    fclose(file);
    int number = atoi(buffer);
    if (number == 0) {
        add_error(3, "File contains no data");
        return 1;
    }
    return 0;
}