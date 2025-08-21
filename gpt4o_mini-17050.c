//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: imaginative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

void clear_buffer() {
    while (getchar() != '\n'); // clear the input buffer
}

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int is_valid_character(char ch) {
    // Allow letters, numbers, spaces, and some special characters.
    return (isalnum(ch) || ch == ' ' || ch == '.' || ch == ',' || ch == '-' || ch == '_');
}

void sanitize_input(char *input, char *sanitized) {
    int j = 0;
    for (int i = 0; input[i]; i++) {
        if (is_valid_character(input[i])) {
            sanitized[j++] = input[i]; // Only copy valid characters
        }
    }
    sanitized[j] = '\0'; // Null terminate the sanitized string
}

void greeting() {
    printf("~~ Welcome to the Enchanted Input Sanitizer! ~~\n");
    printf("Here, we ensure your input is as pure as freshly fallen snow.\n");
    printf("No harmful characters will pass through our mystical gates!\n");
    printf("*****************************************************\n");
}

void input_process_loop() {
    char input[MAX_INPUT_LENGTH];
    char sanitized[MAX_INPUT_LENGTH];

    while (1) {
        printf("Enter your text (type 'exit' to leave the magic world): ");
        fgets(input, MAX_INPUT_LENGTH, stdin);
        
        // Remove newline character if present
        input[strcspn(input, "\n")] = '\0';

        // Check for exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Thank you for visiting our enchanted world! Farewell!\n");
            break;
        }

        // Convert to lowercase
        to_lowercase(input);
        
        // Sanitize the input
        sanitize_input(input, sanitized);
        
        // Output results
        printf("Your original input: '%s'\n", input);
        printf("Your sanitized input: '%s'\n", sanitized);
        printf("*****************************************************\n");
    }
}

int main() {
    greeting();
    input_process_loop();
    return 0;
}