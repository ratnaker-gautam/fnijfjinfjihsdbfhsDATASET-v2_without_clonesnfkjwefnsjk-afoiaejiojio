//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define WHITESPACE_CHARS " \n\r\t"

int is_whitespace(char c) {
    char *whitespace_chars = WHITESPACE_CHARS;
    while (*whitespace_chars) {
        if (c == *whitespace_chars) {
            return 1;
        }
        whitespace_chars++;
    }
    return 0;
}

int is_digit(char c) {
    if (c >= '0' && c <= '9') {
        return 1;
    }
    return 0;
}

int is_letter(char c) {
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) {
        return 1;
    }
    return 0;
}

int is_valid_input(char *input) {
    int i = 0;
    while (input[i]) {
        if (!is_whitespace(input[i]) &&!is_letter(input[i]) &&!is_digit(input[i])) {
            return 0;
        }
        i++;
    }
    return 1;
}

int main() {
    char input[MAX_LINE_LENGTH];
    printf("Enter your input: ");
    fgets(input, MAX_LINE_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0'; // remove newline character

    if (is_valid_input(input)) {
        printf("Your input is valid.\n");
    } else {
        printf("Your input contains invalid characters.\n");
    }

    return 0;
}