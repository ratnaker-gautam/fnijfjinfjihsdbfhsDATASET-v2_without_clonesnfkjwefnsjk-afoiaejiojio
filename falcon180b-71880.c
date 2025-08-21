//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 1000
#define WHITESPACE_CHARS " \t\n\r\f\v"
#define ALPHA_NUMERIC_CHARS "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789"

int is_whitespace(char c) {
    char* whitespace = WHITESPACE_CHARS;
    while (*whitespace) {
        if (c == *whitespace) {
            return 1;
        }
        whitespace++;
    }
    return 0;
}

int is_alpha_numeric(char c) {
    char* alpha_numeric = ALPHA_NUMERIC_CHARS;
    while (*alpha_numeric) {
        if (c == *alpha_numeric) {
            return 1;
        }
        alpha_numeric++;
    }
    return 0;
}

void sanitize_input(char* input) {
    int input_length = strlen(input);
    if (input_length > MAX_INPUT_LENGTH) {
        printf("Error: Input is too long.\n");
        exit(1);
    }
    for (int i = 0; i < input_length; i++) {
        char c = input[i];
        if (!is_alpha_numeric(c)) {
            printf("Error: Input contains non-alphanumeric characters.\n");
            exit(1);
        }
    }
}

int main() {
    char input[MAX_INPUT_LENGTH];
    printf("Enter input: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';
    sanitize_input(input);
    printf("Sanitized input: %s\n", input);
    return 0;
}