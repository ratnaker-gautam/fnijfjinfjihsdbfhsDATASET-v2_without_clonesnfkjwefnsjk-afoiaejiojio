//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define MAX_SANITIZED_LENGTH 4096

// Function to check if a character is safe in a URL
int is_safe_char(char c) {
    return (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~');
}

// Function to sanitize a URL
void sanitize_url(const char *url, char *sanitized_url) {
    char hex[4];
    int index = 0;

    for (int i = 0; url[i] != '\0'; i++) {
        if (is_safe_char(url[i])) {
            sanitized_url[index++] = url[i];
        } else {
            // Percent-encode the unsafe character
            snprintf(hex, sizeof(hex), "%%%02X", (unsigned char)url[i]);
            sanitized_url[index++] = hex[0];
            sanitized_url[index++] = hex[1];
            sanitized_url[index++] = hex[2];
        }
    }

    sanitized_url[index] = '\0'; // Null-terminate the sanitized string
}

// Function to read a URL from the user
void read_url(char *url) {
    printf("Enter a URL to sanitize: ");
    if (fgets(url, MAX_URL_LENGTH, stdin)) {
        size_t len = strlen(url);
        if (len > 0 && url[len - 1] == '\n') {
            url[len - 1] = '\0'; // Remove the newline character
        }
    }
}

// Main function
int main() {
    char url[MAX_URL_LENGTH];
    char sanitized_url[MAX_SANITIZED_LENGTH];

    // Read the URL from the user
    read_url(url);

    // Sanitize the provided URL
    sanitize_url(url, sanitized_url);

    // Output the sanitized URL
    printf("Sanitized URL: %s\n", sanitized_url);

    return 0;
}