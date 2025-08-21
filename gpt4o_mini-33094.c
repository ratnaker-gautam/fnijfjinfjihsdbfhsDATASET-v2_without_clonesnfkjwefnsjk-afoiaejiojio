//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
void sanitize_url(const char *url, char *sanitized_url);
int is_valid_char(char c);

int main() {
    const int MAX_URL_LENGTH = 2048;
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    printf("Enter a URL to sanitize (up to 2048 characters):\n");
    if (fgets(input_url, MAX_URL_LENGTH, stdin) != NULL) {
        // Remove the newline character if present
        size_t len = strlen(input_url);
        if (len > 0 && input_url[len - 1] == '\n') {
            input_url[len - 1] = '\0';
        }

        sanitize_url(input_url, sanitized_url);
        printf("Sanitized URL: %s\n", sanitized_url);
    } else {
        fprintf(stderr, "Error reading URL.\n");
        return 1;
    }

    return 0;
}

// Function to sanitize URL
void sanitize_url(const char *url, char *sanitized_url) {
    size_t sanitized_index = 0;
    for (size_t i = 0; i < strlen(url) && sanitized_index < 2048; i++) {
        char c = url[i];

        if (is_valid_char(c)) {
            sanitized_url[sanitized_index++] = c;
        } else if (isspace(c)) {
            // Replace spaces with "%20"
            if (sanitized_index + 3 < 2048) {
                sanitized_url[sanitized_index++] = '%';
                sanitized_url[sanitized_index++] = '2';
                sanitized_url[sanitized_index++] = '0';
            }
        } else {
            // Encode other invalid characters as hexadecimal format
            if (sanitized_index + 3 < 2048) {
                snprintf(&sanitized_url[sanitized_index], 4, "%%%02X", (unsigned char)c);
                sanitized_index += 3;
            }
        }
    }
  
    sanitized_url[sanitized_index] = '\0'; // Null-terminate the sanitized URL
}

// Helper function to check if a character is valid in a URL
int is_valid_char(char c) {
    // Valid characters according to RFC 3986
    return (isalnum(c) || c == '-' || c == '_' || 
            c == '.' || c == '~' || 
            c == '!' || c == '*' || 
            c == '\'' || c == '(' || 
            c == ')' || c == ';' || 
            c == ':' || c == '@' || 
            c == '&' || c == '=' || 
            c == '+' || c == '$' || 
            c == ',' || c == '/' || 
            c == '?' || c == '#' || 
            c == '[' || c == ']' || 
            c == '%');
}