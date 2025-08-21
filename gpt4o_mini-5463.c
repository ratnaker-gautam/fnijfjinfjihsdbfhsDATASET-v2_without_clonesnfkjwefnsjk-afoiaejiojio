//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LEN 2048

// Function to check if a character is valid in a URL
int is_valid_url_char(char c) {
    return (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' || 
            c == '!' || c == '*' || c == '\'' || c == '(' || c == ')' || 
            c == ';' || c == ':' || c == '@' || c == '&' || c == '=' || 
            c == '+' || c == '$' || c == ',' || c == '/' || c == '?' || 
            c == '#' || c == '[' || c == ']' || c == '%');
}

// Function to sanitize a URL by encoding invalid characters
void sanitize_url(const char *url, char *sanitized_url) {
    char *ptr = sanitized_url;
    while (*url) {
        if (is_valid_url_char(*url)) {
            *ptr++ = *url;
        } else {
            // Encode the invalid character
            ptr += sprintf(ptr, "%%%02X", (unsigned char)*url);
        }
        url++;
    }
    *ptr = '\0'; // Null-terminate the sanitized URL
}

// Function to prompt user for a URL
void get_user_input(char *url_buffer, size_t buffer_length) {
    printf("Enter a URL to sanitize: ");
    if (fgets(url_buffer, buffer_length, stdin)) {
        // Remove trailing newline character
        url_buffer[strcspn(url_buffer, "\n")] = 0;
    } else {
        fprintf(stderr, "Error reading input.\n");
        exit(EXIT_FAILURE);
    }
}

// Main function
int main() {
    char url[MAX_URL_LEN];
    char sanitized_url[MAX_URL_LEN];

    get_user_input(url, MAX_URL_LEN);
    sanitize_url(url, sanitized_url);

    printf("Original URL: %s\n", url);
    printf("Sanitized URL: %s\n", sanitized_url);

    return 0;
}