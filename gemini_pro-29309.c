//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <regex.h>

// Custom URL sanitizer function
char *sanitize_url(char *url) {
    // Allocate memory for the sanitized URL
    char *sanitized_url = malloc(strlen(url) + 1);
    strcpy(sanitized_url, url);

    // Initialize regular expression for matching invalid characters
    regex_t regex;
    regcomp(&regex, "[^0-9a-zA-Z\\.\\:\\/\\?\\&=]", REG_EXTENDED);

    // Iterate over the sanitized URL and replace invalid characters with underscores
    char *ptr = sanitized_url;
    while (*ptr != '\0') {
        if (regexec(&regex, ptr, 0, NULL, 0) == 0) {
            *ptr = '_';
        }
        ptr++;
    }

    // Free the regular expression
    regfree(&regex);

    // Return the sanitized URL
    return sanitized_url;
}

// Main function
int main() {
    // Initialize an array of URLs
    char *urls[] = {
        "http://example.com/path/to/file.html",
        "https://www.example.org/?query=string",
        "ftp://ftp.example.net/directory/file.txt",
        "ssh://user@example.com:port/path/to/file.txt"
    };

    // Iterate over the URLs and sanitize each one
    for (int i = 0; i < 4; i++) {
        char *sanitized_url = sanitize_url(urls[i]);

        // Print the sanitized URL
        printf("Sanitized URL: %s\n", sanitized_url);

        // Free the sanitized URL
        free(sanitized_url);
    }

    return 0;
}