//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define ALLOWED_CHARACTERS "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-._~:/?#[]@!$&'()*+,;="

// Function to check if a character is allowed in a URL
int isAllowed(char c) {
    return strchr(ALLOWED_CHARACTERS, c) != NULL;
}

// Function to sanitize the input URL
void sanitizeURL(const char *input, char *output) {
    int j = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        // Check if the character is allowed
        if (isAllowed(input[i])) {
            output[j++] = input[i];
        } else {
            // If not allowed, encode it as a percent-encoded value
            j += sprintf(output + j, "%%%02X", (unsigned char)input[i]);
        }
    }
    output[j] = '\0'; // Null-terminate the sanitized URL
}

// Function to print the sanitized URL creatively
void printSanitizedURL(const char *inputURL) {
    char sanitizedURL[MAX_URL_LENGTH];
    sanitizeURL(inputURL, sanitizedURL);
    
    printf("🌐 Original URL: %s\n", inputURL);
    printf("✅ Sanitized URL: %s\n", sanitizedURL);
}

int main() {
    char inputURL[MAX_URL_LENGTH];

    printf("Welcome to the URL Sanitizer! ✨\n");
    printf("Please enter a URL to sanitize: ");
    
    if (fgets(inputURL, MAX_URL_LENGTH, stdin) == NULL) {
        fprintf(stderr, "Error reading input URL.\n");
        return EXIT_FAILURE;
    }
    
    // Remove newline character from fgets
    inputURL[strcspn(inputURL, "\n")] = '\0';

    // Perform sanitation with a touch of creativity
    printSanitizedURL(inputURL);

    printf("🔒 Your URL has been sanitized with love! 🥰\n");

    return EXIT_SUCCESS;
}