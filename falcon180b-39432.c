//Falcon-180B DATASET v1.0 Category: Error handling ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_ERRORS 10

typedef struct {
    char *error_message;
    int line_number;
} Error;

int error_count = 0;
Error errors[MAX_ERRORS];

void add_error(char *message, int line_number) {
    if (error_count >= MAX_ERRORS) {
        printf("Error: Too many errors occurred.\n");
        exit(1);
    }
    errors[error_count].error_message = message;
    errors[error_count].line_number = line_number;
    error_count++;
}

int main() {
    FILE *file = fopen("example.c", "r");
    if (file == NULL) {
        add_error("Cannot open file.", 0);
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    int line_number = 1;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (strstr(line, "printf(")!= NULL) {
            char *error_message = "Invalid use of printf().";
            add_error(error_message, line_number);
        }
        line_number++;
    }

    fclose(file);

    if (error_count == 0) {
        printf("No errors found.\n");
    } else {
        printf("Found %d errors:\n", error_count);
        for (int i = 0; i < error_count; i++) {
            printf("Error %d: %s (line %d)\n", i + 1, errors[i].error_message, errors[i].line_number);
        }
    }

    return 0;
}