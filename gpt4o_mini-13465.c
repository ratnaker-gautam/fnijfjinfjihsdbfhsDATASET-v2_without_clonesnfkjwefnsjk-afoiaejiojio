//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Function to check if a character is a valid URL character
int is_valid_char(char c) {
    return (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' ||
            c == ':' || c == '/' || c == '?' || c == '#' || c == '[' ||
            c == ']' || c == '@' || c == '!' || c == '$' || c == '&' ||
            c == '\'' || c == '(' || c == ')' || c == '*' || c == '+' ||
            c == ',' || c == ';' || c == '=');
}

// Function to sanitize the input URL
void sanitize_url(const char *input_url, char *sanitized_url) {
    int j = 0;
    for (int i = 0; input_url[i] != '\0'; i++) {
        if (is_valid_char(input_url[i])) {
            sanitized_url[j++] = input_url[i];
        } else {
            // Encode unsafe characters as %HH
            j += snprintf(&sanitized_url[j], MAX_URL_LENGTH - j, "%%%02X", (unsigned char)input_url[i]);
        }
    }
    sanitized_url[j] = '\0'; // Null terminate the sanitized URL
}

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    printf("Enter a URL to sanitize: ");
    if (fgets(input_url, sizeof(input_url), stdin) != NULL) {
        // Remove trailing newline character
        size_t len = strlen(input_url);
        if (len > 0 && input_url[len - 1] == '\n') {
            input_url[len - 1] = '\0';
        }
        
        sanitize_url(input_url, sanitized_url);

        printf("Original URL: %s\n", input_url);
        printf("Sanitized URL: %s\n", sanitized_url);
    } else {
        fprintf(stderr, "Error reading URL.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}