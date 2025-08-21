//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define WHITELIST "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-._~:/?#[email protected]$&'()*+,;="

int is_whitelisted_char(char c) {
    return strchr(WHITELIST, c) != NULL;
}

void sanitize_url(const char *input_url, char *sanitized_url) {
    int j = 0;
    size_t len = strlen(input_url);

    for (size_t i = 0; i < len; i++) {
        char current_char = input_url[i];
        if (is_whitelisted_char(current_char)) {
            sanitized_url[j++] = current_char;
        } else {
            // If the character is not whitelisted, convert it to its hex representation
            // Prepend '%' and convert to hex
            j += snprintf(&sanitized_url[j], MAX_URL_LENGTH - j, "%%%02X", (unsigned char)current_char);
        }
        // Buffer overflow check
        if (j >= MAX_URL_LENGTH) {
            fprintf(stderr, "Sanitized URL exceeds maximum length.\n");
            exit(EXIT_FAILURE);
        }
    }
    sanitized_url[j] = '\0'; // Null-terminate the sanitized URL
}

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    printf("Enter a URL to sanitize:\n");
    if (fgets(input_url, sizeof(input_url), stdin) == NULL) {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }

    // Remove newline character from input, if any
    input_url[strcspn(input_url, "\n")] = 0;

    // Sanitize the input URL
    sanitize_url(input_url, sanitized_url);

    // Print out the original and sanitized URLs
    printf("Original URL: %s\n", input_url);
    printf("Sanitized URL: %s\n", sanitized_url);

    return EXIT_SUCCESS;
}