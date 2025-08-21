//Falcon-180B DATASET v1.0 Category: Error handling ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ERRORS 10
#define ERROR_MSG_LEN 100

typedef struct {
    char msg[ERROR_MSG_LEN];
    int line;
    int col;
} Error;

int num_errors = 0;
Error errors[MAX_ERRORS];

void add_error(char* msg, int line, int col) {
    if (num_errors >= MAX_ERRORS) {
        printf("Error: Too many errors\n");
        exit(1);
    }

    strcpy(errors[num_errors].msg, msg);
    errors[num_errors].line = line;
    errors[num_errors].col = col;

    num_errors++;
}

void print_errors() {
    printf("Errors:\n");
    for (int i = 0; i < num_errors; i++) {
        printf("%d:%d: %s\n", errors[i].line, errors[i].col, errors[i].msg);
    }
}

int main() {
    char* code = "int main() {\n"
                  "    printf(\"Hello, world!\");\n"
                  "    return 0;\n"
                  "}\n";
    int line = 1;
    int col = 1;

    for (char* p = code; *p; p++) {
        if (*p == '\n') {
            line++;
            col = 1;
        } else if (*p == ';') {
            add_error("Missing semicolon", line, col);
        } else if (*p == '}') {
            if (col!= 1) {
                add_error("Semicolon expected", line, col);
            }
        } else if (*p == '(') {
            col++;
        } else if (*p == ')') {
            col--;
        }

        col++;
    }

    if (col!= 1) {
        add_error("Semicolon expected", line, col);
    }

    print_errors();

    return 0;
}