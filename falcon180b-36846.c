//Falcon-180B DATASET v1.0 Category: Error handling ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_LINE_LENGTH 1024

int main() {
    FILE *input_file = NULL;
    char input_line[MAX_LINE_LENGTH];
    char *line_pointer = NULL;
    size_t line_length = 0;
    int line_number = 0;
    int error_occurred = 0;

    input_file = fopen("input.txt", "r");

    if (input_file == NULL) {
        fprintf(stderr, "Error: Could not open input file.\n");
        error_occurred = 1;
        goto cleanup;
    }

    while (fgets(input_line, MAX_LINE_LENGTH, input_file)!= NULL) {
        line_pointer = input_line;
        line_length = strlen(input_line);

        if (line_length > 0 && input_line[line_length - 1] == '\n') {
            line_pointer[--line_length] = '\0';
        }

        if (line_length == 0) {
            continue;
        }

        if (line_number == 0) {
            fprintf(stdout, "Line %d: %s", line_number, line_pointer);
        } else {
            fprintf(stdout, " %s", line_pointer);
        }

        line_number++;
    }

    if (ferror(input_file)) {
        fprintf(stderr, "Error: Could not read input file.\n");
        error_occurred = 1;
        goto cleanup;
    }

    cleanup:
        if (input_file!= NULL) {
            fclose(input_file);
        }

        if (error_occurred) {
            return EXIT_FAILURE;
        } else {
            return EXIT_SUCCESS;
        }
}