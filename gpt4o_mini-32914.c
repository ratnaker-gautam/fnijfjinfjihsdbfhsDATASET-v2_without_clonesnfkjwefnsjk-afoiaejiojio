//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Function to check if the character is valid for a URL
int is_valid_url_char(char ch) {
    // Valid characters for a URL (RFC 3986)
    return isalnum(ch) || ch == '-' || ch == '.' || ch == '_' || ch == '~' ||
           ch == ':' || ch == '/' || ch == '?' || ch == '#' || ch == '[' || 
           ch == ']' || ch == '@' || ch == '!' || ch == '$' || ch == '&' || 
           ch == '\'' || ch == '(' || ch == ')' || ch == '*' || ch == '+' || 
           ch == ',' || ch == ';' || ch == '=' || ch == '%';
}

// Function to sanitize the URL
void sanitize_url(const char *input_url, char *output_url) {
    int i, j = 0;
    
    // Check for scheme
    if (strncmp(input_url, "http://", 7) != 0 && 
        strncmp(input_url, "https://", 8) != 0 && 
        strncmp(input_url, "ftp://", 6) != 0) {
        printf("Invalid URL scheme. URL must start with http://, https://, or ftp://\n");
        return;
    }

    // Iterate through each character of the input URL
    for (i = 0; input_url[i] != '\0'; i++) {
        char current_char = input_url[i];
        
        // If the character is valid, append it to output_url
        if (is_valid_url_char(current_char)) {
            output_url[j++] = current_char;
        } else {
            printf("Removing invalid character: '%c' at position %d\n", current_char, i);
        }
    }
    
    output_url[j] = '\0';  // Null-terminate the sanitized URL
}

// Main function to run the sanitizer
int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    printf("Enter a URL to sanitize: ");
    fgets(input_url, sizeof(input_url), stdin);
    
    // Remove newline character if present
    size_t length = strlen(input_url);
    if (input_url[length - 1] == '\n') {
        input_url[length - 1] = '\0';
    }

    // Call the function to sanitize the URL
    sanitize_url(input_url, sanitized_url);
    
    // Print the sanitized URL
    printf("Sanitized URL is: %s\n", sanitized_url);

    return 0;
}