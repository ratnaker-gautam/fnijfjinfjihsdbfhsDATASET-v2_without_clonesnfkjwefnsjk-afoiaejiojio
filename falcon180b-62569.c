//Falcon-180B DATASET v1.0 Category: Error handling ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

#define MAX_LINE_LENGTH 1024
#define MAX_ERROR_MESSAGES 10

typedef struct {
    char *message;
    int line_number;
} ErrorMessage;

int num_errors = 0;
ErrorMessage errors[MAX_ERROR_MESSAGES];

void report_error(int line_number, const char *message) {
    if (num_errors >= MAX_ERROR_MESSAGES) {
        fprintf(stderr, "Too many errors, stopping.\n");
        exit(1);
    }

    errors[num_errors].line_number = line_number;
    errors[num_errors].message = strdup(message);
    num_errors++;
}

void print_errors() {
    for (int i = 0; i < num_errors; i++) {
        fprintf(stderr, "Error on line %d: %s\n", errors[i].line_number, errors[i].message);
    }
}

int main() {
    FILE *file = fopen("example.c", "r");
    if (file == NULL) {
        report_error(0, "Could not open file.");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        int line_number = 1;
        char *token = strtok(line, " \t\n\r");
        while (token!= NULL) {
            if (strcmp(token, "error") == 0) {
                report_error(line_number, "Found the word 'error' in the code.");
            }
            token = strtok(NULL, " \t\n\r");
            line_number++;
        }
    }

    fclose(file);

    if (num_errors > 0) {
        print_errors();
        return 1;
    } else {
        printf("No errors found.\n");
        return 0;
    }
}