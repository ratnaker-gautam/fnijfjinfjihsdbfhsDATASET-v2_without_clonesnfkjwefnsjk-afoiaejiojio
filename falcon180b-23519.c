//Falcon-180B DATASET v1.0 Category: Error handling ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ERRORS 10
#define ERROR_MSG_SIZE 100

typedef struct {
    char *msg;
    int line;
    int col;
} Error;

Error errors[MAX_ERRORS];
int errorCount = 0;

void initError() {
    for (int i = 0; i < MAX_ERRORS; i++) {
        errors[i].msg = NULL;
    }
    errorCount = 0;
}

void addError(char *msg, int line, int col) {
    if (errorCount >= MAX_ERRORS) {
        printf("Error: Maximum errors reached.\n");
        exit(1);
    }

    errors[errorCount].msg = strdup(msg);
    errors[errorCount].line = line;
    errors[errorCount].col = col;

    errorCount++;
}

void printErrors() {
    printf("Errors:\n");
    for (int i = 0; i < errorCount; i++) {
        printf("Line %d, Column %d: %s\n", errors[i].line, errors[i].col, errors[i].msg);
    }
}

void freeErrors() {
    for (int i = 0; i < errorCount; i++) {
        free(errors[i].msg);
    }
}

int main() {
    initError();

    char input[1000];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        int line = 1;
        int col = 1;
        for (int i = 0; i < strlen(input); i++) {
            if (input[i] == '\n') {
                line++;
                col = 1;
            } else if (input[i] == '\t') {
                col += 8 - (col % 8);
            } else {
                col++;
            }

            if (col > 80) {
                addError("Line too long.", line, col);
            }
        }
    }

    printErrors();
    freeErrors();

    return 0;
}