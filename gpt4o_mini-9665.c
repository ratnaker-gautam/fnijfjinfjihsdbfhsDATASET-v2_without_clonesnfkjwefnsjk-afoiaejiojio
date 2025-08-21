//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256

// Function to remove leading and trailing whitespaces.
char* trim_whitespace(char* str) {
    char *end;

    while (isspace((unsigned char)*str)) str++;
    
    if (*str == 0)  // All spaces?
        return str;

    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;

    *(end + 1) = '\0';

    return str;
}

// Function to sanitize input - removing special characters.
void sanitize_input(char* input) {
    char sanitized[MAX_INPUT_SIZE] = {0};
    int j = 0;

    for (int i = 0; input[i] != '\0' && i < MAX_INPUT_SIZE; i++) {
        if (isalnum(input[i]) || isspace(input[i])) {
            sanitized[j++] = input[i];
        }
    }
    sanitized[j] = '\0';
    
    strcpy(input, sanitized);
}

// Function to get user input and sanitize it.
void get_user_input(char* prompt, char* buffer) {
    printf("%s", prompt);
    if (fgets(buffer, MAX_INPUT_SIZE, stdin) == NULL) {
        fprintf(stderr, "Error reading input.\n");
        exit(EXIT_FAILURE);
    }
    
    // Remove the newline character
    buffer[strcspn(buffer, "\n")] = 0;

    // Sanitize the input
    sanitize_input(buffer);
}

int main() {
    char user_input[MAX_INPUT_SIZE];

    printf("Welcome to the User Input Sanitizer Program!\n");
    printf("This program will ask for a string input, sanitize it, and display the results.\n\n");

    // Loop to continuously ask for user inputs until they choose to quit
    while (1) {
        get_user_input("Enter a string (or type 'exit' to quit): ", user_input);

        // Check for exit condition
        if (strcmp(user_input, "exit") == 0) {
            printf("Exiting the program. Goodbye!\n");
            break;
        }

        // Trim any leading or trailing whitespace
        char* trimmed_input = trim_whitespace(user_input);
        
        // Display the sanitized and trimmed input
        printf("Sanitized and trimmed input: '%s'\n\n", trimmed_input);
    }

    return 0;
}