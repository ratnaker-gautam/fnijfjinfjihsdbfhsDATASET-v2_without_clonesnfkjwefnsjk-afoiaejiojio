//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: real-life
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

// Function to check if a character is safe for URLs
bool is_safe_char(char c) {
    return (c >= 'a' && c <= 'z') || 
           (c >= 'A' && c <= 'Z') || 
           (c >= '0' && c <= '9') || 
           (c == '-') || 
           (c == '_') || 
           (c == '.') || 
           (c == '~') || 
           (c == ':') || 
           (c == '/') || 
           (c == '?') || 
           (c == '#') || 
           (c == '&') || 
           (c == '=') || 
           (c == '@');
}

// Function to sanitize the URL
void sanitize_url(const char *input_url, char * sanitized_url) {
    int j = 0;
    for (int i = 0; input_url[i] != '\0'; i++) {
        if (is_safe_char(input_url[i])) {
            sanitized_url[j++] = input_url[i];
        } else {
            // Encode unsafe characters as %XX
            j += sprintf(&sanitized_url[j], "%%%02X", (unsigned char)input_url[i]);
        }
    }
    sanitized_url[j] = '\0'; // Null-terminate the sanitized URL
}

int main() {
    char input_url[256], sanitized_url[512];

    printf("Welcome to the URL Sanitizer!\n");
    printf("Please enter a URL to sanitize (or type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input_url, sizeof(input_url), stdin);

        // Remove the newline character from fgets
        input_url[strcspn(input_url, "\n")] = '\0';

        if (strcmp(input_url, "exit") == 0) {
            printf("Exiting the URL Sanitizer. Goodbye!\n");
            break;
        }

        sanitize_url(input_url, sanitized_url);
        printf("Sanitized URL: %s\n", sanitized_url);
    }

    return 0;
}