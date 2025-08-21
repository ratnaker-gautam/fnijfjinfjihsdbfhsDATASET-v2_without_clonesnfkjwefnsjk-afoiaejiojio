//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Function to check if a character is valid in a URL
int is_valid_url_char(char c) {
    // Valid URL characters according to RFC 3986
    return (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' || 
            c == ':' || c == '/' || c == '?' || c == '#' || c == '[' ||
            c == ']' || c == '@' || c == '!' || c == '$' || c == '&' ||
            c == '\'' || c == '(' || c == ')' || c == '*' || c == '+' ||
            c == ',' || c == ';' || c == '=');
}

// Function to sanitize a URL
void sanitize_url(const char *input_url, char *sanitized_url) {
    int j = 0;

    // Loop through each character in the input URL
    for (int i = 0; i < strlen(input_url) && j < MAX_URL_LENGTH - 1; i++) {
        char current_char = input_url[i];

        // If the character is valid, add it to the sanitized URL
        if (is_valid_url_char(current_char)) {
            sanitized_url[j++] = current_char;
        }
    }
    // Null-terminate the sanitized URL
    sanitized_url[j] = '\0';
}

// Function to read a URL from the user
void read_url(char *url, size_t size) {
    printf("Enter a URL (max length %zu): ", size - 1);
    fgets(url, size, stdin);
    
    // Remove newline character if present
    size_t len = strlen(url);
    if (len > 0 && url[len - 1] == '\n') {
        url[len - 1] = '\0';
    }
}

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    // Read URL from user
    read_url(input_url, MAX_URL_LENGTH);

    // Sanitize URL
    sanitize_url(input_url, sanitized_url);

    // Print the sanitized URL
    printf("Sanitized URL: %s\n", sanitized_url);

    return 0;
}