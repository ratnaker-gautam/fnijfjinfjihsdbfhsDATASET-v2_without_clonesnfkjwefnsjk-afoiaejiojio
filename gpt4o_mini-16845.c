//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define ALLOWED_CHARS "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-._~:/?#@[\\]@!$&'()*+,;="

int is_allowed_character(char c) {
    return strchr(ALLOWED_CHARS, c) != NULL;
}

int is_valid_url(const char* url) {
    // Check for NULL
    if (url == NULL) {
        fprintf(stderr, "URL is NULL.\n");
        return 0;
    }

    size_t length = strlen(url);
    if (length == 0 || length > MAX_URL_LENGTH) {
        fprintf(stderr, "URL length exceeds limits or is empty.\n");
        return 0;
    }

    // Validate each character in the URL
    for (size_t i = 0; i < length; i++) {
        if (!is_allowed_character(url[i])) {
            fprintf(stderr, "Invalid character detected in URL: %c\n", url[i]);
            return 0;
        }
    }

    // Simple check: Ensure the URL starts with http:// or https://
    if (strncmp(url, "http://", 7) != 0 && strncmp(url, "https://", 8) != 0) {
        fprintf(stderr, "URL must start with http:// or https://\n");
        return 0;
    }

    return 1; // URL is valid
}

void sanitize_url(const char* url, char* sanitized_url) {
    size_t j = 0;
    size_t length = strlen(url);

    for (size_t i = 0; i < length && j < MAX_URL_LENGTH - 1; i++) {
        if (is_allowed_character(url[i])) {
            sanitized_url[j++] = url[i]; // Copy allowed characters
        } else {
            // Encode all other characters to percent-encoding
            snprintf(&sanitized_url[j], MAX_URL_LENGTH - j, "%%%02X", (unsigned char)url[i]);
            j += 3; // Percent encoding takes 3 characters
        }
    }
    sanitized_url[j] = '\0'; // Null-terminate the string
}

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH * 3]; // Assuming worst-case for percent-encoding

    printf("Enter a URL to sanitize: ");
    if (fgets(input_url, sizeof(input_url), stdin) == NULL) {
        fprintf(stderr, "Error reading input.\n");
        return 1;
    }

    // Remove the newline character from fgets
    input_url[strcspn(input_url, "\n")] = 0;

    // Validate the URL
    if (!is_valid_url(input_url)) {
        fprintf(stderr, "Provided URL is invalid. Exiting!\n");
        return 1;
    }

    // Sanitize the URL
    sanitize_url(input_url, sanitized_url);
    
    // Output the results
    printf("Original URL: %s\n", input_url);
    printf("Sanitized URL: %s\n", sanitized_url);

    return 0;
}