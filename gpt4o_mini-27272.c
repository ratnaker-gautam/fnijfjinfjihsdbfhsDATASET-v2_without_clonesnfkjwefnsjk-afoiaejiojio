//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to sanitize a URL
void sanitize_url(const char *input, char *output) {
    const char *allowed_chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-._~:/?#[]@!$&'()*+,;=";

    // Initialize the output string
    int output_index = 0;
    size_t input_length = strlen(input);

    for (size_t i = 0; i < input_length; i++) {
        char current_char = input[i];

        // Check if the character is allowed
        if (strchr(allowed_chars, current_char) != NULL) {
            output[output_index++] = current_char;
        } else {
            // Convert to percent-encoded format
            output[output_index++] = '%';
            sprintf(output + output_index, "%02X", (unsigned char)current_char);
            output_index += 2;  // Move index forward by 2 for hex
        }
    }

    // Null-terminate the output string
    output[output_index] = '\0';
}

// Function to display the sanitized URL
void display_sanitized_url(const char *input) {
    // Allocate memory for the sanitized URL; assume input is not longer than 2048 characters
    char *sanitized = (char *)malloc(2048 * sizeof(char));
    if (!sanitized) {
        fprintf(stderr, "Memory allocation failed.\n");
        return;
    }

    sanitize_url(input, sanitized);

    printf("Original URL: %s\n", input);
    printf("Sanitized URL: %s\n\n", sanitized);

    // Free allocated memory
    free(sanitized);
}

// Function to read URLs from user input
void read_urls() {
    char url[2048];
    printf("Enter a URL to sanitize (or type 'exit' to quit): \n");

    while (1) {
        printf("> ");
        fgets(url, sizeof(url), stdin);

        // Remove trailing newline
        url[strcspn(url, "\n")] = 0;

        if (strcasecmp(url, "exit") == 0) {
            break;
        }

        display_sanitized_url(url);
    }
}

int main() {
    printf("Welcome to the URL Sanitizer!\n");
    read_urls();
    printf("Thank you for using the URL Sanitizer. Goodbye!\n");
    return 0;
}