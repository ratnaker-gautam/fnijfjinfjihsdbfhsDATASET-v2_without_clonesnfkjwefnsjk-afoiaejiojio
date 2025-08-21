//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define ALLOWED_CHARS "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-._~:/?#[]@!$&'()*+,;="

// Function to check if a character is allowed in a URL
int is_allowed_character(char c) {
    return strchr(ALLOWED_CHARS, c) != NULL;
}

// Function to sanitize the URL by replacing disallowed characters
void sanitize_url(char *input_url, char *output_url) {
    char *output_ptr = output_url;
    
    while (*input_url) {
        if (is_allowed_character(*input_url)) {
            *output_ptr++ = *input_url;
        } else {
            // Convert disallowed characters to hexadecimal representation
            sprintf(output_ptr, "%%%02X", (unsigned char)*input_url);
            output_ptr += 3; // Move past the '%XX'
        }
        input_url++;
    }
    *output_ptr = '\0'; // Null-terminate the sanitized URL
}

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH * 3]; // Each character can be replaced with 3 characters in the worst case

    printf("Welcome to the URL Sanitizer!\n");
    printf("Please enter a URL to sanitize (max %d characters): ", MAX_URL_LENGTH - 1);
    
    // Read input URL
    if (fgets(input_url, sizeof(input_url), stdin) != NULL) {
        // Remove newline character from fgets
        input_url[strcspn(input_url, "\n")] = '\0';

        // Sanitize the URL
        sanitize_url(input_url, sanitized_url);

        // Display the sanitized URL
        printf("\nSanitized URL: %s\n", sanitized_url);
    } else {
        fprintf(stderr, "Failed to read the URL.\n");
    }

    return 0;
}