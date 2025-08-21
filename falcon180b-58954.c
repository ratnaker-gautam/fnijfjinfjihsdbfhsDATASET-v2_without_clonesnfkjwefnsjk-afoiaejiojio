//Falcon-180B DATASET v1.0 Category: Error handling ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ERRORS 10

typedef struct {
    char *message;
    int line_number;
} Error;

int num_errors = 0;
Error errors[MAX_ERRORS];

void add_error(char *message, int line_number) {
    if (num_errors >= MAX_ERRORS) {
        printf("Error: Too many errors, cannot add more.\n");
        return;
    }
    errors[num_errors].message = strdup(message);
    errors[num_errors].line_number = line_number;
    num_errors++;
}

void print_errors() {
    printf("Found %d errors:\n", num_errors);
    for (int i = 0; i < num_errors; i++) {
        printf("Error %d: %s (line %d)\n", i + 1, errors[i].message, errors[i].line_number);
    }
}

int main() {
    FILE *file = fopen("example.c", "r");
    if (file == NULL) {
        add_error("Could not open file", __LINE__);
        return 1;
    }

    char line[1024];
    int line_number = 1;
    while (fgets(line, sizeof(line), file)!= NULL) {
        int len = strlen(line);
        if (len > 0 && line[len - 1]!= '\n') {
            add_error("Line too long", line_number);
        }
        line_number++;
    }

    fclose(file);

    return 0;
}