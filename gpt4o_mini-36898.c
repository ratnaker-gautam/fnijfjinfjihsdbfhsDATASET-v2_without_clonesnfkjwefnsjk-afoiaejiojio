//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Function to determine if a character is valid in a URL
int is_valid_url_char(char c) {
    return (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' ||
            c == '!' || c == '*' || c == '\'' || c == '(' || 
            c == ')' || c == ';' || c == ':' || c == '@' || 
            c == '&' || c == '=' || c == '+' || c == '$' || 
            c == ',' || c == '/' || c == '?' || c == '#' || 
            c == '[' || c == ']' || c == '%' || c == '|');
}

// Function to sanitize the URL
void sanitize_url(const char *input_url, char *sanitized_url) {
    size_t sanitized_index = 0;
    
    for (size_t i = 0; i < strlen(input_url); ++i) {
        char c = input_url[i];
        
        if (is_valid_url_char(c)) {
            sanitized_url[sanitized_index++] = c;
        } else {
            // Convert invalid characters to their percent-encoded forms
            sanitized_index += snprintf(sanitized_url + sanitized_index, 
                                         MAX_URL_LENGTH - sanitized_index, 
                                         "%%%02X", (unsigned char)c);
        }
    }
    
    sanitized_url[sanitized_index] = '\0'; // Null-terminate the sanitized URL
}

// Function to display the original and sanitized URL
void display_urls(const char *original_url, const char *sanitized_url) {
    printf("Original URL: %s\n", original_url);
    printf("Sanitized URL: %s\n", sanitized_url);
}

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    printf("Enter a URL to sanitize: ");
    if (fgets(input_url, sizeof(input_url), stdin) != NULL) {
        // Remove trailing newline character
        input_url[strcspn(input_url, "\n")] = '\0'; 
        
        sanitize_url(input_url, sanitized_url);
        display_urls(input_url, sanitized_url);
    } else {
        fprintf(stderr, "Error: Unable to read input!\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}