//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <stdbool.h>

#define MAX_INPUT_LENGTH 1024
#define MAX_ALLOWED_CHARS_LENGTH 128

bool is_allowed_char(char c) {
    static const char allowed_chars[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_";
    size_t allowed_chars_length = strlen(allowed_chars);
    for (size_t i = 0; i < allowed_chars_length; i++) {
        if (c == allowed_chars[i]) {
            return true;
        }
    }
    return false;
}

void sanitize_input(char* input) {
    size_t input_length = strlen(input);
    char sanitized_input[MAX_INPUT_LENGTH] = {0};
    char allowed_chars[MAX_ALLOWED_CHARS_LENGTH] = {0};
    size_t allowed_chars_length = 0;

    if (input_length > MAX_INPUT_LENGTH) {
        printf("Input too long. Maximum length is %d characters.\n", MAX_INPUT_LENGTH);
        exit(1);
    }

    for (size_t i = 0; i < input_length; i++) {
        if (is_allowed_char(input[i])) {
            sanitized_input[i] = input[i];
        } else {
            sanitized_input[i] = '_';
        }
    }

    printf("Sanitized input: %s\n", sanitized_input);
}

int main() {
    char input[MAX_INPUT_LENGTH];
    printf("Enter input to sanitize: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);
    sanitize_input(input);

    return 0;
}