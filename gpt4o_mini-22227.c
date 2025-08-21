//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Function to check if a character is valid in a URL
int is_valid_url_char(char c) {
    return (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' || 
            c == '!' || c == '*' || c == '\'' || c == '(' || c == ')' || 
            c == ';' || c == ':' || c == '@' || c == '&' || c == '=' || 
            c == '+' || c == '$' || c == ',' || c == '/' || c == '?' || 
            c == '#' || c == '[' || c == ']' || c == '%');
}

// Function to sanitize the URL
char* sanitize_url(const char *url) {
    if (url == NULL) return NULL;

    char *sanitized_url = (char *)malloc(MAX_URL_LENGTH);
    if (sanitized_url == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    size_t j = 0; // index for sanitized_url
    for (size_t i = 0; i < strlen(url) && j < MAX_URL_LENGTH - 1; ++i) {
        char c = url[i];
        if (is_valid_url_char(c)) {
            sanitized_url[j++] = c;
        } else {
            // Encode invalid characters in the URL
            int length = snprintf(sanitized_url + j, MAX_URL_LENGTH - j, "%%%02X", (unsigned char)c);
            j += length;
        }
    }
    sanitized_url[j] = '\0'; // Null-terminate the string

    return sanitized_url;
}

// Function to get URL input from the user
void get_url_input(char *url_buffer) {
    printf("Please enter a URL to sanitize (max %d characters): ", MAX_URL_LENGTH);
    if (fgets(url_buffer, MAX_URL_LENGTH, stdin) != NULL) {
        // Remove trailing newline character from fgets
        size_t len = strlen(url_buffer);
        if (len > 0 && url_buffer[len - 1] == '\n') {
            url_buffer[len - 1] = '\0';
        }
    } else {
        fprintf(stderr, "Error reading input\n");
        exit(EXIT_FAILURE);
    }
}

// Function to display the sanitized URL
void display_sanitized_url(const char *sanitized_url) {
    printf("Sanitized URL: %s\n", sanitized_url);
}

int main() {
    char url_buffer[MAX_URL_LENGTH];

    get_url_input(url_buffer);
    
    char *sanitized_url = sanitize_url(url_buffer);
    
    display_sanitized_url(sanitized_url);
    
    free(sanitized_url); // Clean up dynamically allocated memory
    return 0;
}