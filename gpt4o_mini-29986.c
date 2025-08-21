//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_URL_LENGTH 2048

// Function to check if a character is a valid URL character
bool is_valid_url_char(char c) {
    return (c >= 'a' && c <= 'z') || 
           (c >= 'A' && c <= 'Z') || 
           (c >= '0' && c <= '9') || 
           (c == '-' || c == '_' || c == '.' || c == '~' || 
            c == '!' || c == '*' || c == '\'' || c == '(' || 
            c == ')' || c == ';' || c == ':' || c == '@' || 
            c == '&' || c == '=' || c == '+' || c == '$' || 
            c == ',');
}

// Function to sanitize a URL
void sanitize_url(const char *input_url, char *output_url) {
    int output_index = 0;
    size_t length = strlen(input_url);
    
    for (size_t i = 0; i < length; i++) {
        char c = input_url[i];

        // If the character is valid, add it to the output
        if (is_valid_url_char(c)) {
            output_url[output_index++] = c;
        } else {
            // If the character is invalid, encode it as %HH
            output_index += snprintf(output_url + output_index, 
                                     MAX_URL_LENGTH - output_index, 
                                     "%%%02X", (unsigned char)c);
        }
    }
    output_url[output_index] = '\0'; // Null-terminate the output string
}

// Function to check if the URL is potentially dangerous
bool is_dangerous_url(const char *url) {
    return (strstr(url, "javascript:") != NULL || 
            strstr(url, "data:") != NULL || 
            strstr(url, "vbscript:") != NULL ||
            strstr(url, "file:///") != NULL);
}

// Function to display sanitized result
void display_result(const char *original_url, const char *sanitized_url) {
    printf("Original URL: %s\n", original_url);
    printf("Sanitized URL: %s\n", sanitized_url);
}

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    printf("Enter a URL to sanitize: ");
    fgets(input_url, sizeof(input_url), stdin);
    
    // Remove newline character if present
    size_t len = strlen(input_url);
    if (len > 0 && input_url[len - 1] == '\n') {
        input_url[len - 1] = '\0';
    }

    if (len == 0) {
        printf("Input URL cannot be empty.\n");
        return 1;
    }

    // Check for dangerous URL patterns
    if (is_dangerous_url(input_url)) {
        printf("Warning: The entered URL may be dangerous!\n");
    }

    // Sanitize the URL
    sanitize_url(input_url, sanitized_url);

    // Display the results
    display_result(input_url, sanitized_url);

    return 0;
}