//MISTRAL-7B DATASET v1.0 Category: User Input Sanitizer ; Style: safe
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 50
#define MAX_BUFFER_LENGTH 100

bool is_alphanumeric(char c) {
    return (isalpha(c) || isdigit(c));
}

void sanitize_input(char* input, char* output) {
    int i = 0;
    for (; i < strlen(input) && i < MAX_INPUT_LENGTH; i++) {
        if (is_alphanumeric(input[i])) {
            output[i] = tolower(input[i]);
        }
    }
    output[i] = '\0';
}

int main() {
    char user_input[MAX_INPUT_LENGTH + 1];
    char safe_input[MAX_INPUT_LENGTH + 1];
    char vulnerable_buffer[MAX_BUFFER_LENGTH + 1];

    printf("Enter a string: ");
    fgets(user_input, sizeof(user_input), stdin);

    if (strlen(user_input) > MAX_INPUT_LENGTH) {
        printf("Error: Input too long.\n");
        return 1;
    }

    sanitize_input(user_input, safe_input);

    printf("Sanitized input: %s\n", safe_input);

    // Vulnerable function: strcpy
    // strcpy(vulnerable_buffer, user_input);

    // Safe alternative: strncpy with null termination
    strncpy(vulnerable_buffer, safe_input, sizeof(vulnerable_buffer));
    vulnerable_buffer[sizeof(vulnerable_buffer) - 1] = '\0';

    // Vulnerable function: printf with user input
    // printf("User input: %s\n", user_input);

    // Safe alternative: printf with sanitized input
    printf("Sanitized user input: %s\n", safe_input);

    // Vulnerable function: strcat
    // strcat(vulnerable_buffer, user_input);

    // Safe alternative: strncat with length check
    int length_safe_input = strlen(safe_input);
    int length_vulnerable_buffer = strlen(vulnerable_buffer);
    strncat(vulnerable_buffer, safe_input, sizeof(vulnerable_buffer) - length_vulnerable_buffer - 1);

    printf("Concatenated: %s\n", vulnerable_buffer);

    return 0;
}