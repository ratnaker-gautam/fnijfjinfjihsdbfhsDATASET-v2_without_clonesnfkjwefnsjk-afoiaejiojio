//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_URL_LENGTH 2048
#define ALLOWED_CHARS "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-._~:/?#[]@!$&'()*+,;="

bool is_allowed_char(char c) {
    return strchr(ALLOWED_CHARS, c) != NULL;
}

void sanitize_url(const char *url, char *sanitized_url) {
    char *p = sanitized_url;
    while (*url) {
        if (is_allowed_char(*url)) {
            *p++ = *url;
        } else {
            // Encode special characters
            p += sprintf(p, "%%%02X", (unsigned char)*url);
        }
        url++;
    }
    *p = '\0'; // Null-terminate the sanitized URL
}

void display_sanitized_url(const char *url) {
    char sanitized_url[MAX_URL_LENGTH];
    sanitize_url(url, sanitized_url);
    printf("Sanitized URL: %s\n", sanitized_url);
}

bool is_valid_url(const char *url) {
    // Basic check for a valid URL structure
    if (strncmp(url, "http://", 7) != 0 && strncmp(url, "https://", 8) != 0) {
        return false;
    }
    return true;
}

void process_url(const char *url) {
    if (!is_valid_url(url)) {
        printf("Error: Invalid URL. Only 'http://' and 'https://' schemes are allowed.\n");
        return;
    }
    display_sanitized_url(url);
}

int main() {
    char url[MAX_URL_LENGTH];

    printf("Enter a URL to sanitize: ");
    if (fgets(url, sizeof(url), stdin) == NULL) {
        perror("Failed to read input");
        return EXIT_FAILURE;
    }

    // Remove newline character from the input if present
    size_t len = strlen(url);
    if (len > 0 && url[len - 1] == '\n') {
        url[len - 1] = '\0';
    }

    process_url(url);

    return EXIT_SUCCESS;
}