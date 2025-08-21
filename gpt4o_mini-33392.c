//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define SANITIZED_URL_LENGTH 4096

int is_valid_char(char c) {
    return isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' || c == ':' || c == '/' || c == '?' || 
           c == '#' || c == '[' || c == ']' || c == '@' || c == '!' || c == '$' || c == '&' || c == '\'' || 
           c == '(' || c == ')' || c == '*' || c == '+' || c == ',' || c == ';' || c == '=';
}

void sanitize_url(const char *input_url, char *sanitized_url) {
    size_t length = strlen(input_url);
    size_t j = 0;
    for (size_t i = 0; i < length && j < SANITIZED_URL_LENGTH - 1; i++) {
        if (is_valid_char(input_url[i])) {
            sanitized_url[j++] = input_url[i];
        } else {
            // If not a valid character, replace it with an underscore
            sanitized_url[j++] = '_';
        }
    }
    sanitized_url[j] = '\0'; // Null terminate the sanitized string
}

void handle_input(char *url) {
    printf("Enter a URL to sanitize: ");
    if (fgets(url, MAX_URL_LENGTH, stdin) != NULL) {
        size_t len = strlen(url);
        if (len > 0 && url[len - 1] == '\n') {
            url[len - 1] = '\0'; // Remove newline character
        }
    }
}

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[SANITIZED_URL_LENGTH];

    handle_input(input_url);
    
    // Sanitize the input URL
    sanitize_url(input_url, sanitized_url);
    
    // Output the sanitized URL
    printf("Original URL: %s\n", input_url);
    printf("Sanitized URL: %s\n", sanitized_url);
    
    // Additional feature: check if the sanitized URL contains only valid characters
    if (strcmp(input_url, sanitized_url) == 0) {
        printf("The URL is valid and was not changed.\n");
    } else {
        printf("The URL was sanitized to remove invalid characters.\n");
    }

    return 0;
}