//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 2048   // Maximum length of the input URL
#define ALLOWED_CHARS "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-._~:/?#[]@!$&'()*+,;="

// Function prototypes
void sanitize_url(const char *input_url, char *output_url);
int is_allowed_char(char ch);

int main() {
    char input_url[MAX_LEN];
    char sanitized_url[MAX_LEN];

    printf("=== URL Sanitizer ===\n");
    printf("Enter a URL to sanitize (max length %d characters):\n", MAX_LEN - 1);
    
    // Get input URL
    if (fgets(input_url, MAX_LEN, stdin) == NULL) {
        fprintf(stderr, "Error reading input URL.\n");
        return EXIT_FAILURE;
    }
    
    // Replace newline character at the end if it exists
    size_t len = strlen(input_url);
    if (len > 0 && input_url[len - 1] == '\n') {
        input_url[len - 1] = '\0';
    }

    // Sanitize the URL
    sanitize_url(input_url, sanitized_url);
    
    // Output the sanitized URL
    printf("Sanitized URL:\n%s\n", sanitized_url);
    return EXIT_SUCCESS;
}

// Function to sanitize the input URL
void sanitize_url(const char *input_url, char *output_url) {
    char *output_ptr = output_url;
    const char *input_ptr = input_url;

    while (*input_ptr) {
        if (is_allowed_char(*input_ptr)) {
            *output_ptr++ = *input_ptr;  // Copy allowed character
        } else {
            // Replace disallowed character with '%xx' encoding
            output_ptr += sprintf(output_ptr, "%%%02X", (unsigned char)*input_ptr);
        }
        input_ptr++;
    }
    *output_ptr = '\0';  // Null-terminate the sanitized URL
}

// Function to determine if a character is allowed in a URL
int is_allowed_char(char ch) {
    return strchr(ALLOWED_CHARS, ch) != NULL;
}