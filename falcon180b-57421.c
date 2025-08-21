//Falcon-180B DATASET v1.0 Category: Error handling ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <errno.h>
#include <string.h>
#include <signal.h>
#include <setjmp.h>

#define MAX_ERRORS 10

typedef struct {
    char *message;
    int code;
} error_t;

error_t errors[MAX_ERRORS];
int num_errors = 0;

void error_handler(int signum) {
    if (signum == SIGSEGV) {
        printf("Segmentation fault occurred!\n");
    } else if (signum == SIGABRT) {
        printf("Abort signal received!\n");
    } else {
        printf("Unknown signal %d received!\n", signum);
    }
    exit(1);
}

int main() {
    signal(SIGSEGV, error_handler);
    signal(SIGABRT, error_handler);

    char *input = NULL;
    size_t input_len = 0;

    if (getline(&input, &input_len, stdin) == -1) {
        perror("getline");
        exit(1);
    }

    if (input_len <= 0 || input_len >= 1024) {
        errors[num_errors].message = "Input must be between 1 and 1023 characters long. ";
        errors[num_errors].code = 1;
        num_errors++;
    } else if (strlen(input)!= input_len) {
        errors[num_errors].message = "Input contains null characters. ";
        errors[num_errors].code = 2;
        num_errors++;
    } else {
        printf("You entered: %s\n", input);
    }

    for (int i = 0; i < num_errors; i++) {
        printf("Error %d: %s\n", errors[i].code, errors[i].message);
    }

    return 0;
}