//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define SANITIZED_URL_LENGTH 2048

// Function to check if a character is valid in a URL
int is_valid_url_char(char c) {
    return (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' || 
            c == ':' || c == '/' || c == '?' || c == '#' || c == '[' || 
            c == ']' || c == '@' || c == '!' || c == '$' || c == '&' || 
            c == '\'' || c == '(' || c == ')' || c == '*' || c == '+' || 
            c == ',' || c == ';' || c == '=');
}

// Function to sanitize the input URL
void sanitize_url(const char *input_url, char *sanitized_url) {
    int i, j = 0;
    
    for (i = 0; input_url[i] != '\0' && j < SANITIZED_URL_LENGTH - 1; i++) {
        if (is_valid_url_char(input_url[i])) {
            sanitized_url[j++] = input_url[i];
        }
    }
    sanitized_url[j] = '\0'; // Null-terminate the sanitized URL
}

// Function to get user input for the URL
void get_user_input(char *url) {
    printf("Enter a URL to sanitize (up to %d characters): ", MAX_URL_LENGTH);
    fgets(url, MAX_URL_LENGTH, stdin);

    // Remove trailing newline character
    size_t len = strlen(url);
    if (len > 0 && url[len - 1] == '\n') {
        url[len - 1] = '\0';
    }
}

// Main function
int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[SANITIZED_URL_LENGTH];
    
    get_user_input(input_url);
    
    sanitize_url(input_url, sanitized_url);
    
    printf("Original URL: %s\n", input_url);
    printf("Sanitized URL: %s\n", sanitized_url);
    
    return 0;
}