//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Function to check if a character is valid in a URL
int is_valid_url_char(char c) {
    return (isalnum(c) || 
            c == '-' || c == '_' || 
            c == '.' || c == '~' || 
            c == '!' || c == '*' || 
            c == '\'' || c == '(' || 
            c == ')' || c == ';' || 
            c == ':' || c == '@' || 
            c == '&' || c == '=' || 
            c == '+' || c == '$' || 
            c == ',' || c == '/' || 
            c == '?' || c == '#' || 
            c == '[' || c == ']' || 
            c == '%');
}

// Function to sanitize and normalize the URL
void sanitize_url(const char* input_url, char* sanitized_url) {
    int i, j = 0;
    int len = strlen(input_url);
    
    // Transforming to lowercase for consistency
    char temp_url[MAX_URL_LENGTH];
    for (i = 0; i < len; i++) {
        temp_url[i] = tolower(input_url[i]);
    }
    temp_url[len] = '\0';

    for (i = 0; i < len; i++) {
        char c = temp_url[i];

        // If we encounter a space, replace it with %20 for URL encoding
        if (c == ' ') {
            sanitized_url[j++] = '%';
            sanitized_url[j++] = '2';
            sanitized_url[j++] = '0';
            continue;
        }
        
        // If character is valid, keep it; otherwise, skip it
        if (is_valid_url_char(c)) {
            sanitized_url[j++] = c;
        }
        else {
            // For invalid characters, we can encode them using %xx form
            snprintf(&sanitized_url[j], 4, "%%%02X", (unsigned char) c);
            j += 3;
        }
    }
    sanitized_url[j] = '\0'; // Null-terminate the cleaned URL
}

// Function to demonstrate the URL sanitizer
void run_url_sanitizer() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    printf("Enter a URL to sanitize: ");
    fgets(input_url, MAX_URL_LENGTH, stdin);
    
    // Remove new line character if present
    input_url[strcspn(input_url, "\n")] = '\0';
    
    sanitize_url(input_url, sanitized_url);
    
    printf("Sanitized URL: %s\n", sanitized_url);
}

int main() {
    printf("=== URL Sanitizer ===\n");
    run_url_sanitizer();
    return 0;
}