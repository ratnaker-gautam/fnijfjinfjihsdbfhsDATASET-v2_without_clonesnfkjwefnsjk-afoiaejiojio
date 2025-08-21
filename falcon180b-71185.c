//Falcon-180B DATASET v1.0 Category: Error handling ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

#define MAX_LINE_SIZE 1000
#define MAX_ERROR_MSG_SIZE 1000

typedef struct {
    int line_number;
    char *error_message;
} Error;

int main() {
    FILE *input_file;
    char input_line[MAX_LINE_SIZE];
    char *token;
    int line_number = 0;
    int num_errors = 0;
    Error errors[MAX_ERROR_MSG_SIZE];

    input_file = fopen("input_file.txt", "r");

    if (input_file == NULL) {
        perror("Error opening input file");
        exit(1);
    }

    while (fgets(input_line, MAX_LINE_SIZE, input_file)!= NULL) {
        line_number++;

        token = strtok(input_line, " ");
        while (token!= NULL) {
            if (strcmp(token, "error") == 0) {
                num_errors++;
            }

            token = strtok(NULL, " ");
        }
    }

    if (num_errors > 0) {
        fprintf(stderr, "Found %d errors in input file\n", num_errors);

        for (int i = 0; i < num_errors; i++) {
            fprintf(stderr, "Error %d: ", i+1);
            fgets(input_line, MAX_LINE_SIZE, input_file);
            strcpy(errors[i].error_message, input_line);
            errors[i].line_number = line_number;
            line_number++;
        }
    } else {
        fprintf(stdout, "No errors found in input file\n");
    }

    fclose(input_file);
    return 0;
}