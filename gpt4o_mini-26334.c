//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define ALLOWED_CHARS "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-._~:/?#[]@!$&'()*+,;="

int isAllowedChar(char ch) {
    return strchr(ALLOWED_CHARS, ch) != NULL || ch == '%';
}

void sanitizeUrl(const char* inputUrl, char* sanitizedUrl) {
    int j = 0;
    int length = strlen(inputUrl);
    
    for (int i = 0; i < length; i++) {
        char ch = inputUrl[i];
        
        if (isAllowedChar(ch)) {
            sanitizedUrl[j++] = ch;
        } else if (ch == ' ') {
            sanitizedUrl[j++] = '%';
            sanitizedUrl[j++] = '2';
            sanitizedUrl[j++] = '0'; // Convert space to "%20"
        } else {
            // Skip any other disallowed characters
            printf("Warning: Skipped character '%c' in the URL\n", ch);
        }
    }
    
    sanitizedUrl[j] = '\0'; // Null-terminate the sanitized URL
}

int main() {
    char inputUrl[MAX_URL_LENGTH];
    char sanitizedUrl[MAX_URL_LENGTH];

    printf("URL Sanitizer. Enter a URL (type 'exit' to quit):\n");

    while (1) {
        printf("Input URL: ");
        if (fgets(inputUrl, sizeof(inputUrl), stdin) == NULL) {
            break; // End of input
        }

        // Remove trailing newline character
        size_t len = strlen(inputUrl);
        if (len > 0 && inputUrl[len - 1] == '\n') {
            inputUrl[len - 1] = '\0';
        }

        // Check for exit command
        if (strcmp(inputUrl, "exit") == 0) {
            break;
        }

        // Sanitize URL
        sanitizeUrl(inputUrl, sanitizedUrl);
        printf("Sanitized URL: %s\n", sanitizedUrl);
    }

    printf("Exiting URL Sanitizer. Goodbye!\n");
    return 0;
}