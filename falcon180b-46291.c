//Falcon-180B DATASET v1.0 Category: Error handling ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <setjmp.h>

#define MAX_ERRORS 100

typedef struct {
    jmp_buf env;
    int count;
    char *messages[MAX_ERRORS];
} error_t;

void error_init(error_t *e) {
    e->count = 0;
}

void error_push(error_t *e, const char *format,...) {
    if (e->count >= MAX_ERRORS) {
        fprintf(stderr, "Error stack overflow.\n");
        exit(1);
    }
    va_list ap;
    va_start(ap, format);
    vsnprintf(e->messages[e->count], sizeof(e->messages[0]), format, ap);
    e->count++;
    va_end(ap);
}

void error_throw(error_t *e, int code) {
    longjmp(e->env, code);
}

void error_catch(error_t *e, int code) {
    if (code == 0) {
        return;
    }
    printf("Error %d: %s\n", code, e->messages[--e->count]);
}

int main() {
    error_t e;
    error_init(&e);

    int x = 10;
    if (x == 0) {
        error_push(&e, "Division by zero is not allowed.");
        error_throw(&e, 1);
    }

    if (x < 0) {
        error_push(&e, "Negative numbers are not allowed.");
        error_throw(&e, 2);
    }

    printf("Result: %d\n", x);

    return 0;
}