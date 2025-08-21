//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

#define MAX_INPUT_LENGTH 100
#define WHITESPACE " \t\n\r\f\v"

int is_whitespace(char c) {
    return strchr(WHITESPACE, c)!= NULL;
}

int is_digit(char c) {
    return c >= '0' && c <= '9';
}

int is_alpha(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

int is_alpha_numeric(char c) {
    return is_alpha(c) || is_digit(c);
}

int is_valid_input(char *input) {
    int length = strlen(input);
    if (length == 0 || length > MAX_INPUT_LENGTH) {
        return 0;
    }
    for (int i = 0; i < length; i++) {
        if (!is_alpha_numeric(input[i])) {
            return 0;
        }
    }
    return 1;
}

int main() {
    char input[MAX_INPUT_LENGTH];
    printf("Enter your input: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0'; // Remove newline character from input
    if (is_valid_input(input)) {
        printf("Valid input: %s\n", input);
    } else {
        printf("Invalid input\n");
    }
    return 0;
}