//Falcon-180B DATASET v1.0 Category: Error handling ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_NUM_ERRORS 100

int num_errors = 0;
char *error_messages[MAX_NUM_ERRORS];

void add_error(char *message) {
    if (num_errors >= MAX_NUM_ERRORS) {
        printf("Error: Too many errors\n");
        exit(1);
    }
    error_messages[num_errors] = strdup(message);
    num_errors++;
}

void print_errors() {
    if (num_errors == 0) {
        printf("No errors\n");
    } else {
        printf("Errors:\n");
        for (int i = 0; i < num_errors; i++) {
            printf("%s\n", error_messages[i]);
        }
    }
}

int main() {
    char buffer[MAX_LINE_LENGTH];
    FILE *file = fopen("input.txt", "r");
    if (file == NULL) {
        add_error("Could not open input file");
        return 1;
    }
    while (fgets(buffer, MAX_LINE_LENGTH, file)!= NULL) {
        char *token = strtok(buffer, " ");
        while (token!= NULL) {
            if (strlen(token) > MAX_LINE_LENGTH) {
                add_error("Line too long");
            }
            token = strtok(NULL, " ");
        }
    }
    fclose(file);
    print_errors();
    return 0;
}