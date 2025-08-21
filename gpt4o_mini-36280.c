//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Function to check if a character is a valid URL character
int is_valid_url_char(char c) {
    // Check for alphanumeric characters and some allowed symbols
    return isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' ||
           c == '!' || c == '*' || c == '\'' || c == '(' || c == ')' ||
           c == ';' || c == ':' || c == '@' || c == '&' || c == '=' ||
           c == '+' || c == '$' || c == ',' || c == '/' || c == '?' ||
           c == '#' || c == '[' || c == ']';
}

// Function to sanitize a URL
void sanitize_url(const char *url, char *sanitized_url) {
    int index = 0;
    
    // URL must start with http:// or https://
    if (strncmp(url, "http://", 7) == 0 || strncmp(url, "https://", 8) == 0) {
        while (*url && index < MAX_URL_LENGTH - 1) {
            if (is_valid_url_char(*url)) {
                sanitized_url[index++] = *url;
            } else if (*url == ' ') {
                // Replace spaces with %20
                strcpy(&sanitized_url[index], "%20");
                index += 3;
            }
            url++;
        }
        sanitized_url[index] = '\0';  // Null-terminate the sanitized URL
    } else {
        // Invalid URL prefix
        snprintf(sanitized_url, MAX_URL_LENGTH, "Error: Invalid URL format");
    }
}

// Main function
int main() {
    char url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];
    
    printf("Enter a URL to sanitize: ");
    if (fgets(url, sizeof(url), stdin) != NULL) {
        // Remove newline character from fgets
        url[strcspn(url, "\n")] = '\0';

        // Sanitize the URL
        sanitize_url(url, sanitized_url);

        // Output the sanitized URL
        if (strncmp(sanitized_url, "Error:", 6) == 0) {
            printf("%s\n", sanitized_url);
        } else {
            printf("Sanitized URL: %s\n", sanitized_url);
        }
    } else {
        printf("Error reading input.\n");
    }

    return 0;
}