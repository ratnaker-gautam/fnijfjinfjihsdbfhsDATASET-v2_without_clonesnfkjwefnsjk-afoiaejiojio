//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Define the set of allowed characters in a URL
const char allowed_chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-._~:/?#[]@!$&'()*+,;=";

// Function to check if a character is valid in a URL
int is_valid_char(char ch) {
    for (int i = 0; i < strlen(allowed_chars); i++) {
        if (ch == allowed_chars[i]) {
            return 1;
        }
    }
    return 0;
}

// Function to sanitize the URL
void sanitize_url(char *input_url, char *sanitized_url) {
    int j = 0;  // Index for sanitized_url

    for (int i = 0; i < strlen(input_url); i++) {
        char current_char = input_url[i];
        if (is_valid_char(current_char)) {
            sanitized_url[j++] = current_char;
        } else if (isspace(current_char)) {
            sanitized_url[j++] = '%'; // URL encode space as %20
            sanitized_url[j++] = '2';
            sanitized_url[j++] = '0';
        } else {
            printf("WARNING: Disallowed character '%c' encountered and skipped.\n", current_char);
        }
    }
    
    sanitized_url[j] = '\0'; // Null terminate the sanitized URL
}

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    printf("Welcome to the URL Sanitizer!\n");
    printf("Please enter the URL you wish to sanitize (max %d characters):\n", MAX_URL_LENGTH - 1);
    
    // Take user input
    if (fgets(input_url, sizeof(input_url), stdin) == NULL) {
        fprintf(stderr, "Error reading URL input.\n");
        return EXIT_FAILURE;
    }

    // Remove newline character if present
    size_t len = strlen(input_url);
    if (len > 0 && input_url[len - 1] == '\n') {
        input_url[len - 1] = '\0';
    }

    // Sanitizing the URL
    sanitize_url(input_url, sanitized_url);
    
    printf("Original URL: %s\n", input_url);
    printf("Sanitized URL: %s\n", sanitized_url);

    return EXIT_SUCCESS;
}