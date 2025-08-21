//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

void strip_whitespace(char *str) {
    char *p = str;
    while(*p) {
        if (isspace((unsigned char)*p)) {
            char *q = p;
            while (*q) {
                *q = *(q + 1);
                q++;
            }
        } else {
            p++;
        }
    }
}

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

int contains_invalid_chars(const char *str) {
    while (*str) {
        if (!isalnum((unsigned char)*str) && *str != '_' && *str != '-') {
            return 1; // Found an invalid character
        }
        str++;
    }
    return 0; // No invalid characters found
}

void sanitize_input(char *input) {
    // Strip whitespace and convert to lowercase
    strip_whitespace(input);
    to_lowercase(input);
    
    // Check for invalid characters
    if (contains_invalid_chars(input)) {
        fprintf(stderr, "Error: Input contains invalid characters.\n");
        exit(EXIT_FAILURE);
    }
}

void get_user_input(char *input, size_t length) {
    printf("Enter your input (max %zu characters): ", length - 1);
    if (fgets(input, length, stdin) != NULL) {
        input[strcspn(input, "\n")] = 0; // Remove trailing newline
    } else {
        fprintf(stderr, "Error reading input.\n");
        exit(EXIT_FAILURE);
    }
}

int main() {
    char userInput[MAX_INPUT_LENGTH];

    // Step 1: Get input from user
    get_user_input(userInput, MAX_INPUT_LENGTH);
    
    // Step 2: Sanitize the input
    sanitize_input(userInput);

    // Step 3: Process the sanitized input
    printf("Sanitized input: %s\n", userInput);

    // Step 4: Continue with application logic (if needed)
    /* More application code can be added here as needed. */

    return EXIT_SUCCESS;
}