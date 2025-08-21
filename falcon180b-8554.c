//Falcon-180B DATASET v1.0 Category: Error handling ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_NUM_ERRORS 10

typedef struct {
    char *filename;
    int linenumber;
    char message[MAX_LINE_LENGTH];
} Error;

int num_errors = 0;
Error errors[MAX_NUM_ERRORS];

void add_error(char *filename, int linenumber, char *message) {
    if (num_errors >= MAX_NUM_ERRORS) {
        printf("Error: too many errors detected.\n");
        exit(1);
    }

    errors[num_errors].filename = filename;
    errors[num_errors].linenumber = linenumber;
    strncpy(errors[num_errors].message, message, MAX_LINE_LENGTH);
    num_errors++;
}

void print_errors() {
    if (num_errors == 0) {
        printf("No errors detected.\n");
        return;
    }

    printf("Errors detected:\n");
    for (int i = 0; i < num_errors; i++) {
        printf("%s:%d: %s\n", errors[i].filename, errors[i].linenumber, errors[i].message);
    }
}

int main() {
    // Example code that generates errors

    char *filename = "example.c";
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'.\n", filename);
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    int linenumber = 1;
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        linenumber++;

        // Example error: invalid syntax
        if (strstr(line, "invalid syntax")) {
            add_error(filename, linenumber, "Invalid syntax detected.");
        }

        // Example error: division by zero
        if (strstr(line, "division by zero")) {
            add_error(filename, linenumber, "Division by zero detected.");
        }
    }

    fclose(file);

    print_errors();

    return 0;
}