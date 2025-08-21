//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 1024
#define MAX_ALLOWED_INVALID_CHARACTERS 3

typedef struct {
    char *input;
    size_t length;
    size_t num_invalid_characters;
} InputSanitizationResult;

InputSanitizationResult sanitize_input(const char *input) {
    InputSanitizationResult result;
    result.input = NULL;
    result.length = 0;
    result.num_invalid_characters = 0;

    if (input == NULL || input[0] == '\0') {
        return result;
    }

    result.length = strlen(input);
    result.input = malloc(result.length + 1);
    if (result.input == NULL) {
        return result;
    }

    strcpy(result.input, input);

    for (size_t i = 0; i < result.length; i++) {
        if (!isalnum(result.input[i]) && result.input[i] != ' ') {
            result.input[i] = '?';
            result.num_invalid_characters++;
        }
    }

    return result;
}

void print_input_sanitization_result(const InputSanitizationResult *result) {
    if (result == NULL || result->input == NULL) {
        printf("Invalid input\n");
        return;
    }

    printf("Input: %s\n", result->input);
    printf("Length: %zu\n", result->length);
    printf("Number of invalid characters: %zu\n", result->num_invalid_characters);
}

int main() {
    char input[MAX_INPUT_LENGTH];
    InputSanitizationResult result;

    printf("Enter a string: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);

    result = sanitize_input(input);

    printf("Sanitized input:\n");
    print_input_sanitization_result(&result);

    free(result.input);

    return 0;
}