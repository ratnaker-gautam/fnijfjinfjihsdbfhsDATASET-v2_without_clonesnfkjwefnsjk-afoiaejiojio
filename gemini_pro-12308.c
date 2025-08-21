//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define MAX_URL_LENGTH 2048

// Function to check if a character is a valid URL character
int is_valid_url_char(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '-' || c == '_' || c == '.' || c == '/' || c == '?' || c == '&' || c == '=' || c == '+' || c == '%';
}

// Function to sanitize a URL
char *sanitize_url(char *url) {
    // Allocate memory for the sanitized URL
    char *sanitized_url = malloc(MAX_URL_LENGTH);
    if (sanitized_url == NULL) {
        return NULL;
    }

    // Initialize the sanitized URL
    memset(sanitized_url, 0, MAX_URL_LENGTH);

    // Iterate over the original URL
    int i = 0;
    int j = 0;
    while (url[i] != '\0') {
        // Check if the current character is a valid URL character
        if (is_valid_url_char(url[i])) {
            // Append the character to the sanitized URL
            sanitized_url[j++] = url[i];
        }

        // Increment the original URL index
        i++;
    }

    // Terminate the sanitized URL
    sanitized_url[j] = '\0';

    // Return the sanitized URL
    return sanitized_url;
}

int main() {
    // Initialize CURL
    curl_global_init(CURL_GLOBAL_ALL);

    // Set the URL to be sanitized
    char *url = "http://example.com/path/to/file.html?query=string&param=value";

    // Sanitize the URL
    char *sanitized_url = sanitize_url(url);
    if (sanitized_url == NULL) {
        fprintf(stderr, "Error: Could not sanitize URL.\n");
        return EXIT_FAILURE;
    }

    // Print the sanitized URL
    printf("Sanitized URL: %s\n", sanitized_url);

    // Cleanup
    free(sanitized_url);
    curl_global_cleanup();

    return EXIT_SUCCESS;
}