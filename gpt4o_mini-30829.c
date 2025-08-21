//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Function to check if a character is a valid URL character
int is_valid_url_char(char c) {
    // Allow alphanumeric characters, and some special characters
    return (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' ||
            c == '!' || c == '*' || c == '\'' || c == '(' || c == ')' ||
            c == ';' || c == ':' || c == '@' || c == '&' || c == '=' || 
            c == '+' || c == '$' || c == ',' || c == '/' || c == '?' || 
            c == '#' || c == '[' || c == ']' || c == '%');
}

// Function to sanitize the URL
void sanitize_url(const char *input_url, char *sanitized_url) {
    int i, j = 0;
    // Length of the input URL
    int len = strlen(input_url);

    for (i = 0; i < len; i++) {
        if (is_valid_url_char(input_url[i])) {
            sanitized_url[j++] = input_url[i];
        } else {
            // If the character is not valid, encode it using percent encoding
            int encoded_length = snprintf(sanitized_url + j, MAX_URL_LENGTH - j, "%%%02X", (unsigned char)input_url[i]);
            j += encoded_length;
        }
    }
    sanitized_url[j] = '\0'; // Null-terminate the sanitized URL
}

// Function to read input URL from the user
void get_input_url(char *input_url, size_t size) {
    printf("Enter a URL to sanitize (max %d characters): ", (int)size);
    fgets(input_url, size, stdin);
    
    // Remove trailing newline character, if present
    size_t len = strlen(input_url);
    if (len > 0 && input_url[len - 1] == '\n') {
        input_url[len - 1] = '\0';
    }
}

// Main function
int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    // Get URL input from user
    get_input_url(input_url, sizeof(input_url));

    // Sanitize the URL
    sanitize_url(input_url, sanitized_url);

    // Display the sanitized URL
    printf("Sanitized URL: %s\n", sanitized_url);

    return 0;
}