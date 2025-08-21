//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Function to check if a character is a valid URL character
int is_valid_url_char(char c) {
    // Valid characters include alphanumeric characters and some special characters
    return (isalnum(c) || c == '-' || c == '.' || c == '_' || c == '~' || 
            c == ':' || c == '/' || c == '?' || c == '#' || c == '[' || 
            c == ']' || c == '@' || c == '!' || c == '$' || c == '&' || 
            c == '\'' || c == '(' || c == ')' || c == '*' || c == '+' || 
            c == ',' || c == ';' || c == '=');
}

// Function to sanitize the URL
void sanitize_url(const char *url, char *sanitized_url) {
    int i, j = 0;
    // Loop through each character in the URL
    for (i = 0; i < strlen(url); i++) {
        if (is_valid_url_char(url[i])) {
            sanitized_url[j++] = url[i];
        } else {
            // Replace invalid characters with an underscore
            sanitized_url[j++] = '_';
        }
    }
    sanitized_url[j] = '\0'; // Null-terminate the sanitized URL
}

int main() {
    char url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    // Prompt the user for a URL
    printf("Enter a URL to sanitize: ");
    if (fgets(url, MAX_URL_LENGTH, stdin) != NULL) {
        // Remove newline character from the input
        url[strcspn(url, "\n")] = 0;
        // Call the sanitation function
        sanitize_url(url, sanitized_url);
        // Print the result
        printf("Sanitized URL: %s\n", sanitized_url);
    } else {
        printf("Error reading the URL.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}