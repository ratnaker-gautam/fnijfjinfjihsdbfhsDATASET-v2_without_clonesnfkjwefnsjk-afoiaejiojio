//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define ALLOWED_CHARS "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-._~:/?#[]@!$&'()*+,;="

// Function to check if a character is allowed in a URL
int isAllowedChar(char c) {
    return strchr(ALLOWED_CHARS, c) != NULL || (c >= 128 && c <= 255); // Allow UTF-8 characters
}

// Function to encode a character to percent-encoding
void percentEncode(char c, char *output, int *pos) {
    sprintf(output + (*pos), "%%%02X", (unsigned char)c);
    *pos += 3; // Move the position forward by 3 for "%XX"
}

// Function to sanitize URL
void sanitizeURL(const char *input, char *output) {
    int pos = 0;

    for (int i = 0; input[i] != '\0'; i++) {
        char currentChar = input[i];

        if (isAllowedChar(currentChar)) {
            output[pos++] = currentChar; // Add allowed character to output
        } else {
            // Encode disallowed character
            percentEncode(currentChar, output, &pos);
        }
    }
    output[pos] = '\0'; // Null-terminate the output string
}

// Main function to demonstrate URL sanitization
int main() {
    char inputURL[MAX_URL_LENGTH];
    char sanitizedURL[MAX_URL_LENGTH];

    printf("Welcome to the URL Sanitizer!\n");
    printf("Please enter a URL to sanitize: ");
    
    // Get user input
    fgets(inputURL, MAX_URL_LENGTH, stdin);
    inputURL[strcspn(inputURL, "\n")] = 0; // Remove trailing newline

    sanitizeURL(inputURL, sanitizedURL); // Sanitize the entered URL

    printf("Original URL: %s\n", inputURL);
    printf("Sanitized URL: %s\n", sanitizedURL);

    return 0;
}