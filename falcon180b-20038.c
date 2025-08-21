//Falcon-180B DATASET v1.0 Category: Error handling ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 256
#define MAX_NUM_ERRORS 10
#define ERROR_FILE "error.log"

typedef struct {
    char *file;
    int line;
    char *msg;
} Error;

Error errors[MAX_NUM_ERRORS];
int num_errors = 0;

void log_error(char *file, int line, char *msg) {
    if (num_errors >= MAX_NUM_ERRORS) {
        fprintf(stderr, "ERROR: Maximum number of errors reached.\n");
        return;
    }
    errors[num_errors].file = strdup(file);
    errors[num_errors].line = line;
    errors[num_errors].msg = strdup(msg);
    num_errors++;
}

void print_errors() {
    if (num_errors == 0) {
        printf("No errors found.\n");
        return;
    }
    FILE *f = fopen(ERROR_FILE, "w");
    if (f == NULL) {
        fprintf(stderr, "ERROR: Could not open error file for writing.\n");
        return;
    }
    for (int i = 0; i < num_errors; i++) {
        fprintf(f, "Error in %s on line %d:\n%s\n", errors[i].file, errors[i].line, errors[i].msg);
        printf("Error in %s on line %d:\n%s\n", errors[i].file, errors[i].line, errors[i].msg);
    }
    fclose(f);
}

void free_errors() {
    for (int i = 0; i < num_errors; i++) {
        free(errors[i].file);
        free(errors[i].msg);
    }
}

void my_assert(int expr, char *file, int line, char *msg) {
    if (!expr) {
        log_error(file, line, msg);
        printf("Assertion failed: %s\n", msg);
        exit(1);
    }
}

int main() {
    char line[MAX_LINE_LEN];
    FILE *f = fopen("example.c", "r");
    if (f == NULL) {
        fprintf(stderr, "ERROR: Could not open file for reading.\n");
        return 1;
    }
    int line_num = 1;
    while (fgets(line, MAX_LINE_LEN, f)!= NULL) {
        printf("%d: %s", line_num, line);
        line_num++;
    }
    fclose(f);
    return 0;
}