//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Function to check if a character is valid in a URL
int is_valid_url_char(char ch) {
    // RFC 3986 character set for URI
    return (isalnum(ch) || strchr("-._~:/?#[]@!$&'()*+,;=", ch) != NULL);
}

// Function to sanitize a URL by removing invalid characters
void sanitize_url(const char *url, char *sanitized_url) {
    int j = 0;

    for (int i = 0; url[i] != '\0' && j < MAX_URL_LENGTH - 1; i++) {
        char ch = url[i];
        if (is_valid_url_char(ch)) {
            sanitized_url[j++] = ch;
        } else {
            sanitized_url[j++] = ' '; // Replace invalid chars with space
        }
    }
    sanitized_url[j] = '\0'; // Null-terminate the sanitized string
}

// Function to validate the structure of the URL
int validate_url(const char *url) {
    // Basic checks: must start with a scheme (http or https)
    if (strncmp(url, "http://", 7) != 0 && strncmp(url, "https://", 8) != 0) {
        return 0; // Invalid URL: must start with http:// or https://
    }
    return 1; // Valid URL
}

// Main function to drive the program
int main() {
    char url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    printf("Enter a URL to sanitize: ");
    if (fgets(url, MAX_URL_LENGTH, stdin) == NULL) {
        fprintf(stderr, "Error reading input\n");
        return EXIT_FAILURE;
    }

    // Remove newline character from fgets
    url[strcspn(url, "\n")] = 0;

    printf("Original URL: %s\n", url);

    // Sanitize the URL
    sanitize_url(url, sanitized_url);
    printf("Sanitized URL: %s\n", sanitized_url);

    // Validate the URL
    if (validate_url(url)) {
        printf("The URL is valid.\n");
    } else {
        printf("The URL is invalid. Please use a valid URL starting with http:// or https://\n");
    }

    return EXIT_SUCCESS;
}