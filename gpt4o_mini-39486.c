//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Function to check if a character is valid in a URL
int is_valid_url_char(char c) {
    return (isalnum(c) || c == '-' || c == '_' || c == '.' || 
            c == '~' || c == ':' || c == '/' || c == '?' ||
            c == '#' || c == '[' || c == ']' || c == '@' || 
            c == '!' || c == '$' || c == '&' || c == '\'' || 
            c == '(' || c == ')' || c == '*' || c == '+' || 
            c == ',' || c == ';' || c == '=');
}

// Function to sanitize the URL
void sanitize_url(const char *input_url, char *sanitized_url) {
    int j = 0;
    const char *url_ptr = input_url;
    
    // Loop through each character of the input URL
    while (*url_ptr && j < MAX_URL_LENGTH - 1) {
        if (is_valid_url_char(*url_ptr)) {
            sanitized_url[j++] = *url_ptr;
        } else {
            // If it's not a valid character, convert it to its hexadecimal representation
            j += snprintf(sanitized_url + j, MAX_URL_LENGTH - j, "%%%02X", (unsigned char)*url_ptr);
        }
        url_ptr++;
    }
    sanitized_url[j] = '\0';  // Null terminate the sanitized URL string
}

// Function to prompt user for URL input
void prompt_for_url(char *input_url) {
    printf("Enter a URL: ");
    fgets(input_url, MAX_URL_LENGTH, stdin);
    
    // Remove newline character if present
    size_t len = strlen(input_url);
    if (len > 0 && input_url[len - 1] == '\n') {
        input_url[len - 1] = '\0';
    }
}

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH * 3];  // Created larger to accommodate encoded characters
    
    // Prompt the user to enter a URL
    prompt_for_url(input_url);

    // Sanitize the URL
    sanitize_url(input_url, sanitized_url);

    // Print the sanitized URL
    printf("Sanitized URL: %s\n", sanitized_url);

    return 0;
}