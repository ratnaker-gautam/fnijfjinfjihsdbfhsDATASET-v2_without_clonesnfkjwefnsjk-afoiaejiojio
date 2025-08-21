//Falcon-180B DATASET v1.0 Category: Error handling ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <time.h>
#include <math.h>

#define ERR_MAX 100
#define ERR_MSG_MAX 256

typedef struct {
    int code;
    char msg[ERR_MSG_MAX];
} error_t;

static error_t err_list[ERR_MAX];
static int err_count = 0;

void init_errors() {
    memset(err_list, 0, sizeof(err_list));
    err_count = 0;
}

int add_error(int code, const char* fmt,...) {
    va_list ap;
    char msg[ERR_MSG_MAX];

    if (err_count >= ERR_MAX) {
        return -1;
    }

    va_start(ap, fmt);
    vsnprintf(msg, ERR_MSG_MAX, fmt, ap);
    va_end(ap);

    err_list[err_count].code = code;
    strncpy(err_list[err_count].msg, msg, ERR_MSG_MAX);

    err_count++;

    return 0;
}

const char* get_error_msg(int code) {
    if (code >= 0 && code < ERR_MAX) {
        return err_list[code].msg;
    }

    return "Unknown error";
}

int main() {
    init_errors();

    add_error(1, "Division by zero");
    add_error(2, "File not found (%s)");
    add_error(3, "Out of memory");

    int x = 10;
    int y = 0;
    int z = x / y;

    if (z == 0) {
        printf("Error: %s\n", get_error_msg(1));
    } else {
        FILE* fp = fopen("nonexistent.txt", "r");
        if (fp == NULL) {
            printf("Error: %s\n", get_error_msg(2));
        } else {
            fclose(fp);
        }
    }

    return 0;
}