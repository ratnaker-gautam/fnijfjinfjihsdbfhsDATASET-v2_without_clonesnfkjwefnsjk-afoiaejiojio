//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_URL_LENGTH 2048
#define SAFE_CHARACTERS "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-._~:/?#[]@!$&'()*+,;="

// Function to check if a character is safe
bool is_safe_char(char c) {
    return strchr(SAFE_CHARACTERS, c) != NULL;
}

// Function to sanitize URL
char* sanitize_url(const char* url) {
    // Allocate memory for the sanitized URL
    char* sanitized_url = malloc(MAX_URL_LENGTH * sizeof(char));
    if (sanitized_url == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }

    size_t index = 0;
    for (size_t i = 0; i < strlen(url); i++) {
        char c = url[i];
        if (is_safe_char(c)) {
            sanitized_url[index++] = c; // Safe character, add to sanitized URL
        } else {
            // Unsafe character, convert it to hexadecimal format
            index += snprintf(sanitized_url + index, MAX_URL_LENGTH - index, "%%%02X", (unsigned char)c);
        }
        // Check for overflow
        if (index >= MAX_URL_LENGTH) {
            fprintf(stderr, "Sanitized URL exceeded maximum length.\n");
            free(sanitized_url);
            exit(EXIT_FAILURE);
        }
    }
    sanitized_url[index] = '\0'; // Null-terminate the string
    return sanitized_url;
}

// Function to display the input and sanitized URLs
void display_urls(const char* input_url, const char* sanitized_url) {
    printf("Input URL:         %s\n", input_url);
    printf("Sanitized URL:     %s\n", sanitized_url);
}

// Main function
int main() {
    // Set up an array to hold URLs for processing
    char urls[5][MAX_URL_LENGTH] = {
        "https://example.com/test?param1=value1&param2=value2",
        "http://test.com/<script>alert('xss');</script>",
        "ftp://username:password@testftp.com/file.txt",
        "https://abc.xyz/?data=<>&\"'%#",
        "https://secure-site.com/path/to/file.html?search=hello world & more"
    };

    for (int i = 0; i < 5; i++) {
        char* sanitized_url = sanitize_url(urls[i]);
        display_urls(urls[i], sanitized_url);
        free(sanitized_url); // Freeing the allocated memory
    }

    return 0;
}