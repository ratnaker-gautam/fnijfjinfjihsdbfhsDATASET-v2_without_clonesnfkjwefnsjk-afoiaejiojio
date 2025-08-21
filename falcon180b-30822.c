//Falcon-180B DATASET v1.0 Category: Error handling ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ERRORS 10
#define ERROR_MSG_LEN 80

typedef struct {
    char msg[ERROR_MSG_LEN];
    int line;
    int col;
} Error;

int num_errors = 0;
Error errors[MAX_ERRORS];

void add_error(int line, int col, const char* msg) {
    if (num_errors >= MAX_ERRORS) {
        printf("Too many errors, aborting.\n");
        exit(1);
    }
    strncpy(errors[num_errors].msg, msg, ERROR_MSG_LEN - 1);
    errors[num_errors].msg[ERROR_MSG_LEN - 1] = '\0';
    errors[num_errors].line = line;
    errors[num_errors].col = col;
    num_errors++;
}

void print_errors() {
    if (num_errors == 0) {
        printf("No errors found.\n");
    } else {
        printf("Found %d errors:\n", num_errors);
        for (int i = 0; i < num_errors; i++) {
            printf("Line %d, column %d: %s\n", errors[i].line, errors[i].col, errors[i].msg);
        }
    }
}

int main() {
    FILE* f = fopen("example.c", "r");
    if (f == NULL) {
        printf("Could not open file.\n");
        return 1;
    }

    char line[1024];
    int line_num = 1;
    while (fgets(line, sizeof(line), f)!= NULL) {
        int col_num = 1;
        for (int i = 0; line[i]!= '\0'; i++) {
            if (line[i] == ';') {
                if (col_num == 1) {
                    add_error(line_num, i + 1, "Missing statement after semicolon");
                }
            } else if (line[i] == '}') {
                if (col_num == 1) {
                    add_error(line_num, i + 1, "Missing statement after closing brace");
                }
            }
            col_num++;
        }
        line_num++;
    }

    fclose(f);
    print_errors();

    return 0;
}