//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 100
#define MAX_SANITIZED_LENGTH 200

// Function declarations
void sanitize_input(const char *input, char *sanitized_output);
void display_menu();
void gather_input(char *user_input);
void process_input(const char *input);

int main() {
    char user_input[MAX_INPUT_LENGTH];
    
    while (1) {
        display_menu();
        gather_input(user_input);
        process_input(user_input);
    }

    return 0;
}

void sanitize_input(const char *input, char *sanitized_output) {
    int i, j = 0;
    int length = strlen(input);
    
    for (i = 0; i < length && j < MAX_SANITIZED_LENGTH - 1; i++) {
        char current_char = input[i];
        
        // Disallow certain characters
        if (isalnum(current_char) || isspace(current_char)) {
            sanitized_output[j++] = current_char;
        } else if (current_char == '<') { // Prevent XSS attacks
            sanitized_output[j++] = '&';
            sanitized_output[j++] = 'l';
            sanitized_output[j++] = 't';
            sanitized_output[j++] = ';';
        } else if (current_char == '>') {
            sanitized_output[j++] = '&';
            sanitized_output[j++] = 'g';
            sanitized_output[j++] = 't';
            sanitized_output[j++] = ';';
        } else if (current_char == '&') {
            sanitized_output[j++] = '&';
            sanitized_output[j++] = 'a';
            sanitized_output[j++] = 'm';
            sanitized_output[j++] = 'p';
            sanitized_output[j++] = ';';
        } else if (current_char == '\'') {
            sanitized_output[j++] = '&';
            sanitized_output[j++] = 'a';
            sanitized_output[j++] = 'p';
            sanitized_output[j++] = 'o';
            sanitized_output[j++] = 's';
            sanitized_output[j++] = ';';
        } else if (current_char == '\"') {
            sanitized_output[j++] = '&';
            sanitized_output[j++] = 'q';
            sanitized_output[j++] = 'u';
            sanitized_output[j++] = 'o';
            sanitized_output[j++] = 't';
            sanitized_output[j++] = ';';
        }
    }
    
    sanitized_output[j] = '\0'; // Null-terminate the sanitized output
}

void display_menu() {
    printf("\n--- User Input Sanitizer ---\n");
    printf("1. Enter Input\n");
    printf("2. Quit\n");
    printf("Choose an option: ");
}

void gather_input(char *user_input) {
    printf("Enter your input (max %d characters): ", MAX_INPUT_LENGTH);
    fgets(user_input, MAX_INPUT_LENGTH, stdin);
    
    // Remove newline character from fgets
    size_t len = strlen(user_input);
    if (len > 0 && user_input[len - 1] == '\n') {
        user_input[len - 1] = '\0';
    }
}

void process_input(const char *input) {
    if (strcmp(input, "2") == 0) {
        printf("Exiting the program. Goodbye!\n");
        exit(0);
    }

    char sanitized_output[MAX_SANITIZED_LENGTH];
    sanitize_input(input, sanitized_output);
    
    // Display the sanitized output
    printf("Sanitized Output: %s\n", sanitized_output);
}