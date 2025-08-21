//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Function to sanitize a given URL
char* sanitize_url(const char* url) {
    const char* unsafe_chars = " \"<>#%{}|\\^~[]`";
    size_t url_len = strlen(url);
    
    // Calculate the length of the sanitized URL
    size_t sanitized_len = 0;
    for (size_t i = 0; i < url_len; i++) {
        if (strchr(unsafe_chars, url[i]) == NULL) {
            sanitized_len++;
        }
    }

    // Allocate memory for sanitized URL
    char* sanitized_url = (char*)malloc(sanitized_len + 1);
    if (!sanitized_url) {
        fprintf(stderr, "Memory allocation error\n");
        return NULL;
    }

    // Populate the sanitized URL
    size_t j = 0;
    for (size_t i = 0; i < url_len; i++) {
        if (strchr(unsafe_chars, url[i]) == NULL) {
            sanitized_url[j++] = url[i];
        }
    }
    sanitized_url[j] = '\0'; // Null-terminate the sanitized URL

    return sanitized_url;
}

// Function to validate the URL scheme
bool is_valid_scheme(const char* url) {
    return (strncmp(url, "http://", 7) == 0 || strncmp(url, "https://", 8) == 0);
}

// Function to validate and sanitize the URL
char* validate_and_sanitize_url(const char* url) {
    if (!is_valid_scheme(url)) {
        fprintf(stderr, "Invalid URL scheme. Only HTTP and HTTPS are allowed.\n");
        return NULL;
    }
    
    return sanitize_url(url);
}

// Main function to demonstrate URL sanitization
int main() {
    printf("Welcome to the URL Sanitizer!\n");
    
    // Array of test URLs
    const char* test_urls[] = {
        "http://www.example.com/a b/c?query=1&name=John",
        "https://www.example.com/path/to/resource<>|#hash",
        "ftp://wrong.scheme.com/",
        "http://safe-url.com/page?name=foo%20bar",
        "https://valid-url.com/resource/{data}"
    };
    const size_t num_urls = sizeof(test_urls) / sizeof(test_urls[0]);
    
    for (size_t i = 0; i < num_urls; i++) {
        printf("\nOriginal URL: %s\n", test_urls[i]);
        char* sanitized_url = validate_and_sanitize_url(test_urls[i]);
        
        if (sanitized_url) {
            printf("Sanitized URL: %s\n", sanitized_url);
            free(sanitized_url);
        } else {
            printf("Sanitization failed for the URL: %s\n", test_urls[i]);
        }
    }
    
    printf("\nThank you for using the URL Sanitizer!\n");
    return 0;
}