//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256
#define VISIONARY_PROMPT "🌌 Welcome to the Visionary User Input Sanitizer! 🌌\n" \
                        "Please enter a string to be sanitized:\n"

void sanitize_input(const char *input, char *sanitized_output) {
    int j = 0;
    for (int i = 0; input[i] != '\0' && i < MAX_INPUT_SIZE - 1; i++) {
        if (isprint(input[i]) && input[i] != '<' && input[i] != '>') {
            sanitized_output[j++] = input[i];
        }
    }
    sanitized_output[j] = '\0'; // Null-terminate the sanitized string
}

void remove_extra_spaces(char *string) {
    char *src = string, *dst = string;
    int in_space = 0; // Flag to track if we're in a space

    while (*src) {
        if (isspace(*src)) {
            if (!in_space) { 
                *dst++ = *src; // Copy one space only
                in_space = 1; 
            }
        } else {
            *dst++ = *src; // Copy non-space characters
            in_space = 0;
        }
        src++;
    }
    *dst = '\0'; // Null-terminate
}

void print_sanitized_result(const char *sanitized_output) {
    printf("✨ Sanitized Output: \"%s\" ✨\n", sanitized_output);
}

int main() {
    char raw_input[MAX_INPUT_SIZE];
    char sanitized_output[MAX_INPUT_SIZE];

    printf("%s", VISIONARY_PROMPT);
    if (fgets(raw_input, sizeof(raw_input), stdin) != NULL) {
        raw_input[strcspn(raw_input, "\n")] = 0; // Remove trailing newline if present
        sanitize_input(raw_input, sanitized_output);
        remove_extra_spaces(sanitized_output);
        print_sanitized_result(sanitized_output);
    } else {
        fprintf(stderr, "Error reading input.\n");
    }

    return 0;
}