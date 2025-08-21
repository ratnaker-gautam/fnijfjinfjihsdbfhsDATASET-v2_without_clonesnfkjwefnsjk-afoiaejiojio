//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to sanitize user input
void sanitize_input(const char *input, char *output) {
    int j = 0; // Output index
    for (int i = 0; input[i] != '\0'; i++) {
        // Check if the character is alphanumeric or whitespace
        if (isalnum((unsigned char)input[i]) || isspace((unsigned char)input[i])) {
            output[j++] = input[i];
        }
    }
    output[j] = '\0'; // Null-terminate the sanitized string
}

// Function to get user input safely
void get_user_input(char *buffer, size_t size) {
    printf("Please enter your input: ");
    
    // Use fgets to read the input
    if (fgets(buffer, size, stdin) != NULL) {
        // Remove the newline character if it exists
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }
    }
}

// Function to log sanitized input to a file
void log_input(const char *sanitized_input) {
    FILE *file = fopen("sanitized_log.txt", "a");
    if (file != NULL) {
        fprintf(file, "Sanitized Input: %s\n", sanitized_input);
        fclose(file);
    } else {
        perror("Could not open log file");
    }
}

// Main function
int main() {
    const size_t BUFFER_SIZE = 256;
    char user_input[BUFFER_SIZE];
    char sanitized_output[BUFFER_SIZE];

    // Step 1: Get user input
    get_user_input(user_input, BUFFER_SIZE);

    // Step 2: Sanitize the input
    sanitize_input(user_input, sanitized_output);

    // Step 3: Display sanitized input
    printf("Sanitized Output: %s\n", sanitized_output);

    // Step 4: Log the sanitized input
    log_input(sanitized_output);

    return 0;
}