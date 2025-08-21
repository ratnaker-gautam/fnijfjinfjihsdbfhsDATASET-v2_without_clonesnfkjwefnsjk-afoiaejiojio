//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define ALLOWED_CHARS "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-._~:/?#[]@!$&'()*+,;="

// Function to check if a character is an allowed character
int is_allowed_char(char c) {
    return strchr(ALLOWED_CHARS, c) != NULL;
}

// Function to sanitize the URL
void sanitize_url(const char *url, char *sanitized_url) {
    size_t len = strlen(url);
    size_t sanitized_index = 0;

    for (size_t i = 0; i < len; i++) {
        if (is_allowed_char(url[i])) {
            sanitized_url[sanitized_index++] = url[i];
        } else {
            // Encode the character if it's not allowed
            sanitized_index += sprintf(sanitized_url + sanitized_index, "%%%02X", (unsigned char)url[i]);
        }
    }

    // Null-terminate the sanitized URL
    sanitized_url[sanitized_index] = '\0';
}

// Function to validate if the URL is syntactically correct
int validate_url(const char *url) {
    // Simple checks can be implemented (length, scheme existence)
    if (strlen(url) == 0 || strlen(url) >= MAX_URL_LENGTH) {
        return 0; // Invalid URL length
    }
    
    // Check if the URL starts with a valid scheme (http, https, etc.)
    if (strncmp(url, "http://", 7) != 0 && strncmp(url, "https://", 8) != 0) {
        return 0; // Invalid protocol
    }
    
    return 1; // URL is valid
}

int main() {
    char url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH * 3]; // In case of encodings, it can grow

    printf("Enter a URL to sanitize: ");
    fgets(url, sizeof(url), stdin);
    
    // Remove newline character if present
    url[strcspn(url, "\n")] = 0;

    // Validate URL
    if (!validate_url(url)) {
        printf("Invalid URL provided.\n");
        return 1;
    }

    // Sanitize the URL
    sanitize_url(url, sanitized_url);
    
    // Output the sanitized URL
    printf("Sanitized URL: %s\n", sanitized_url);
    
    return 0;
}