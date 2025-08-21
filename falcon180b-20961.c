//Falcon-180B DATASET v1.0 Category: Error handling ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_ERROR_MESSAGES 10
#define ERROR_MESSAGE_BUFFER_SIZE 256

typedef struct {
    char *message;
    int line_number;
} ErrorMessage;

ErrorMessage error_messages[MAX_ERROR_MESSAGES];
int num_error_messages = 0;

void add_error_message(char *message, int line_number) {
    if (num_error_messages >= MAX_ERROR_MESSAGES) {
        fprintf(stderr, "Error: too many errors\n");
        exit(1);
    }
    error_messages[num_error_messages].message = strdup(message);
    error_messages[num_error_messages].line_number = line_number;
    num_error_messages++;
}

void print_error_messages() {
    if (num_error_messages == 0) {
        printf("No errors found\n");
        return;
    }
    printf("Errors found:\n");
    for (int i = 0; i < num_error_messages; i++) {
        printf("Line %d: %s\n", error_messages[i].line_number, error_messages[i].message);
    }
}

int main() {
    FILE *file = fopen("example.c", "r");
    if (file == NULL) {
        perror("fopen");
        exit(1);
    }
    char line[MAX_LINE_LENGTH];
    int line_number = 1;
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *error_message = strstr(line, "error");
        if (error_message!= NULL) {
            add_error_message("Found error", line_number);
        }
        line_number++;
    }
    fclose(file);
    print_error_messages();
    return 0;
}