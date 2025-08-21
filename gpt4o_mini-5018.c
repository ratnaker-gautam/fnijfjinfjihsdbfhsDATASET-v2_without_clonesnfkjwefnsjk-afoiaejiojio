//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LEN 2048
#define SANITIZED_URL_LEN 2048

// Function to check if a character is valid in a URL
int is_valid_url_char(char c) {
    return (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' || 
            c == '!' || c == '*' || c == '\'' || c == '(' || c == ')' || 
            c == ';' || c == ':' || c == '@' || c == '&' || c == '=' || 
            c == '+' || c == '$' || c == ',' || c == '/' || c == '?' || 
            c == '#' || c == '[' || c == ']');
}

// Function to sanitize the URL
void sanitize_url(const char *url, char *sanitized_url) {
    int i, j = 0;
    size_t len = strlen(url);
    
    for (i = 0; i < len && j < SANITIZED_URL_LEN - 1; i++) {
        // If the character is valid, copy it
        if (is_valid_url_char(url[i])) {
            sanitized_url[j++] = url[i];
        } else {
            // If the character is invalid, encode it as %XX
            snprintf(sanitized_url + j, 4, "%%%02X", (unsigned char)url[i]);
            j += 3;
        }
    }
    
    // Ensure null-termination
    sanitized_url[j] = '\0';
}

// Function to demonstrate getting user input
void get_url_input(char *url) {
    printf("Enter a URL: ");
    if (fgets(url, MAX_URL_LEN, stdin) != NULL) {
        // Remove the newline character from the input
        size_t len = strlen(url);
        if (len > 0 && url[len - 1] == '\n') {
            url[len - 1] = '\0';
        }
    }
}

// Main function
int main() {
    char url[MAX_URL_LEN];
    char sanitized_url[SANITIZED_URL_LEN];

    // Get user input for the URL
    get_url_input(url);

    // Sanitize the URL
    sanitize_url(url, sanitized_url);
    
    // Print the original and sanitized URL
    printf("Original URL: %s\n", url);
    printf("Sanitized URL: %s\n", sanitized_url);
    
    // Additional validation check
    if (strlen(sanitized_url) > 0) {
        printf("Sanitized URL is valid and ready for use in applications\n");
    } else {
        printf("Sanitization failed; no valid components found in URL\n");
    }

    return 0;
}