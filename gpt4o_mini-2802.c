//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256

void sanitize_input(char *input);
int is_invalid_char(char ch);

int main() {
    char user_input[MAX_INPUT_SIZE];

    printf("Welcome to the Input Sanitizer!\n");
    printf("Please enter a string (max length %d):\n", MAX_INPUT_SIZE - 1);
    
    if (fgets(user_input, sizeof(user_input), stdin) != NULL) {
        // Remove newline character if present
        user_input[strcspn(user_input, "\n")] = '\0';
        
        sanitize_input(user_input);
        
        printf("Sanitized input: %s\n", user_input);
    } else {
        printf("Error reading input.\n");
    }

    return 0;
}

void sanitize_input(char *input) {
    char sanitized[MAX_INPUT_SIZE] = {0};
    int index = 0;
    
    for (int i = 0; input[i] != '\0' && index < MAX_INPUT_SIZE - 1; i++) {
        if (!is_invalid_char(input[i])) {
            sanitized[index++] = input[i];
        }
    }
    
    sanitized[index] = '\0'; // Null-terminate the sanitized string
    strcpy(input, sanitized); // Copy sanitized string back to input
}

int is_invalid_char(char ch) {
    // Define what characters you want to consider invalid
    if (isspace(ch) || !isprint(ch)) {
        return 1; // invalid character
    }
    return 0; // valid character
}