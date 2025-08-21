//Falcon-180B DATASET v1.0 Category: Error handling ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_ERRORS 100

typedef struct {
    char *filename;
    int linenumber;
    char *message;
} Error;

void report_error(char *filename, int linenumber, char *message) {
    fprintf(stderr, "%s:%d: %s\n", filename, linenumber, message);
}

void push_error(Error *errors, int *num_errors, char *filename, int linenumber, char *message) {
    if (*num_errors >= MAX_NUM_ERRORS) {
        fprintf(stderr, "Error: Too many errors, aborting.\n");
        exit(1);
    }
    errors[*num_errors].filename = filename;
    errors[*num_errors].linenumber = linenumber;
    errors[*num_errors].message = message;
    (*num_errors)++;
}

int main() {
    FILE *input_file;
    char line[MAX_LINE_LENGTH];
    char *filename = "input.txt";
    int linenumber = 1;
    int num_errors = 0;
    Error errors[MAX_NUM_ERRORS];

    input_file = fopen(filename, "r");
    if (input_file == NULL) {
        fprintf(stderr, "Error: Could not open input file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        linenumber++;
        char *token = strtok(line, " ");
        while (token!= NULL) {
            if (isdigit(token[0])) {
                int num = atoi(token);
                if (num < 0) {
                    push_error(errors, &num_errors, filename, linenumber, "Negative number found");
                }
            } else if (isalpha(token[0])) {
                if (strlen(token) > 20) {
                    push_error(errors, &num_errors, filename, linenumber, "String too long");
                }
            }
            token = strtok(NULL, " ");
        }
    }

    fclose(input_file);

    if (num_errors == 0) {
        fprintf(stdout, "No errors found.\n");
    } else {
        fprintf(stdout, "%d errors found:\n", num_errors);
        for (int i = 0; i < num_errors; i++) {
            report_error(errors[i].filename, errors[i].linenumber, errors[i].message);
        }
    }

    return 0;
}