//Falcon-180B DATASET v1.0 Category: Error handling ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_ERRORS 10

// Struct for storing errors
typedef struct {
    char message[MAX_LINE_LENGTH];
    int line_number;
} Error;

int error_count = 0;
Error errors[MAX_ERRORS];

void add_error(const char* message, int line_number) {
    if (error_count >= MAX_ERRORS) {
        printf("Error: Too many errors.\n");
        exit(1);
    }
    strcpy(errors[error_count].message, message);
    errors[error_count].line_number = line_number;
    error_count++;
}

void print_errors() {
    if (error_count == 0) {
        printf("No errors found.\n");
        return;
    }
    printf("Errors:\n");
    for (int i = 0; i < error_count; i++) {
        printf("%d: %s\n", errors[i].line_number, errors[i].message);
    }
}

int main() {
    // Test code with errors
    char* code = "int main() {\n"
                   "    printf(\"Hello, world! \");\n"
                   "    return 0;\n"
                   "}\n";
    char* code_copy = strdup(code);
    char* line = strtok(code_copy, "\n");
    int line_number = 1;
    while (line!= NULL) {
        if (strstr(line, "printf")!= NULL) {
            add_error("Use of printf() function is not allowed.", line_number);
        }
        line_number++;
        line = strtok(NULL, "\n");
    }
    free(code_copy);

    // Test code without errors
    code = "int main() {\n"
           "    return 0;\n"
           "}\n";
    code_copy = strdup(code);
    line = strtok(code_copy, "\n");
    line_number = 1;
    while (line!= NULL) {
        line_number++;
        line = strtok(NULL, "\n");
    }
    free(code_copy);

    print_errors();

    return 0;
}