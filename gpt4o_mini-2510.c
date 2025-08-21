//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>

#define MAX_INPUT_SIZE 256

// Function to sanitize input
int sanitize_input(const char *input, char *sanitized) {
    regex_t regex;
    const char *pattern = "^[a-zA-Z0-9_\\s]*$"; // Only allow alphanumeric and underscore
    int reti;

    // Compile regex
    reti = regcomp(&regex, pattern, REG_EXTENDED);
    if (reti) {
        fprintf(stderr, "Could not compile regex\n");
        return 0;
    }

    // Execute regex
    reti = regexec(&regex, input, 0, NULL, 0);
    if (!reti) { // If input matches the pattern
        strncpy(sanitized, input, MAX_INPUT_SIZE);
        sanitized[MAX_INPUT_SIZE - 1] = '\0'; // Null-terminate
        regfree(&regex);
        return 1; // Sanitization successful
    }
    else if (reti == REG_NOMATCH) {
        fprintf(stderr, "Input contains disallowed characters\n");
        regfree(&regex);
        return 0; // Sanitization failed
    }
    else {
        fprintf(stderr, "Regex match failed\n");
        regfree(&regex);
        return 0; // Regex execution error
    }
}

void display_welcome_message() {
    printf("=================================\n");
    printf("      User Input Sanitizer      \n");
    printf("=================================\n");
    printf("Please enter your data (alphanumeric and underscores only):\n");
}

int main() {
    char user_input[MAX_INPUT_SIZE];
    char sanitized_input[MAX_INPUT_SIZE];

    display_welcome_message();

    // Get user input
    if (fgets(user_input, sizeof(user_input), stdin) != NULL) {
        // Remove newline character if present
        size_t len = strlen(user_input);
        if (len > 0 && user_input[len - 1] == '\n') {
            user_input[len - 1] = '\0';
        }

        // Sanitize user input
        if (sanitize_input(user_input, sanitized_input)) {
            printf("Sanitized input: %s\n", sanitized_input);
            // Here you can continue processing the sanitized input,
            // such as storing it in a database or further processing.
        } else {
            fprintf(stderr, "Failed to sanitize input. Please try again.\n");
        }
    } else {
        fprintf(stderr, "Error reading input.\n");
    }

    return 0;
}