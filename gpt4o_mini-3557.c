//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Function declarations
void sanitize_url(const char *url, char *sanitized_url);
int is_valid_char(char c);

// Main program
int main() {
    char url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    printf("Welcome to the C URL Sanitizer!\n");
    printf("Please enter a URL to sanitize:\n");
    
    // Reading input URL
    if (fgets(url, sizeof(url), stdin) == NULL) {
        fprintf(stderr, "Error reading URL. Please try again.\n");
        return 1;
    }
    
    // Remove new line character from the input
    size_t len = strlen(url);
    if (len > 0 && url[len - 1] == '\n') {
        url[len - 1] = '\0';
    }

    // Sanitize the provided URL
    sanitize_url(url, sanitized_url);

    // Display results
    printf("Original URL: %s\n", url);
    printf("Sanitized URL: %s\n", sanitized_url);
    
    return 0;
}

// Function to sanitize the URL
void sanitize_url(const char *url, char *sanitized_url) {
    size_t j = 0;

    for (size_t i = 0; url[i] != '\0' && j < MAX_URL_LENGTH - 1; i++) {
        char c = url[i];
        
        // Check and copy valid characters
        if (is_valid_char(c)) {
            sanitized_url[j++] = c;
        } else {
            // Instead of copying invalid characters, replace them with an underscore
            sanitized_url[j++] = '_';
        }
    }

    sanitized_url[j] = '\0'; // Null-terminate the sanitized URL
}

// Function to determine if a character is valid in a URL
int is_valid_char(char c) {
    // Valid URL characters as per RFC 3986 
    return (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' || 
            // Reserved characters
            c == '!' || c == '*' || c == '\'' || c == '(' || c == ')' || 
            c == ';' || c == ':' || c == '@' || c == '&' || c == '=' || 
            c == '+' || c == '$' || c == ',' || c == '/' || c == '?' || 
            c == '#' || c == '[' || c == ']' || c == '%');
}

// Function to convert special characters to their percent-encoded representation
void percent_encode(char c, char *output) {
    sprintf(output, "%%%02X", (unsigned char)c);
}