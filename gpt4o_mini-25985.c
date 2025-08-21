//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Function to check if a character is a valid URL character
int is_valid_url_char(char c) {
    // Allow specific characters in a URL
    return (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '/' || c == ':' || c == '?' || 
            c == '&' || c == '=' || c == '#' || c == '~');
}

// Function to sanitize the URL
void sanitize_url(const char *input_url, char *sanitized_url) {
    int j = 0; // Index for sanitized_url
    for (int i = 0; input_url[i] != '\0' && i < MAX_URL_LENGTH; i++) {
        // Only copy valid characters
        if (is_valid_url_char(input_url[i])) {
            sanitized_url[j++] = input_url[i];
        }
    }
    // Null-terminate the sanitized URL
    sanitized_url[j] = '\0';
}

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    // Prompt the user for a URL
    printf("Enter a URL to sanitize (max length %d):\n", MAX_URL_LENGTH - 1);
    fgets(input_url, MAX_URL_LENGTH, stdin);
    
    // Remove newline character from input
    input_url[strcspn(input_url, "\n")] = '\0';

    // Sanitize the URL
    sanitize_url(input_url, sanitized_url);
    
    // Print the sanitized URL
    printf("Sanitized URL: %s\n", sanitized_url);

    // Check if the sanitized URL is empty
    if (sanitized_url[0] == '\0') {
        printf("Error: The sanitized URL is empty. Please enter a valid URL next time.\n");
    } else {
        printf("Sanitization completed successfully!\n");
    }

    return 0;
}