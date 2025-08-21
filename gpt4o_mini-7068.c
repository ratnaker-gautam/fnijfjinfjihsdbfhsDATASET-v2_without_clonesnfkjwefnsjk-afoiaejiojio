//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define SAFE_CHARACTERS "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-._~:/?#[]@!$&'()*+,;="

// Function to check if a character is a safe URL character
int is_safe_char(char c) {
    return strchr(SAFE_CHARACTERS, c) != NULL;
}

// Function to encode unsafe characters in URLs
void encode_url(const char *url, char *sanitized_url) {
    int j = 0;
    for (int i = 0; url[i] != '\0'; i++) {
        if (is_safe_char(url[i])) {
            sanitized_url[j++] = url[i];
        } else {
            // Encode unsafe character as %XX
            j += sprintf(&sanitized_url[j], "%%%02X", (unsigned char)url[i]);
        }
    }
    sanitized_url[j] = '\0'; // Null-terminate the sanitized URL
}

// Function to take user input
void get_input(char *url) {
    printf("Enter a URL to sanitize: ");
    if (fgets(url, MAX_URL_LENGTH, stdin) != NULL) {
        // Remove the newline character if present
        url[strcspn(url, "\n")] = 0;
    }
}

// Function to print the sanitized URL
void print_sanitized_url(const char *sanitized_url) {
    printf("Sanitized URL: %s\n", sanitized_url);
}

// Main function to coordinate the sanitization
int main() {
    char original_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH * 3]; // Worst case scenario

    get_input(original_url);
    encode_url(original_url, sanitized_url);
    print_sanitized_url(sanitized_url);

    return 0;
}