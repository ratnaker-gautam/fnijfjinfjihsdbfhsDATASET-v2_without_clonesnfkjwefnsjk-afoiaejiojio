//Falcon-180B DATASET v1.0 Category: Error handling ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <signal.h>
#include <setjmp.h>

#define MAX_LINE_SIZE 1024

static jmp_buf env;

void error_handler(int signum) {
    if (signum == SIGSEGV) {
        printf("Segmentation fault occurred.\n");
    } else if (signum == SIGINT) {
        printf("Interrupt signal received.\n");
    } else if (signum == SIGTERM) {
        printf("Termination signal received.\n");
    } else {
        printf("Unknown signal %d received.\n", signum);
    }
    longjmp(env, 1);
}

void my_error_handler(char *message) {
    fprintf(stderr, "Error: %s\n", message);
    exit(1);
}

int main() {
    char input_buffer[MAX_LINE_SIZE];

    if (signal(SIGSEGV, error_handler) == SIG_ERR) {
        my_error_handler("Failed to set SIGSEGV handler");
    }

    if (signal(SIGINT, error_handler) == SIG_ERR) {
        my_error_handler("Failed to set SIGINT handler");
    }

    if (signal(SIGTERM, error_handler) == SIG_ERR) {
        my_error_handler("Failed to set SIGTERM handler");
    }

    if (setjmp(env)!= 0) {
        return 1;
    }

    while (fgets(input_buffer, MAX_LINE_SIZE, stdin)!= NULL) {
        printf("You entered: %s", input_buffer);
    }

    return 0;
}