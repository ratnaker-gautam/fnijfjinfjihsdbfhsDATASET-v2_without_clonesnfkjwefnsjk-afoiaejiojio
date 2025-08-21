//Falcon-180B DATASET v1.0 Category: Error handling ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_ERROR_MESSAGES 100

typedef struct {
    char *file;
    int line;
    char *message;
} ErrorMessage;

ErrorMessage error_messages[MAX_ERROR_MESSAGES];
int num_error_messages = 0;

void add_error_message(char *file, int line, char *message) {
    if (num_error_messages >= MAX_ERROR_MESSAGES) {
        printf("Error: Too many error messages.\n");
        exit(1);
    }

    error_messages[num_error_messages] = (ErrorMessage) {
       .file = file,
       .line = line,
       .message = message
    };

    num_error_messages++;
}

void print_error_messages() {
    if (num_error_messages == 0) {
        printf("No errors found.\n");
        return;
    }

    printf("Errors found:\n");
    for (int i = 0; i < num_error_messages; i++) {
        printf("%s:%d: %s\n", error_messages[i].file, error_messages[i].line, error_messages[i].message);
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    char *filename = "example.c";
    char *error_message = "Syntax error";

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file '%s'.\n", filename);
        exit(1);
    }

    int line_number = 1;
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (strstr(line, "syntax error")!= NULL) {
            add_error_message(filename, line_number, error_message);
        }
        line_number++;
    }

    fclose(file);
    print_error_messages();

    return 0;
}