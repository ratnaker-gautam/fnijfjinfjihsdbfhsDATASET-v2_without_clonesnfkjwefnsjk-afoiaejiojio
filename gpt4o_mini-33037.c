//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_URL_LENGTH 2048

// Function to validate a single character in the URL
bool is_valid_char(char c) {
    return (c >= 'a' && c <= 'z') ||
           (c >= 'A' && c <= 'Z') ||
           (c >= '0' && c <= '9') ||
           (c == '-') || (c == '_') ||
           (c == '.') || (c == '~') ||
           (c == ':') || (c == '/') ||
           (c == '?') || (c == '#') ||
           (c == '[') || (c == ']') ||
           (c == '@') || (c == '!') ||
           (c == '$') || (c == '&') ||
           (c == '\'') || (c == '(') ||
           (c == ')') || (c == '*') ||
           (c == '+') || (c == ',') ||
           (c == ';') || (c == '=') ||
           (c == '%');
}

// Function to sanitize the URL
void sanitize_url(const char *url, char *sanitized_url) {
    size_t len = strlen(url);
    unsigned int i, j = 0;

    for (i = 0; i < len && j < MAX_URL_LENGTH - 1; i++) {
        char c = url[i];
        if (is_valid_char(c)) {
            sanitized_url[j++] = c;
        } else {
            // Encode special characters
            snprintf(sanitized_url + j, 4, "%%%02X", (unsigned char)c);
            j += 3; // 3 characters added for '%XX'
        }
    }
    
    sanitized_url[j] = '\0'; // Null-terminate the sanitized string
}

// Main function
int main() {
    char url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    printf("Enter a URL to sanitize: ");
    if (fgets(url, sizeof(url), stdin) == NULL) {
        fprintf(stderr, "Error reading URL.\n");
        return 1;
    }

    // Remove trailing newline
    url[strcspn(url, "\n")] = 0;

    // Sanitize the URL
    sanitize_url(url, sanitized_url);

    printf("Original URL: %s\n", url);
    printf("Sanitized URL: %s\n", sanitized_url);

    return 0;
}