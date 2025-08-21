//Falcon-180B DATASET v1.0 Category: Error handling ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <setjmp.h>

#define MAX_ERRORS 10
#define ERROR_MSG_LEN 512

typedef struct {
    jmp_buf env;
    int code;
    char msg[ERROR_MSG_LEN];
} error_t;

static int num_errors = 0;
static error_t errors[MAX_ERRORS];

void error_init(void) {
    num_errors = 0;
}

void error_set(int code, const char *fmt,...) {
    if (num_errors >= MAX_ERRORS) {
        fprintf(stderr, "Too many errors, aborting...\n");
        abort();
    }

    va_list ap;
    va_start(ap, fmt);
    vsnprintf(errors[num_errors].msg, ERROR_MSG_LEN, fmt, ap);
    va_end(ap);

    errors[num_errors].code = code;
    longjmp(errors[num_errors].env, code);
}

void error_throw(int code) {
    if (num_errors == 0) {
        fprintf(stderr, "No error set, aborting...\n");
        abort();
    }

    longjmp(errors[num_errors - 1].env, code);
}

void error_print(void) {
    if (num_errors == 0) {
        printf("No errors\n");
        return;
    }

    printf("Errors:\n");
    for (int i = 0; i < num_errors; i++) {
        printf("%d: %s\n", errors[i].code, errors[i].msg);
    }
}

int main(void) {
    error_init();

    int x = 10;
    int y = 0;

    if (y == 0) {
        error_set(1, "Division by zero is not allowed.");
    } else {
        x /= y;
    }

    printf("Result: %d\n", x);

    error_print();

    return 0;
}