//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Function to sanitize a URL
// Returns a pointer to the sanitized URL, or NULL if the URL is invalid
char *sanitize_url(const char *url) {
    // Allocate memory for the sanitized URL
    char *sanitized_url = malloc(strlen(url) + 1);
    if (!sanitized_url) {
        return NULL;
    }

    // Copy the URL into the sanitized URL
    strcpy(sanitized_url, url);

    // Replace any invalid characters with underscores
    for (char *p = sanitized_url; *p != '\0'; p++) {
        if (!isalnum(*p) && *p != '.' && *p != '-' && *p != '_') {
            *p = '_';
        }
    }

    // Return the sanitized URL
    return sanitized_url;
}

// Function to test the URL sanitizer
int main() {
    // Test URLs
    const char *urls[] = {
        "http://www.example.com",
        "https://www.example.com/path/to/file.html",
        "ftp://ftp.example.com/path/to/file.zip",
        "file:///path/to/file.txt",
        "mailto:user@example.com",
        "tel:+1234567890",
        "sms:+1234567890",
        "whatsapp://send?phone=+1234567890&text=Hello%20World!",
        "invalid://url.com",
    };

    // Sanitize the URLs
    for (int i = 0; i < sizeof(urls) / sizeof(char *); i++) {
        char *sanitized_url = sanitize_url(urls[i]);
        if (sanitized_url) {
            printf("Sanitized URL: %s\n", sanitized_url);
            free(sanitized_url);
        } else {
            printf("Invalid URL: %s\n", urls[i]);
        }
    }

    return 0;
}