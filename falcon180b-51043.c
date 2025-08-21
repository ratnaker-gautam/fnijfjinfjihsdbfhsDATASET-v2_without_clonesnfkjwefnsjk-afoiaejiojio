//Falcon-180B DATASET v1.0 Category: Error handling ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_ERRORS 10

typedef struct {
    int line_number;
    char *message;
} Error;

int num_errors = 0;
Error errors[MAX_NUM_ERRORS];

void add_error(int line_number, char *message) {
    if (num_errors >= MAX_NUM_ERRORS) {
        fprintf(stderr, "Error: Maximum number of errors reached.\n");
        exit(1);
    }
    errors[num_errors].line_number = line_number;
    errors[num_errors].message = strdup(message);
    num_errors++;
}

void print_errors() {
    printf("Errors:\n");
    for (int i = 0; i < num_errors; i++) {
        printf("Line %d: %s\n", errors[i].line_number, errors[i].message);
    }
}

void free_errors() {
    for (int i = 0; i < num_errors; i++) {
        free(errors[i].message);
    }
    num_errors = 0;
}

int main() {
    char line[MAX_LINE_LENGTH];
    int line_number = 1;
    FILE *file = fopen("example.c", "r");
    if (file == NULL) {
        add_error(0, "Unable to open file");
        return 1;
    }
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        int len = strlen(line);
        if (len > 0 && line[len - 1]!= '\n') {
            add_error(line_number, "Line too long");
        }
        line_number++;
    }
    fclose(file);
    if (num_errors > 0) {
        print_errors();
        return 1;
    }
    return 0;
}