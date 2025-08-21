//Falcon-180B DATASET v1.0 Category: Error handling ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ERRORS 10
#define ERROR_MSG_LEN 80

typedef struct {
    char msg[ERROR_MSG_LEN];
    int line_num;
    int col_num;
} Error;

int error_count = 0;
Error errors[MAX_ERRORS];

void add_error(const char* msg, int line_num, int col_num) {
    if (error_count >= MAX_ERRORS) {
        printf("Error: Too many errors, cannot add more.\n");
        return;
    }
    strncpy(errors[error_count].msg, msg, ERROR_MSG_LEN - 1);
    errors[error_count].msg[ERROR_MSG_LEN - 1] = '\0';
    errors[error_count].line_num = line_num;
    errors[error_count].col_num = col_num;
    error_count++;
}

void print_errors() {
    if (error_count == 0) {
        printf("No errors found.\n");
        return;
    }
    printf("Found %d errors:\n", error_count);
    for (int i = 0; i < error_count; i++) {
        printf("Line %d, Column %d: %s\n", errors[i].line_num, errors[i].col_num, errors[i].msg);
    }
}

int main() {
    char* code = "int main() {\n"
                  "    printf(\"Hello, world!\");\n"
                  "    return 0;\n"
                  "}\n";
    int line_num = 1;
    int col_num = 1;
    char* token;
    while ((token = strtok(code, "\n"))!= NULL) {
        int len = strlen(token);
        for (int i = 0; i < len; i++) {
            if (token[i] == ';') {
                add_error("Missing semicolon", line_num, col_num + i + 1);
            } else if (token[i] == '}') {
                if (col_num == 1) {
                    add_error("Unexpected }", line_num, col_num + i + 1);
                }
            }
            col_num++;
        }
        line_num++;
        col_num = 1;
    }
    print_errors();
    return 0;
}