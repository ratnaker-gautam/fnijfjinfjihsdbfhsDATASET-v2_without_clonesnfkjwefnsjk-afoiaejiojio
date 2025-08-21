//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: Dennis Ritchie
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256
#define MAX_SANITIZED_LENGTH 256

void sanitize_input(const char *input, char *output) {
    int j = 0;
    for (int i = 0; input[i] != '\0' && j < MAX_SANITIZED_LENGTH - 1; ++i) {
        if (isalnum(input[i]) || input[i] == ' ') {
            output[j++] = input[i];
        }
    }
    output[j] = '\0'; // Null-terminate the sanitized string
}

void to_lower_case(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int main() {
    char user_input[MAX_INPUT_LENGTH];
    char sanitized_input[MAX_SANITIZED_LENGTH];

    printf("Welcome to the Input Sanitizer! Please enter a string:\n");

    if (fgets(user_input, sizeof(user_input), stdin) != NULL) {
        // Remove newline character from the input if it's there
        user_input[strcspn(user_input, "\n")] = 0;

        // Sanitize user input
        sanitize_input(user_input, sanitized_input);
        printf("Sanitized input: %s\n", sanitized_input);

        // Convert to lower case for comparison (this is just an example operation)
        to_lower_case(sanitized_input);
        printf("Lowercase sanitized input: %s\n", sanitized_input);

        // Example of further processing
        if (strlen(sanitized_input) > 0) {
            printf("Processing sanitized input...\n");
            // Simulate some processing, like counting characters
            int char_count[256] = {0}; // Simple array to count characters
            for (int i = 0; sanitized_input[i] != '\0'; i++) {
                char_count[(unsigned char)sanitized_input[i]]++;
            }

            printf("Character frequencies:\n");
            for (int i = 0; i < 256; i++) {
                if (char_count[i] > 0) {
                    printf("'%c': %d\n", i, char_count[i]);
                }
            }
        } else {
            printf("No valid input provided after sanitization.\n");
        }
    } else {
        printf("Failed to read input.\n");
    }

    return 0;
}