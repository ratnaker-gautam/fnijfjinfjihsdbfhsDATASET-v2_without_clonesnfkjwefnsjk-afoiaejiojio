//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256
#define MAX_OUTPUT_LENGTH 256

// Function to remove special characters from input
void sanitize_input(const char *input, char *output) {
    int j = 0;
    for (int i = 0; input[i] != '\0' && i < MAX_INPUT_LENGTH; i++) {
        if (isalnum(input[i]) || isspace(input[i])) { 
            output[j++] = input[i];
        }
    }
    output[j] = '\0';  // Null terminate the output string
}

// Function to check for potential SQL injection patterns
int has_sql_injection(const char *input) {
    const char *sql_triggers[] = {
        "SELECT", "INSERT", "UPDATE", "DELETE", "--", "'",
        "\"", ";", "DROP", "UNION", NULL
    };

    for (int i = 0; sql_triggers[i] != NULL; i++) {
        if (strstr(input, sql_triggers[i]) != NULL) {
            return 1; // Potential SQL injection detected
        }
    }
    return 0; // No SQL injection patterns found
}

// Function to get user input safely
void get_user_input(char *input_buffer) {
    printf("Enter a command: ");
    if (fgets(input_buffer, MAX_INPUT_LENGTH, stdin) != NULL) {
        input_buffer[strcspn(input_buffer, "\n")] = 0; // Remove newline
    } else {
        fprintf(stderr, "Error reading input!\n");
        exit(EXIT_FAILURE);
    }
}

// Main function
int main() {
    char user_input[MAX_INPUT_LENGTH];
    char sanitized_output[MAX_OUTPUT_LENGTH];

    while (1) {
        get_user_input(user_input);

        if (strcmp(user_input, "exit") == 0) {
            printf("Exiting the program.\n");
            break;
        }

        // Step 1: Check for SQL Injection
        if (has_sql_injection(user_input)) {
            printf("Warning: Potential SQL injection detected!\n");
            continue;
        }

        // Step 2: Sanitize User Input
        sanitize_input(user_input, sanitized_output);
        
        // Step 3: Process the sanitized output
        printf("Sanitized Output: %s\n", sanitized_output);
        // Further processing can be done here

        // Provide feedback to the user
        printf("Input processed successfully. Enter another command or type 'exit' to quit.\n\n");
    }

    return 0;
}