//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

// Function to check if a character is valid in a URL
int is_valid_url_char(char c) {
    if (c >= 'a' && c <= 'z') {
        return 1;
    } else if (c >= 'A' && c <= 'Z') {
        return 1;
    } else if (c >= '0' && c <= '9') {
        return 1;
    } else if (c == '-' || c == '.' || c == '_' || c == '~') {
        return 1;
    } else {
        return 0;
    }
}

// Function to sanitize a URL
char *sanitize_url(char *url) {
    char *sanitized_url = malloc(strlen(url) + 1);
    char *p = sanitized_url;

    // Copy the URL to the sanitized URL
    while (*url!= '\0') {
        if (is_valid_url_char(*url)) {
            *p++ = *url;
        } else {
            // Encode invalid characters as %XX
            char hex[3];
            sprintf(hex, "%02X", *url);
            strcat(sanitized_url, "%");
            strcat(sanitized_url, hex);
        }
        url++;
    }

    *p = '\0';
    return sanitized_url;
}

int main() {
    char *input_url = "https://example.com/path/to/page?query=string&foo=bar#fragment";
    char *sanitized_url = sanitize_url(input_url);

    printf("Input URL: %s\n", input_url);
    printf("Sanitized URL: %s\n", sanitized_url);

    free(sanitized_url);
    return 0;
}