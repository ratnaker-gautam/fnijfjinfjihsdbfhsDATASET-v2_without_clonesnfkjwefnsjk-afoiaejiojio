//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define ALLOWED_CHARS "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-._~:/?#[]@!$&'()*+,;="

// Function to check if a character is allowed in the URL
int is_allowed_char(char ch) {
    return strchr(ALLOWED_CHARS, ch) != NULL;
}

// Function to sanitize a URL
void sanitize_url(const char *input_url, char *sanitized_url) {
    size_t len = strlen(input_url);
    size_t sanitized_index = 0;

    for (size_t i = 0; i < len; i++) {
        char ch = input_url[i];

        // If the character is allowed, keep it
        if (is_allowed_char(ch)) {
            sanitized_url[sanitized_index++] = ch;
        } else {
            // If the character is not allowed, replace it with the percent-encoded format
            sanitized_index += sprintf(&sanitized_url[sanitized_index], "%%%02X", (unsigned char)ch);
        }
    }

    sanitized_url[sanitized_index] = '\0'; // Null-terminate the sanitized URL
}

// Function to display the result
void display_result(const char *input_url, const char *sanitized_url) {
    printf("Original URL: %s\n", input_url);
    printf("Sanitized URL: %s\n", sanitized_url);
}

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH * 3]; // Allocating extra space for encoded characters

    // Get input from the user
    printf("Enter a URL to sanitize: ");
    if (fgets(input_url, sizeof(input_url), stdin) != NULL) {
        // Remove the newline character from the input
        input_url[strcspn(input_url, "\n")] = '\0';

        // Sanitize the URL
        sanitize_url(input_url, sanitized_url);

        // Display the result
        display_result(input_url, sanitized_url);
    } else {
        printf("Error reading input.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}