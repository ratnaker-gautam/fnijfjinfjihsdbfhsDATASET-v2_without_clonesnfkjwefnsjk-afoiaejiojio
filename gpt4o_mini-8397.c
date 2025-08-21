//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_URL_LENGTH 2048

bool is_valid_char(char c) {
    // Valid characters in a URL scheme
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
           (c >= '0' && c <= '9') || c == '-' || c == '_' || c == '.' ||
           c == '~' || c == '!' || c == '*' || c == '\'' || 
           c == '(' || c == ')' || c == ';' || c == ':' || 
           c == '@' || c == '&' || c == '=' || c == '+' || 
           c == '$' || c == ',' || c == '/' || c == '?' || 
           c == '#' || c == '[' || c == ']' || c == '%';
}

char *sanitize_url(const char *url) {
    if (url == NULL || strlen(url) == 0) {
        return NULL;
    }

    char *sanitized_url = (char *)malloc(MAX_URL_LENGTH);
    if (sanitized_url == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    int j = 0;

    for (int i = 0; url[i] != '\0' && j < MAX_URL_LENGTH - 1; i++) {
        if (is_valid_char(url[i])) {
            sanitized_url[j++] = url[i];
        } else {
            // URL encode invalid characters
            if (j < MAX_URL_LENGTH - 3) {
                snprintf(&sanitized_url[j], 4, "%%%02X", (unsigned char)url[i]);
                j += 3;
            } else {
                fprintf(stderr, "Sanitized URL length exceeded\n");
                free(sanitized_url);
                return NULL;
            }
        }
    }

    sanitized_url[j] = '\0';
    return sanitized_url;
}

void print_sanitized_url(const char *url) {
    char *sanitized = sanitize_url(url);
    if (sanitized != NULL) {
        printf("Original URL: %s\n", url);
        printf("Sanitized URL: %s\n", sanitized);
        free(sanitized);
    } else {
        printf("Failed to sanitize the URL.\n");
    }
}

void run_tests() {
    const char *test_urls[] = {
        "http://example.com/path?query=hello world",
        "ftp://example.com/file.txt",
        "https://example.com/invalid#char?query=+",
        "http://valid-url.com/valid_char$&param=value/",
        "http://example.com/spaces%20should%20be%20encoded",
        "http://example.com/invalid%char",
        "https://valid-url.com/path/to/resource/?key=value&key2=value2"
    };

    int test_count = sizeof(test_urls) / sizeof(test_urls[0]);
    for (int i = 0; i < test_count; i++) {
        print_sanitized_url(test_urls[i]);
    }
}

int main() {
    run_tests();
    return 0;
}