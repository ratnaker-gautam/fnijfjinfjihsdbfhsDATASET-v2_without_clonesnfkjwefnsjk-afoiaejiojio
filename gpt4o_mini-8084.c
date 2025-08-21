//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define ALLOWED_CHARS "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-._~:/?#[email protected]!"

// Function declarations
void getInput(char *url);
void sanitizeURL(const char *url, char *sanitizedURL);
int isAllowedCharacter(char c);

int main() {
    char url[MAX_URL_LENGTH];
    char sanitizedURL[MAX_URL_LENGTH];

    // Get user input
    getInput(url);
    
    // Sanitize the URL
    sanitizeURL(url, sanitizedURL);

    // Display the sanitized URL
    printf("Sanitized URL: %s\n", sanitizedURL);

    return 0;
}

// Function to get input from the user
void getInput(char *url) {
    printf("Enter a URL: ");
    if (fgets(url, MAX_URL_LENGTH, stdin) != NULL) {
        // Remove newline character from the input
        url[strcspn(url, "\n")] = 0;
    }
}

// Function to sanitize the URL
void sanitizeURL(const char *url, char *sanitizedURL) {
    size_t len = strlen(url);
    size_t j = 0;

    // Traverse each character of the URL
    for (size_t i = 0; i < len && j < MAX_URL_LENGTH - 1; i++) {
        char c = url[i];
        // Check if the character is allowed
        if (isAllowedCharacter(c)) {
            sanitizedURL[j++] = c;
        } else {
            // Potentially log or handle unexpected characters
            printf("Removing invalid character: '%c'\n", c);
        }
    }
    sanitizedURL[j] = '\0'; // Null-terminate the sanitized string
}

// Function to check if a character is allowed in the URL
int isAllowedCharacter(char c) {
    // Check if character is among the allowed characters
    return (strchr(ALLOWED_CHARS, c) != NULL);
}