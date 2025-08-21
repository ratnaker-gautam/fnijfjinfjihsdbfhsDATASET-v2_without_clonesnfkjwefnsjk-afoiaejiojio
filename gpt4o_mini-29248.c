//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: interoperable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define ALLOWED_CHARS "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-._~:/?#[]@!$&'()*+,;="

int is_allowed_char(char c) {
    return strchr(ALLOWED_CHARS, c) != NULL;
}

void sanitize_url(const char *url, char *sanitized_url) {
    size_t len = strlen(url);
    
    if (len > MAX_URL_LENGTH) {
        fprintf(stderr, "Error: URL exceeds maximum allowed length of %d characters.\n", MAX_URL_LENGTH);
        exit(EXIT_FAILURE);
    }

    char *ptr = sanitized_url;

    // URL Sanitization process
    for (size_t i = 0; i < len; i++) {
        char c = url[i];
        // Check if character is allowed
        if (is_allowed_char(c)) {
            *ptr++ = c;
        } else {
            // Convert to hex encoding for disallowed characters
            ptr += sprintf(ptr, "%%%02X", (unsigned char)c);
        }
    }
    *ptr = '\0'; // Null-terminate the sanitized URL
}

int main() {
    char url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH * 3]; // Increased buffer size for encoded characters
    
    printf("Enter a URL to sanitize: ");
    fgets(url, sizeof(url), stdin);
    url[strcspn(url, "\n")] = 0; // Remove trailing newline

    sanitize_url(url, sanitized_url);
    
    printf("Sanitized URL: %s\n", sanitized_url);
    
    return 0;
}