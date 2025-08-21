//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define VALID_CHARS "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-._~:/?#[]@!$&'()*+,;="

void sanitize_url(const char *input_url, char *sanitized_url) {
    int j = 0; // Index for the sanitized URL
    for (int i = 0; input_url[i] != '\0' && j < MAX_URL_LENGTH - 1; i++) {
        if (strchr(VALID_CHARS, input_url[i]) || input_url[i] == '%') {
            if (input_url[i] == '%') {
                // Check for valid hex encoding
                if (isxdigit(input_url[i + 1]) && isxdigit(input_url[i + 2])) {
                    sanitized_url[j++] = input_url[i++];
                    sanitized_url[j++] = input_url[i++];
                    sanitized_url[j++] = input_url[i++];
                } else {
                    fprintf(stderr, "Invalid percent encoding in URL: %s\n", input_url);
                    exit(EXIT_FAILURE);
                }
            } else {
                sanitized_url[j++] = input_url[i];
            }
        } else {
            fprintf(stderr, "Invalid character encountered: %c in URL: %s\n", input_url[i], input_url);
            exit(EXIT_FAILURE);
        }
    }
    sanitized_url[j] = '\0'; // Null terminate the sanitized URL
}

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    printf("Enter a URL to sanitize (max %d characters):\n", MAX_URL_LENGTH - 1);
    if (fgets(input_url, sizeof(input_url), stdin) == NULL) {
        fprintf(stderr, "Error reading URL input.\n");
        exit(EXIT_FAILURE);
    }

    // Remove newline character if present
    input_url[strcspn(input_url, "\n")] = 0;

    printf("Sanitizing the URL: %s\n", input_url);
    
    sanitize_url(input_url, sanitized_url);
    
    printf("Sanitized URL: %s\n", sanitized_url);
    
    // Further processing can be done here...
    
    return 0;
}