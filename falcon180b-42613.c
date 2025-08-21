//Falcon-180B DATASET v1.0 Category: Error handling ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>

#define MAX_ERRORS 100
#define ERROR_MSG_LEN 512

typedef struct {
    int line_num;
    char *file_name;
    char msg[ERROR_MSG_LEN];
} error_t;

static error_t errors[MAX_ERRORS];
static int num_errors = 0;

void add_error(int line_num, const char *file_name, const char *fmt,...) {
    if (num_errors >= MAX_ERRORS) {
        fprintf(stderr, "Error: Too many errors.\n");
        exit(1);
    }

    va_list ap;
    va_start(ap, fmt);
    vsnprintf(errors[num_errors].msg, ERROR_MSG_LEN, fmt, ap);
    va_end(ap);

    errors[num_errors].line_num = line_num;
    errors[num_errors].file_name = strdup(file_name);

    ++num_errors;
}

void print_errors() {
    if (num_errors == 0) {
        printf("No errors.\n");
        return;
    }

    printf("Errors:\n");
    for (int i = 0; i < num_errors; ++i) {
        printf("%s:%d: %s\n", errors[i].file_name, errors[i].line_num, errors[i].msg);
    }
}

void free_errors() {
    for (int i = 0; i < num_errors; ++i) {
        free(errors[i].file_name);
    }
}

#define CHECK(cond) do { \
    if (!(cond)) { \
        add_error(__LINE__, __FILE__, #cond); \
        return; \
    } \
} while (0)

int main() {
    int a = 10;
    int b = 20;

    CHECK(a == 10);
    CHECK(b == 20);

    return 0;
}