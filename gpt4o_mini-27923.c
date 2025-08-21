//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: lively
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Function to check if the character is safe for a URL.
int is_safe_char(char c) {
    return (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' || c == ':' || c == '/' || c == '?' || c == '&' || c == '=');
}

// Function to sanitize the URL.
void sanitize_url(const char *input, char *output) {
    int j = 0; // output index
    int input_length = strlen(input);

    // Sanitize the input URL character by character.
    for (int i = 0; i < input_length && j < MAX_URL_LENGTH - 1; i++) {
        char current_char = input[i];
        
        if (is_safe_char(current_char)) {
            output[j++] = current_char; // Safe character, add it to output
        } else if (current_char == ' ') {
            output[j++] = '%'; // Convert space into URL encoded format
            output[j++] = '2';
            output[j++] = '0';
        } else {
            // URL encoding for other unsafe characters
            snprintf(output + j, MAX_URL_LENGTH - j, "%%%02X", current_char); // Convert to hex
            j += 3; // Move index forward by 3 since we added 3 characters
        }
    }
    output[j] = '\0'; // Null-terminate the output string
}

// Function to display the sanitized URL.
void display_sanitized_url(const char *original, const char *sanitized) {
    printf("\n---URL Sanitizer---\n");
    printf("Original URL: %s\n", original);
    printf("Sanitized URL: %s\n", sanitized);
    printf("--------------------\n");
}

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    printf("Welcome to the Incredible URL Sanitizer!\n");
    printf("Please enter a URL to sanitize (max length %d characters): \n", MAX_URL_LENGTH);
    
    // Read URL from user input.
    fgets(input_url, MAX_URL_LENGTH, stdin);
    
    // Remove the newline character if it's present.
    size_t len = strlen(input_url);
    if (len > 0 && input_url[len - 1] == '\n') {
        input_url[len - 1] = '\0';
    }

    // Perform URL sanitization.
    sanitize_url(input_url, sanitized_url);
    
    // Display the results.
    display_sanitized_url(input_url, sanitized_url);

    printf("Thank you for using the Incredible URL Sanitizer! You rock!\n");
    return 0;
}