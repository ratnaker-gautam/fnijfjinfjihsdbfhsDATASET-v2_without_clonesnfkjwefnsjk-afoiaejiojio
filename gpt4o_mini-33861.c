//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 1024

void remove_newline(char *str) {
    str[strcspn(str, "\n")] = 0; // Remove newline character
}

int sanitize_input(char *input) {
    char *p;
    int length = strlen(input);
    
    // Check for forbidden characters
    for (p = input; *p; p++) {
        if (!isalnum((unsigned char)*p) && !isspace((unsigned char)*p)) {
            printf("Input contains invalid characters: %c\n", *p);
            return 0;
        }
    }
    
    // Truncate input if too long
    if (length >= BUFFER_SIZE) {
        printf("Input too long, truncating...\n");
        input[BUFFER_SIZE - 1] = '\0'; // Keep it safe
    }
    
    return 1; // Input is safe
}

void echo_sanitized_input(char *input) {
    printf("Sanitized input: %s\n", input);
}

int main() {
    char user_input[BUFFER_SIZE];
    char *prompt = "Enter your input (only alphanumeric characters and spaces are allowed): ";
    
    printf("%s", prompt);
    if (fgets(user_input, sizeof(user_input), stdin) != NULL) {
        remove_newline(user_input);
        
        if (sanitize_input(user_input)) {
            echo_sanitized_input(user_input);
        } else {
            printf("Exiting due to invalid input.\n");
            return 1; // Invalid input detected
        }
    } else {
        printf("Error reading input!");
        return 1; // Input reading error
    }

    // Extra: Loop to allow repeated inputs
    while (1) {
        printf("%s", prompt);
        if (fgets(user_input, sizeof(user_input), stdin) != NULL) {
            remove_newline(user_input);
            
            if (sanitize_input(user_input)) {
                echo_sanitized_input(user_input);
            } else {
                printf("Exiting due to invalid input.\n");
                break; // Exit loop on invalid input
            }
        } else {
            printf("Error reading input!");
            break; // Break on read error
        }
    }

    printf("Goodbye!\n");
    return 0;
}