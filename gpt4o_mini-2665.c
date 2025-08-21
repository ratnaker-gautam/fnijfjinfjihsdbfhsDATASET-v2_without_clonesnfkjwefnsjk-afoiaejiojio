//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 2048

// Function to sanitize the URL by removing unwanted characters
void sanitize_url(const char *input, char *output) {
    const char *allowed_chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_.~:/?#[]@!$&'()*+,;=";
    char *output_ptr = output;

    while (*input) {
        if (strchr(allowed_chars, *input) != NULL) {
            *output_ptr++ = *input;
        }
        input++;
    }
    *output_ptr = '\0'; // Null-terminate the sanitized string
}

// Function to display the URL before and after sanitization
void display_sanitization(const char *url) {
    char sanitized[MAX_LEN];

    sanitize_url(url, sanitized);

    printf("Original URL: %s\n", url);
    printf("Sanitized URL: %s\n", sanitized);
}

// Function to read a URL from the user
void read_url(char *url) {
    printf("Enter a URL (Max %d characters): ", MAX_LEN - 1);
    if (fgets(url, MAX_LEN, stdin) != NULL) {
        // Remove newline character if present
        size_t len = strlen(url);
        if (len > 0 && url[len - 1] == '\n') {
            url[len - 1] = '\0';
        }
    }
}

// Main function
int main() {
    char url[MAX_LEN];

    printf("=== URL Sanitizer ===\n");
    read_url(url);
    display_sanitization(url);

    return 0;
}