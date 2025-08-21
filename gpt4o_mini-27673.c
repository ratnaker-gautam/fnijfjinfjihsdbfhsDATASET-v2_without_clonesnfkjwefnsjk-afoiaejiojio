//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Function to check if a character is allowed in a URL
int is_allowed_char(char c) {
    return isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' || c == '/' || c == ':' || c == '?' || c == '=' || c == '&';
}

// Function to sanitize the URL
void sanitize_url(const char *input_url, char *sanitized_url) {
    int j = 0;
    for (int i = 0; input_url[i] != '\0' && j < MAX_URL_LENGTH - 1; i++) {
        if (is_allowed_char(input_url[i])) {
            sanitized_url[j++] = input_url[i];
        } else {
            // Encode forbidden character as percent-encoded (URI encoding)
            j += snprintf(sanitized_url + j, MAX_URL_LENGTH - j, "%%%02X", (unsigned char)input_url[i]);
        }
    }
    sanitized_url[j] = '\0';  // Null terminate the sanitized URL
}

// Function to retrieve user input URL
void retrieve_url(char *url, int length) {
    printf("Please enter a URL: ");
    if (fgets(url, length, stdin) != NULL) {
        // Remove trailing newline character
        size_t url_length = strlen(url);
        if (url_length > 0 && url[url_length - 1] == '\n') {
            url[url_length - 1] = '\0';
        }
    } else {
        fprintf(stderr, "Error reading URL.\n");
        exit(EXIT_FAILURE);
    }
}

// Function to display the sanitized URL
void display_sanitized_url(const char *sanitized_url) {
    printf("Sanitized URL: %s\n", sanitized_url);
}

// Main function
int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    retrieve_url(input_url, sizeof(input_url));  // Get user input
    sanitize_url(input_url, sanitized_url);      // Sanitize the input URL

    display_sanitized_url(sanitized_url);         // Show the result
    return 0;
}