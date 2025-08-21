//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Function to check if a character is a valid URL character
int is_valid_url_char(char c) {
    return (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' ||
            c == '!' || c == '*' || c == '\'' || c == '(' || c == ')' ||
            c == ';' || c == ':' || c == '@' || c == '&' || c == '=' ||
            c == '+' || c == '$' || c == ',' || c == '/' || c == '?' ||
            c == '%' || c == '#' || c == '[' || c == ']' || c == '@');
}

// Function to sanitize the input URL
void sanitize_url(const char *input, char *output) {
    if (!input || !output) {
        fprintf(stderr, "Invalid input or output strings\n");
        return;
    }
    
    int j = 0;  // Output index
    size_t len = strlen(input);

    for (size_t i = 0; i < len && j < MAX_URL_LENGTH - 1; i++) {
        char c = input[i];

        if (is_valid_url_char(c)) {
            output[j++] = c; // Add valid character to output
        } else {
            // If character is not valid, percent-encode it
            j += sprintf(output + j, "%%%02X", (unsigned char)c);
        }
    }
    
    output[j] = '\0'; // Null-terminate the output string
}

// Function to display the result
void display_result(const char *sanitized_url) {
    printf("Sanitized URL: %s\n", sanitized_url);
}

int main() {
    char input[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH * 3]; // Enough room for percent encoding

    printf("Enter a URL to sanitize (max %d characters):\n", MAX_URL_LENGTH - 1);
    
    // Read the input URL from the user
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove newline character from input if present
        input[strcspn(input, "\n")] = 0;
    } else {
        fprintf(stderr, "Error reading input\n");
        return EXIT_FAILURE;
    }

    // Sanitize the input URL
    sanitize_url(input, sanitized_url);

    // Display the sanitized result
    display_result(sanitized_url);

    return EXIT_SUCCESS;
}