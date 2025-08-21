//Falcon-180B DATASET v1.0 Category: Error handling ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_ERRORS 10

typedef struct {
    char *filename;
    int line_number;
    char *message;
} Error;

int num_errors = 0;
Error errors[MAX_NUM_ERRORS];

void add_error(const char *filename, int line_number, const char *message) {
    if (num_errors >= MAX_NUM_ERRORS) {
        fprintf(stderr, "Too many errors, stopping\n");
        exit(1);
    }

    errors[num_errors].filename = strdup(filename);
    errors[num_errors].line_number = line_number;
    errors[num_errors].message = strdup(message);

    num_errors++;
}

void print_errors() {
    if (num_errors == 0) {
        printf("No errors found\n");
        return;
    }

    printf("Found %d errors:\n", num_errors);
    for (int i = 0; i < num_errors; i++) {
        printf("%s:%d: %s\n", errors[i].filename, errors[i].line_number, errors[i].message);
    }
}

int main() {
    FILE *file = fopen("example.c", "r");
    if (file == NULL) {
        perror("fopen");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    int line_number = 1;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *error_message = NULL;
        if (strstr(line, "ERROR")) {
            error_message = "Found an error in the code";
        } else if (strstr(line, "WARNING")) {
            error_message = "Found a warning in the code";
        }

        if (error_message!= NULL) {
            add_error("example.c", line_number, error_message);
        }

        line_number++;
    }

    fclose(file);

    print_errors();

    return 0;
}