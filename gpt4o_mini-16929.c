//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256
#define ALLOWED_CHARACTERS "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_"

// Function Prototypes
void get_user_input(char *input);
void sanitize_input(const char *input, char *sanitized_output);
int is_character_allowed(char c);
void display_sanitized_output(const char *input, const char *sanitized_output);

int main() {
    char user_input[MAX_INPUT_LENGTH];
    char sanitized_input[MAX_INPUT_LENGTH];

    get_user_input(user_input);
    sanitize_input(user_input, sanitized_input);
    display_sanitized_output(user_input, sanitized_input);

    return 0;
}

void get_user_input(char *input) {
    printf("Enter a string (maximum %d characters): ", MAX_INPUT_LENGTH - 1);
    if (fgets(input, MAX_INPUT_LENGTH, stdin) != NULL) {
        // Remove newline character, if present
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }
    } else {
        fprintf(stderr, "Error reading input!\n");
        exit(EXIT_FAILURE);
    }
}

void sanitize_input(const char *input, char *sanitized_output) {
    int j = 0;

    for (int i = 0; input[i] != '\0'; i++) {
        if (is_character_allowed(input[i])) {
            sanitized_output[j++] = input[i];
        }
    }

    sanitized_output[j] = '\0'; // Null-terminate the sanitized string
}

int is_character_allowed(char c) {
    return strchr(ALLOWED_CHARACTERS, c) != NULL;
}

void display_sanitized_output(const char *input, const char *sanitized_output) {
    printf("\nOriginal Input: %s\n", input);
    printf("Sanitized Output: %s\n", sanitized_output);
}