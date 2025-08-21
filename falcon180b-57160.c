//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Function to check if a character is a valid URL character
int is_valid_url_char(char c) {
    if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' || c == '!' || c == '@' || c == '#' || c == '$' || c == '%' || c == '&' || c == '*' || c == '+' || c == '/' || c == '=' || c == '?' || c == '^' || c == '`' || c == '{' || c == '}' || c == '|' || c == '\\' || c == ':' || c == ';' || c == ',') {
        return 1;
    }
    return 0;
}

// Function to sanitize a URL string
char* sanitize_url(char* url) {
    char* sanitized_url = malloc(MAX_URL_LENGTH * sizeof(char));
    int sanitized_url_index = 0;

    for (int i = 0; i < strlen(url); i++) {
        // Check if the character is a valid URL character
        if (is_valid_url_char(url[i])) {
            // Copy the character to the sanitized URL string
            sanitized_url[sanitized_url_index++] = url[i];
        }
    }

    // Add a null terminator to the end of the sanitized URL string
    sanitized_url[sanitized_url_index] = '\0';

    return sanitized_url;
}

int main() {
    // Example URLs to sanitize
    char* example_urls[] = {
        "https://www.example.com/path/to/page.html?query=string&param=value#hash",
        "http://localhost:8080/api/v1/data.json",
        "ftp://user:password@ftp.example.org/file.txt",
        "mailto:user@example.com",
        "telnet://example.org",
        "https://example.com/path/to/page.html#fragment"
    };

    // Loop through each example URL and sanitize it
    for (int i = 0; i < sizeof(example_urls) / sizeof(example_urls[0]); i++) {
        char* sanitized_url = sanitize_url(example_urls[i]);
        printf("Sanitized URL: %s\n", sanitized_url);
        free(sanitized_url);
    }

    return 0;
}