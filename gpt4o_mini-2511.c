//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Function prototypes
void sanitize_url(const char *url, char *sanitized_url);
int is_valid_char(char c);

int main() {
    char url[MAX_URL_LENGTH], sanitized_url[MAX_URL_LENGTH];

    printf("Enter a URL to sanitize: ");
    if (fgets(url, sizeof(url), stdin) == NULL) {
        fprintf(stderr, "Error reading URL.\n");
        return 1;
    }

    // Remove newline character from input
    size_t len = strlen(url);
    if (len > 0 && url[len - 1] == '\n') {
        url[len - 1] = '\0';
    }

    // Sanitize the URL
    sanitize_url(url, sanitized_url);

    // Print the sanitized URL
    printf("Sanitized URL: %s\n", sanitized_url);

    return 0;
}

// Function to sanitize a URL
void sanitize_url(const char *url, char *sanitized_url) {
    int i, j = 0;
    char encoded_char[4]; // For percent-encoding

    for (i = 0; url[i] != '\0' && j < MAX_URL_LENGTH - 1; i++) {
        char c = url[i];

        if (is_valid_char(c)) {
            sanitized_url[j++] = c;
        } else {
            // Percent-encode the invalid character
            snprintf(encoded_char, sizeof(encoded_char), "%%%02X", (unsigned char)c);
            strcpy(&sanitized_url[j], encoded_char);
            j += 3; // Move the index forward by 3 for 3 characters (e.g. %20)
        }
    }

    sanitized_url[j] = '\0'; // Null-terminate the sanitized URL
}

// Function to check for valid characters in a URL
int is_valid_char(char c) {
    // Check if the character is unreserved or a valid percent encoding delimiter
    return (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' ||
            c == '!' || c == '*' || c == '\'' || c == '(' || c == ')' ||
            c == ';' || c == ':' || c == '@' || c == '&' || c == '=' ||
            c == '+' || c == '$' || c == ',' || c == '/' || c == '?' ||
            c == '#' || c == '[' || c == ']' || c == '@');
}