//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Maximum length for the input URL
#define MAX_URL_LENGTH 2048

// Function declarations
void sanitize_url(const char *input_url, char *output_url);
int is_safe_character(char c);

int main(void) {
    // Input buffer for the raw URL and an output buffer for the sanitized URL
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    // Request the user to input a URL 
    printf("Please enter a URL to sanitize:\n");
    if (fgets(input_url, sizeof(input_url), stdin) != NULL) {
        // Remove the newline character from the input
        input_url[strcspn(input_url, "\n")] = '\0';

        // Sanitize the URL
        sanitize_url(input_url, sanitized_url);

        // Display the sanitized URL
        printf("Sanitized URL: %s\n", sanitized_url);
    } else {
        fprintf(stderr, "Error reading input URL.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

// Function to sanitize the input URL
void sanitize_url(const char *input_url, char *output_url) {
    // Initialize output index
    size_t output_index = 0;

    // Iterate through each character of the input URL
    for (size_t i = 0; input_url[i] != '\0' && output_index < MAX_URL_LENGTH - 1; i++) {
        // Check if the character is safe 
        if (is_safe_character(input_url[i])) {
            // If safe, add to the output URL
            output_url[output_index++] = input_url[i];
        }
    }

    // Null-terminate the output URL
    output_url[output_index] = '\0';
}

// Function to check if a character is safe for the URL
int is_safe_character(char c) {
    // Allow alphanumeric characters, '-', '_', '.', '~', ':', '/', '?', '&', '=', '%'
    return (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' ||
            c == ':' || c == '/' || c == '?' || c == '&' || c == '=' || c == '%');
}

// Note: Ensure that the output buffer is properly allocated and that we account for the null terminator.