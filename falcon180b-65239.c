//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <errno.h>
#include <assert.h>
#include <signal.h>

#define MAX_LINE_LENGTH 1024
#define MAX_INPUT_LENGTH 4096

void die(const char *msg) {
    perror(msg);
    exit(1);
}

void cleanup(int signum) {
    if (signum == SIGINT) {
        fprintf(stderr, "Interrupted by user.\n");
    } else if (signum == SIGTERM) {
        fprintf(stderr, "Terminated.\n");
    } else {
        fprintf(stderr, "Unknown signal %d.\n", signum);
    }
    exit(0);
}

void sanitize_input(char *input) {
    char *p = input;
    while (*p) {
        if (!isalnum(*p)) {
            *p = '_';
        }
        p++;
    }
}

int main() {
    char input[MAX_INPUT_LENGTH];
    char line[MAX_LINE_LENGTH];
    int input_length = 0;

    signal(SIGINT, cleanup);
    signal(SIGTERM, cleanup);

    printf("Enter input (up to %d characters):\n", MAX_INPUT_LENGTH - 1);
    fgets(line, MAX_LINE_LENGTH, stdin);

    if (strlen(line) > MAX_LINE_LENGTH - 1) {
        die("Input too long");
    }

    strcpy(input, line);
    input_length = strlen(input);

    if (input_length > MAX_INPUT_LENGTH - 1) {
        die("Input too long");
    }

    sanitize_input(input);

    printf("Sanitized input: %s\n", input);

    return 0;
}