//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define ALLOWED_CHARS "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-._~:/?#[]@!$&'()*+,;=%"

void sanitizeUrl(const char *inputUrl, char *outputUrl) {
    int j = 0;
    for (int i = 0; inputUrl[i] != '\0'; i++) {
        if (strchr(ALLOWED_CHARS, inputUrl[i]) != NULL) {
            outputUrl[j++] = inputUrl[i];
        } else if (inputUrl[i] == ' ') {
            // Replace spaces with '%20'
            outputUrl[j++] = '%';
            outputUrl[j++] = '2';
            outputUrl[j++] = '0';
        } else {
            // For characters not allowed, print a warning and skip them
            printf("Warning: Skipping illegal character '%c' in URL\n", inputUrl[i]);
        }
    }
    outputUrl[j] = '\0'; // Null-terminate the sanitized URL
}

int main() {
    char inputUrl[MAX_URL_LENGTH];
    char sanitizedUrl[MAX_URL_LENGTH];

    printf("🌐 Welcome to the URL Sanitizer! 🌐\n");
    printf("Enter a URL to sanitize (max length %d):\n", MAX_URL_LENGTH - 1);

    // Get input URL from the user
    if (fgets(inputUrl, sizeof(inputUrl), stdin) != NULL) {
        // Remove the newline character if it exists
        size_t len = strlen(inputUrl);
        if (len > 0 && inputUrl[len - 1] == '\n') {
            inputUrl[len - 1] = '\0';
        }

        // Sanitize the user URL
        sanitizeUrl(inputUrl, sanitizedUrl);

        // Show the sanitized URL
        printf("✨ Sanitized URL: %s\n", sanitizedUrl);
    } else {
        printf("🤖 Error: Failed to read input!\n");
    }

    printf("Thank you for using the URL Sanitizer! Goodbye! 👋\n");
    return 0;
}